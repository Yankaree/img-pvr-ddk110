/*
 * ABI layout contract reconstructed from the DDK 1.10 firmware DWARF
 * for m1.10ED5130912 / BVNC 22.87.104.18.
 *
 * Register blocks other than transfer are opaque here: this test asserts the
 * command envelope sizes and offsets, not every inner register member.
 */

#include <stddef.h>
#include <stdint.h>

struct ddk110_fwif_ufo {
   uint32_t addr;
   uint32_t value;
};

struct ddk110_fwif_cmd_ta {
   uint64_t ta_regs_opaque[14];
   uint64_t ta_regs_cswitch_opaque[14];
   uint32_t flags;
   uint32_t frame_num;
   uint32_t hwrt_data;
   uint32_t pr_buffers[3];
   struct ddk110_fwif_ufo partial_render_ta_3d_fence;
   struct ddk110_fwif_ufo partial_render_hw_sync_fence;
   uint32_t max_deadline_ms;
   uint32_t brn61484_66333_live_rt;
   uint64_t ta_vdm_context_state_resume_addr;
};

struct ddk110_fwif_cmd_3d {
   uint64_t regs_opaque[0x260 / sizeof(uint64_t)];
   uint32_t flags;
   uint32_t frame_num;
   uint32_t hwrt_data;
   uint32_t pr_buffers[3];
   uint32_t zls_stride;
   uint32_t sls_stride;
   uint16_t z_slice_offsets[8];
   uint32_t max_deadline_ms;
};

struct ddk110_fwif_transfer_regs {
   uint64_t isp_bgobjvals;
   uint64_t isp_bgobjdepth;
   uint64_t usc_pixel_output_ctrl;
   uint64_t usc_clear_register[4];
   uint64_t pds_bgnd0_base;
   uint64_t pds_bgnd1_base;
   uint64_t pds_bgnd2_base;
   uint64_t pds_bgnd3_sizeinfo;
   uint64_t tpu_border_colour_table;
   uint64_t tpu_yuv_csc_coefficients;
   uint64_t isp_render;
   uint64_t isp_mtile_size;
   uint64_t isp_mtile_base;
   uint64_t isp_pixel_base;
   uint64_t isp_render_origin;
   uint64_t isp_ctl;
   uint64_t isp_rgn;
   uint64_t isp_aa;
   uint64_t event_pixel_pds_info;
   uint64_t event_pixel_pds_code;
   uint64_t event_pixel_pds_data;
   uint64_t pbe_wordx_mrty[9];
};

struct ddk110_fwif_cmd_transfer {
   struct ddk110_fwif_transfer_regs regs;
   uint32_t frame_num;
   uint32_t flags;
};

struct ddk110_fwif_cmd_compute {
   uint64_t cdm_regs_opaque[0x38 / sizeof(uint64_t)];
   uint64_t cdm_regs_cswitch_opaque[0x38 / sizeof(uint64_t)];
   uint64_t usr_config_opaque[0x10 / sizeof(uint64_t)];
   uint32_t flags;
   uint32_t max_deadline_ms;
   uint32_t frame_num;
};

_Static_assert(sizeof(struct ddk110_fwif_ufo) == 8, "DDK 1.10 UFO size");

_Static_assert(offsetof(struct ddk110_fwif_cmd_ta, ta_regs_cswitch_opaque) == 0x70,
               "DDK 1.10 CMDTA CSwitch offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_ta, flags) == 0xe0,
               "DDK 1.10 CMDTA flags offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_ta, partial_render_ta_3d_fence) == 0xf8,
               "DDK 1.10 CMDTA fence offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_ta, ta_vdm_context_state_resume_addr) == 0x110,
               "DDK 1.10 CMDTA resume address offset");
_Static_assert(sizeof(struct ddk110_fwif_cmd_ta) == 0x118,
               "DDK 1.10 CMDTA size");

_Static_assert(offsetof(struct ddk110_fwif_cmd_3d, flags) == 0x260,
               "DDK 1.10 CMD3D flags offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_3d, hwrt_data) == 0x268,
               "DDK 1.10 CMD3D HWRT offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_3d, z_slice_offsets) == 0x280,
               "DDK 1.10 CMD3D Z slice offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_3d, max_deadline_ms) == 0x290,
               "DDK 1.10 CMD3D deadline offset");
_Static_assert(sizeof(struct ddk110_fwif_cmd_3d) == 0x298,
               "DDK 1.10 CMD3D size");

_Static_assert(sizeof(uint64_t) == 8, "DDK 1.10 IMG_UINT64 width");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, isp_bgobjvals) == 0x00,
               "DDK 1.10 transfer BGOBJVALS offset");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, isp_bgobjdepth) == 0x08,
               "DDK 1.10 transfer BGOBJDEPTH offset");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, usc_pixel_output_ctrl) == 0x10,
               "DDK 1.10 transfer pixel output offset");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, usc_clear_register) == 0x18,
               "DDK 1.10 transfer clear-register array offset");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, pds_bgnd0_base) == 0x38,
               "DDK 1.10 transfer PDS background 0 offset");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, pds_bgnd3_sizeinfo) == 0x50,
               "DDK 1.10 transfer PDS background 3 offset");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, tpu_border_colour_table) == 0x58,
               "DDK 1.10 transfer TPU border table offset");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, isp_render) == 0x68,
               "DDK 1.10 transfer ISP render offset");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, isp_mtile_size) == 0x70,
               "DDK 1.10 transfer MTILE size offset");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, isp_pixel_base) == 0x80,
               "DDK 1.10 transfer pixel base offset");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, isp_rgn) == 0x98,
               "DDK 1.10 transfer RGN offset");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, event_pixel_pds_info) == 0xa8,
               "DDK 1.10 transfer event PDS info offset");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, pbe_wordx_mrty) == 0xc0,
               "DDK 1.10 transfer PBE array offset");
_Static_assert(sizeof(struct ddk110_fwif_transfer_regs) == 0x108,
               "DDK 1.10 transfer register block size");
_Static_assert(offsetof(struct ddk110_fwif_cmd_transfer, frame_num) == 0x108,
               "DDK 1.10 CMDTRANSFER frame number offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_transfer, flags) == 0x10c,
               "DDK 1.10 CMDTRANSFER flags offset");
_Static_assert(sizeof(struct ddk110_fwif_cmd_transfer) == 0x110,
               "DDK 1.10 CMDTRANSFER size");

_Static_assert(offsetof(struct ddk110_fwif_cmd_compute, cdm_regs_cswitch_opaque) == 0x38,
               "DDK 1.10 CMD_COMPUTE CSwitch offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_compute, usr_config_opaque) == 0x70,
               "DDK 1.10 CMD_COMPUTE USRM config offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_compute, flags) == 0x80,
               "DDK 1.10 CMD_COMPUTE flags offset");
_Static_assert(sizeof(struct ddk110_fwif_cmd_compute) == 0x90,
               "DDK 1.10 CMD_COMPUTE size");

int main(void)
{
   return 0;
}
