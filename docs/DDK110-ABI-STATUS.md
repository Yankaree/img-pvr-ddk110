# DDK 1.10 ABI research status

Target: PowerVR Rogue GE8320, BVNC `22.87.104.18`, Android ARM64 userspace, kernel Services DDK `1.10@5130912`.

This document records evidence, not a claim that the DDK 1.10 port is complete.

## Evidence pinned

- Device firmware: `/vendor/firmware/rgx.fw`, SHA-256 `0bc5606386ba5e6e42c975f24fc98c05285ca50321dd7e5bc9d5b43677870fc9`.
- ARM64 userspace Services library: `/vendor/lib64/libsrv_um.so`, SHA-256 `b7077003ff5aab10374407767f48e5df48a0da62748dcceca7805284d9177bca`.
- Firmware DWARF identifies the exact build source path as DDK `m1.10ED5130912`, platform `mt6765`, and includes `rgx_fwif_client.h`.
- DDK 1.10 kernel reference: [HelloVolla/android_kernel_volla_mt6763](https://github.com/HelloVolla/android_kernel_volla_mt6763/tree/e14904901fe526651e09c85acee63401bc445024/drivers/misc/mediatek/gpu/gpu_rgx/m1.10ED5130912), pinned at `e14904901fe526651e09c85acee63401bc445024`. It contains the exact `1.10@5130912` version and GE8320 BVNC entry. It is a related MTK reference kernel, not the OPPO kernel.
- DDK 1.11 comparison source: [JimVulkan/img-pvr](https://github.com/JimVulkan/img-pvr/tree/9e1c0279d6c0a3e6419c5818a82ae6903e0d921c), commit `9e1c0279d6c0a3e6419c5818a82ae6903e0d921c`.

## Firmware command layouts

Sizes below are client-side firmware command structures, not bridge ioctl payloads.

| Structure | DDK 1.10 firmware DWARF | DDK 1.11 port header |
|---|---:|---:|
| `RGXFWIF_CMDTA` | 280 B (`0x118`) | 128 B (`0x80`) |
| `RGXFWIF_CMD3D` | 664 B (`0x298`) | 328 B (`0x148`) |
| `RGXFWIF_CMDTRANSFER` | 272 B (`0x110`) | 208 B (`0xd0`) |
| `RGXFWIF_CMD_COMPUTE` | 144 B (`0x90`) | 64 B (`0x40`) |

DDK 1.10 register-block sizes from firmware DWARF:

- `RGXFWIF_TAREGISTERS`: 112 B (`0x70`).
- `RGXFWIF_TAREGISTERS_CSWITCH`: 112 B (`0x70`).
- `RGXFWIF_3DREGISTERS`: 608 B (`0x260`).
- `RGXFWIF_TRANSFERREGISTERS`: 264 B (`0x108`).
- `RGXFWIF_CDM_REGISTERS`: 56 B (`0x38`).
- `RGXFWIF_CDM_REGISTERS_CSWITCH`: 56 B (`0x38`).
- `RGXFWIF_CDM_USRM_CONFIG`: 16 B (`0x10`).

### Transfer register block: confirmed DDK 1.10 layout

The DDK 1.10 `RGXFWIF_TRANSFERREGISTERS` DWARF layout has 24 64-bit members at offsets `0x00` through `0xb8`, followed by `uTransReg_PBE_WORDX_MRTY[9]` at `0xc0`. Total: `0x108` bytes.

The 24 leading members, in order, are:

`ISP_BGOBJVALS`, `ISP_BGOBJDEPTH`, `USC_PIXEL_OUTPUT_CTRL`, `USC_CLEAR_REGISTER0..3`, `PDS_BGND0_BASE`, `PDS_BGND1_BASE`, `PDS_BGND2_BASE`, `PDS_BGND3_SIZEINFO`, `TPU_BORDER_COLOUR_TABLE`, `TPU_YUV_CSC_COEFFICIENTS`, `ISP_RENDER`, `ISP_MTILE_SIZE`, `ISP_MTILE_BASE`, `ISP_PIXEL_BASE`, `ISP_RENDER_ORIGIN`, `ISP_CTL`, `ISP_RGN`, `ISP_AA`, `EVENT_PIXEL_PDS_INFO`, `EVENT_PIXEL_PDS_CODE`, and `EVENT_PIXEL_PDS_DATA`.

The DDK 1.11 port instead declares a 200-byte transfer register block with 14 leading 32-bit fields and a different 64-bit tail. Its command structure is 208 bytes. Do not reuse the DDK 1.11 transfer packer or struct as the DDK 1.10 wire layout.

The repository now has `pvr_rogue_fwif_ddk110.h`, modeling all four DDK 1.10 command structures and their TA, 3D, transfer, and compute register blocks with compile-time size/offset assertions. `pvr_srv_bridge_ddk110.h` also models the DDK 1.10 transfer, render, and compute bridge payloads with ARM64 packed-size assertions. Only the transfer create-context payload is wired into the live bridge wrapper so far; render and compute bridge declarations are not yet active. `pvr_arch_srv_job_transfer.c` now packs the existing KMD stream into the DDK 1.10 slots: PDS and PBE values remain 64-bit, 32-bit stream registers are zero-extended into their 64-bit firmware slots, and `ISP_RGN` is copied from its serialized stream word. Fields absent from the KMD stream are zeroed by command initialization. The GE8320 single-core feature assumption is asserted.

The DDK 1.10 generated `RGXCreateTransferContext` bridge input has four fields and does not contain `ui32PackedCCBSizeU8888`, unlike DDK 1.11. Its destroy command is index 1 in both versions and has an 8-byte input handle plus a 4-byte error output. The DDK 1.10 bridge header now asserts both payload sizes. The transfer-context create/destroy wrappers select DDK 1.10 payloads only when `PVR_SRV_DDK110` is defined; the default build retains the DDK 1.11 payloads so the baseline remains intact. The legacy `RGXSubmitTransfer` payload remains shared and is still used for submission.

## Bridge ABI findings

The pinned DDK 1.10 reference and the repository's DDK 1.11 declarations have matching command indices for the shared commands checked by CI:

- `RGXTA3D.RGXCREATERENDERCONTEXT`: 10.
- `RGXTA3D.RGXKICKTA3D`: 12.
- `RGXCMP.RGXKICKCDM`: 2.
- `RGXTQ.RGXSUBMITTRANSFER`: 2.

The 25 input field names and 3 output field names of legacy `RGXSubmitTransfer` match between the pinned DDK 1.10 bridge header and the DDK 1.11 declaration. DDK 1.11 `RGXSubmitTransfer2` omits the three legacy server-sync fields. The current Mesa port calls the legacy `RGXSubmitTransfer` command and supplies empty server-sync arrays, which is the appropriate command family to preserve for DDK 1.10.

The CI audit also detects the known DDK 1.10 versus 1.11 differences in render-context creation, TA3D kick, and CDM kick declarations.

## Validation status and limits

- The DDK 1.11 ARMv7 and ARM64 baseline build passed before the Android API target adjustment.
- The DDK 1.10 source-level ABI audit passes on both `main` and the temporary workflow branch. It checks pinned source headers, shared command indices, selected field deltas, and the GE8320 BVNC.
- ARM64 disassembly of the device's `libsrv_um.so` independently confirms the DDK 1.10 sizes of `CMDTA` (280 B), `CMD3D` (664 B), and `CMD_COMPUTE` (144 B).
- ARM64 confirmation of `CMDTRANSFER` is still pending. Its 272-byte size is currently supported by the firmware DWARF evidence.
- CI compiles `ci/ddk110_fwif_layout.c` with native `cc`, including both production DDK 1.10 headers. It statically checks all four command layouts, all register-block sizes, and the packed render/compute/transfer bridge payload sizes. This does not prove runtime compatibility, pointer conversion, or GPU execution.
- The Android API 28 ARMv7 and ARM64 baseline build passed at commit `8d3e67eae1545a219ba0098b1d14c792199e5c22`. A new ARMv7/ARM64 build including the DDK 1.10 transfer changes and production headers is running; it is a compile/package check, not a runtime pass.

## Next implementation gates

1. Finish the transfer compile check, then run transfer-only device smoke tests.
2. Port the compute command packer and wire its DDK 1.10 context-create/kick payloads.
3. Port the TA and 3D command packers and wire their DDK 1.10 context-create/kick payloads.
4. Run ARM64 and ARMv7 builds, then staged device smoke tests. A successful compile is not a runtime pass.
