/*
 * DDK 1.10 firmware client command layouts.
 * Reconstructed from DDK 1.10@5130912 MT6765 firmware DWARF.
 * SPDX-License-Identifier: MIT
 */
#ifndef PVR_ROGUE_FWIF_DDK110_H
#define PVR_ROGUE_FWIF_DDK110_H
#include <stddef.h>
#include <stdint.h>

struct ddk110_fwif_ufo {
   uint32_t addr;
   uint32_t value;
};

struct ddk110_fwif_ta_regs {
   uint64_t pm_mtile_array;
   uint64_t ppp_ctrl;
   uint64_t ppp_wclamp;
   uint64_t te_psg;
   uint64_t te_psgregion_addr;
   uint64_t vdm_ctrl_stream_base;
   uint64_t vdm_ctrl_stream_terminate;
   uint64_t vdm_sync_pds_data_base;
   uint64_t ta_rtc_addr_base;
   uint64_t tpu_border_colour_table;
   uint64_t tpu_yuv_csc_coefficients;
   uint64_t tpu;
   uint64_t tpu_arrays_vdm;
   uint32_t usc_g4;
   uint32_t padding;
};

struct ddk110_fwif_ta_state {
   uint64_t vdm_context_store_task0;
   uint64_t vdm_context_store_task1;
   uint64_t vdm_context_store_task2;
   uint64_t vdm_context_resume_task0;
   uint64_t vdm_context_resume_task1;
   uint64_t vdm_context_resume_task2;
};

struct ddk110_fwif_ta_regs_cswitch {
   uint64_t vdm_context_state_base_addr;
   uint64_t ta_context_state_base_addr;
   struct ddk110_fwif_ta_state ta_state[2];
};

struct ddk110_fwif_3d_regs {
   uint64_t usc_pixel_output_ctrl;
   uint64_t usc_clear_register[8];
   uint64_t isp_mtile_base;
   uint64_t isp_mtile_size;
   uint64_t isp_gridoffset;
   uint64_t isp_multisamplectl;
   uint64_t isp_scissor_base;
   uint64_t isp_dbias_base;
   uint64_t isp_bgobjdepth;
   uint64_t isp_bgobjvals;
   uint64_t isp_aa;
   uint64_t isp_oclqry_base;
   uint64_t isp_zlsctl;
   uint64_t isp_mask_load_base;
   uint64_t isp_mask_store_base;
   uint64_t isp_zload_base;
   uint64_t isp_zstore_base;
   uint64_t isp_stencil_load_base;
   uint64_t isp_stencil_store_base;
   uint64_t isp_zls_pixels;
   uint64_t isp_rgn;
   uint64_t isp_ctl;
   uint64_t fb_cdc_zls;
   uint64_t pm_3d_fstack_base;
   uint64_t pm_3d_fstack;
   uint64_t event_pixel_pds_code;
   uint64_t event_pixel_pds_data;
   uint64_t pr_event_pixel_pds_data;
   uint64_t event_pixel_pds_info;
   uint64_t pbe_word[8][3];
   uint64_t pbe;
   uint64_t tpu_border_colour_table;
   uint64_t tpu_yuv_csc_coefficients;
   uint64_t tpu;
   uint64_t tpu_arrays;
   uint64_t tpu_madd_ctrl;
   uint64_t pds_bgnd[4];
   uint64_t pds_pr_bgnd[4];
   uint64_t rgx_cr_blackpearl_fix;
   uint64_t usc_g5;
};

