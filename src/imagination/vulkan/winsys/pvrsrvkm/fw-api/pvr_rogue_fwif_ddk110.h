/*
 * DDK 1.10 firmware client command layouts.
 * Reconstructed from DDK 1.10@5130912 MT6765 firmware DWARF.
 * SPDX-License-Identifier: MIT
 */
#ifndef PVR_ROGUE_FWIF_DDK110_H
#define PVR_ROGUE_FWIF_DDK110_H
#include <stddef.h>
#include <stdint.h>
struct ddk110_fwif_transfer_regs {
   uint64_t isp_bgobjvals, isp_bgobjdepth;
   uint64_t usc_pixel_output_ctrl;
   uint64_t usc_clear_register0, usc_clear_register1;
   uint64_t usc_clear_register2, usc_clear_register3;
   uint64_t pds_bgnd0_base, pds_bgnd1_base, pds_bgnd2_base;
   uint64_t pds_bgnd3_sizeinfo;
   uint64_t tpu_border_colour_table, tpu_yuv_csc_coefficients;
   uint64_t isp_render, isp_mtile_size, isp_mtile_base, isp_pixel_base;
   uint64_t isp_render_origin, isp_ctl, isp_rgn, isp_aa;
   uint64_t event_pixel_pds_info, event_pixel_pds_code, event_pixel_pds_data;
   uint64_t pbe_wordx_mrty[9];
};
struct ddk110_fwif_cmd_transfer {
   struct ddk110_fwif_transfer_regs regs;
   uint32_t frame_num;
   uint32_t flags;
};
_Static_assert(sizeof(struct ddk110_fwif_transfer_regs) == 0x108, "DDK 1.10 transfer regs");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, pds_bgnd0_base) == 0x38, "PDS0");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, isp_render) == 0x68, "ISP render");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, isp_rgn) == 0x98, "ISP region");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, pbe_wordx_mrty) == 0xc0, "PBE");
_Static_assert(offsetof(struct ddk110_fwif_cmd_transfer, frame_num) == 0x108, "frame number");
_Static_assert(offsetof(struct ddk110_fwif_cmd_transfer, flags) == 0x10c, "flags");
_Static_assert(sizeof(struct ddk110_fwif_cmd_transfer) == 0x110, "DDK 1.10 CMDTRANSFER");
#endif