struct ddk110_fwif_transfer_regs {
   uint64_t isp_bgobjvals;
   uint64_t isp_bgobjdepth;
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

struct ddk110_fwif_cdm_regs {
   uint64_t cdm_ctrl_stream_base;
   uint64_t tpu_border_colour_table;
   uint64_t compute_thread_barrier;
   uint64_t pds_ctrl;
   uint64_t tpu_yuv_csc_coefficients;
   uint64_t tpu;
   uint64_t tpu_arrays_cdm;
};

struct ddk110_fwif_cdm_regs_cswitch {
   uint64_t cdm_context_state_base_addr;
   uint64_t cdm_context_pds0;
   uint64_t cdm_context_pds1;
   uint64_t cdm_terminate_pds;
   uint64_t cdm_terminate_pds1;
   uint64_t cdm_resume_pds0;
   uint64_t cdm_resume_pds1;
};

struct ddk110_fwif_cdm_usrm_config {
   uint64_t pds_max_temp;
   uint64_t pds_min_attr;
};

struct ddk110_fwif_cmd_ta {
   struct ddk110_fwif_ta_regs regs;
   struct ddk110_fwif_ta_regs_cswitch regs_cswitch;
   uint32_t flags;
   uint32_t frame_num;
   uint32_t hwrt_data;
   uint32_t pr_buffers[3];
   struct ddk110_fwif_ufo partial_render_ta_3d_fence;
   struct ddk110_fwif_ufo partial_render_hardware_sync_fence;
   uint32_t max_deadline_ms;
   uint32_t brn61484_66333_live_rt;
   uint64_t vdm_context_state_resume_addr;
};

struct ddk110_fwif_cmd_3d {
   struct ddk110_fwif_3d_regs regs;
   uint32_t flags;
   uint32_t frame_num;
   uint32_t hwrt_data;
   uint32_t pr_buffers[3];
   uint32_t zls_stride;
   uint32_t sls_stride;
   uint16_t z_slice_offsets[8];
   uint32_t max_deadline_ms;
};

struct ddk110_fwif_cmd_transfer {
   struct ddk110_fwif_transfer_regs regs;
   uint32_t frame_num;
   uint32_t flags;
};

struct ddk110_fwif_cmd_compute {
   struct ddk110_fwif_cdm_regs regs;
   struct ddk110_fwif_cdm_regs_cswitch regs_cswitch;
   struct ddk110_fwif_cdm_usrm_config usrm_config;
   uint32_t flags;
   uint32_t max_deadline_ms;
   uint32_t frame_num;
};

_Static_assert(sizeof(struct ddk110_fwif_ufo) == 8, "DDK 1.10 UFO size");
_Static_assert(sizeof(struct ddk110_fwif_ta_regs) == 0x70, "DDK 1.10 TA regs size");
_Static_assert(sizeof(struct ddk110_fwif_ta_regs_cswitch) == 0x70, "DDK 1.10 TA CSwitch size");
_Static_assert(sizeof(struct ddk110_fwif_3d_regs) == 0x260, "DDK 1.10 3D regs size");
_Static_assert(sizeof(struct ddk110_fwif_transfer_regs) == 0x108, "DDK 1.10 transfer regs size");
_Static_assert(sizeof(struct ddk110_fwif_cdm_regs) == 0x38, "DDK 1.10 CDM regs size");
_Static_assert(sizeof(struct ddk110_fwif_cdm_regs_cswitch) == 0x38, "DDK 1.10 CDM CSwitch size");
_Static_assert(sizeof(struct ddk110_fwif_cdm_usrm_config) == 0x10, "DDK 1.10 USRM config size");

_Static_assert(offsetof(struct ddk110_fwif_cdm_regs, cdm_ctrl_stream_base) == 0x00, "CDM control stream base offset");
_Static_assert(offsetof(struct ddk110_fwif_cdm_regs, tpu_border_colour_table) == 0x08, "CDM border colour table offset");
_Static_assert(offsetof(struct ddk110_fwif_cdm_regs, compute_thread_barrier) == 0x10, "CDM thread barrier offset");
_Static_assert(offsetof(struct ddk110_fwif_cdm_regs, pds_ctrl) == 0x18, "CDM PDS control offset");
_Static_assert(offsetof(struct ddk110_fwif_cdm_regs, tpu_yuv_csc_coefficients) == 0x20, "CDM YUV CSC offset");
_Static_assert(offsetof(struct ddk110_fwif_cdm_regs, tpu) == 0x28, "CDM TPU offset");
_Static_assert(offsetof(struct ddk110_fwif_cdm_regs, tpu_arrays_cdm) == 0x30, "CDM TPU arrays offset");

_Static_assert(offsetof(struct ddk110_fwif_cdm_regs_cswitch, cdm_context_state_base_addr) == 0x00, "CDM context state base offset");
_Static_assert(offsetof(struct ddk110_fwif_cdm_regs_cswitch, cdm_context_pds0) == 0x08, "CDM context PDS0 offset");
_Static_assert(offsetof(struct ddk110_fwif_cdm_regs_cswitch, cdm_context_pds1) == 0x10, "CDM context PDS1 offset");
_Static_assert(offsetof(struct ddk110_fwif_cdm_regs_cswitch, cdm_terminate_pds) == 0x18, "CDM terminate PDS offset");
_Static_assert(offsetof(struct ddk110_fwif_cdm_regs_cswitch, cdm_terminate_pds1) == 0x20, "CDM terminate PDS1 offset");
_Static_assert(offsetof(struct ddk110_fwif_cdm_regs_cswitch, cdm_resume_pds0) == 0x28, "CDM resume PDS0 offset");
_Static_assert(offsetof(struct ddk110_fwif_cdm_regs_cswitch, cdm_resume_pds1) == 0x30, "CDM resume PDS1 offset");

_Static_assert(offsetof(struct ddk110_fwif_cdm_usrm_config, pds_max_temp) == 0x00, "CDM PDS max temp offset");
_Static_assert(offsetof(struct ddk110_fwif_cdm_usrm_config, pds_min_attr) == 0x08, "CDM PDS min attr offset");

_Static_assert(offsetof(struct ddk110_fwif_ta_regs, usc_g4) == 0x68, "TA USC G4 offset");
_Static_assert(offsetof(struct ddk110_fwif_ta_regs_cswitch, ta_state) == 0x10, "TA CSwitch state offset");
_Static_assert(offsetof(struct ddk110_fwif_ta_state, vdm_context_resume_task0) == 0x18, "TA resume task 0 offset");
_Static_assert(offsetof(struct ddk110_fwif_3d_regs, isp_mtile_base) == 0x48, "3D MTILE base offset");
_Static_assert(offsetof(struct ddk110_fwif_3d_regs, event_pixel_pds_code) == 0x100, "3D event PDS code offset");
_Static_assert(offsetof(struct ddk110_fwif_3d_regs, pbe_word) == 0x120, "3D PBE array offset");
_Static_assert(offsetof(struct ddk110_fwif_3d_regs, pds_bgnd) == 0x210, "3D PDS background offset");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, pds_bgnd0_base) == 0x38, "TQ PDS0 offset");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, isp_rgn) == 0x98, "TQ RGN offset");
_Static_assert(offsetof(struct ddk110_fwif_transfer_regs, pbe_wordx_mrty) == 0xc0, "TQ PBE offset");

_Static_assert(offsetof(struct ddk110_fwif_cmd_ta, regs_cswitch) == 0x70, "CMDTA CSwitch offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_ta, flags) == 0xe0, "CMDTA flags offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_ta, partial_render_ta_3d_fence) == 0xf8, "CMDTA fence offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_ta, vdm_context_state_resume_addr) == 0x110, "CMDTA resume offset");
_Static_assert(sizeof(struct ddk110_fwif_cmd_ta) == 0x118, "CMDTA size");

_Static_assert(offsetof(struct ddk110_fwif_cmd_3d, flags) == 0x260, "CMD3D flags offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_3d, hwrt_data) == 0x268, "CMD3D HWRT offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_3d, z_slice_offsets) == 0x280, "CMD3D Z slice offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_3d, max_deadline_ms) == 0x290, "CMD3D deadline offset");
_Static_assert(sizeof(struct ddk110_fwif_cmd_3d) == 0x298, "CMD3D size");

_Static_assert(offsetof(struct ddk110_fwif_cmd_transfer, frame_num) == 0x108, "CMDTRANSFER frame number offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_transfer, flags) == 0x10c, "CMDTRANSFER flags offset");
_Static_assert(sizeof(struct ddk110_fwif_cmd_transfer) == 0x110, "CMDTRANSFER size");

_Static_assert(offsetof(struct ddk110_fwif_cmd_compute, regs_cswitch) == 0x38, "CMD_COMPUTE CSwitch offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_compute, usrm_config) == 0x70, "CMD_COMPUTE USRM config offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_compute, flags) == 0x80, "CMD_COMPUTE flags offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_compute, max_deadline_ms) == 0x84, "CMD_COMPUTE deadline offset");
_Static_assert(offsetof(struct ddk110_fwif_cmd_compute, frame_num) == 0x88, "CMD_COMPUTE frame number offset");
_Static_assert(sizeof(struct ddk110_fwif_cmd_compute) == 0x90, "CMD_COMPUTE size");

#endif
