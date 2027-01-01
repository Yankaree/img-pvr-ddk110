/*
 * Copyright © 2022 Imagination Technologies Ltd.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice (including the next
 * paragraph) shall be included in all copies or substantial portions of the
 * Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include "pvr_srv_job_compute.h"

#include "util/os_file.h"

#include "vk_log.h"

#include "fw-api/pvr_rogue_fwif.h"
#include "fw-api/pvr_rogue_fwif_ddk111.h"
#include "fw-api/pvr_rogue_fwif_ddk110.h"
#include "fw-api/pvr_rogue_fwif_shared.h"

#include "pvr_csb.h"
#include "pvr_device_info.h"
#include "pvr_srv.h"
#include "pvr_srv_bridge.h"

/* XCLIPSE: DDK 1.11 command (fw-api/pvr_rogue_fwif_ddk111.h). The context state base is in the
 * context switch registers given at context creation, and the GE8320 has none of the optional
 * registers below, so they are only skipped. */
static uint32_t
pvr_srv_compute_cmd_stream_load(struct ddk111_fwif_cmd_compute *const cmd,
                                const uint8_t *const stream,
                                const uint32_t stream_len,
                                const struct pvr_device_info *const dev_info)
{
   const uint32_t *stream_ptr = (const uint32_t *)stream;
   struct ddk111_fwif_cdm_regs *const regs = &cmd->regs;
   uint32_t main_stream_len =
      pvr_csb_unpack((uint64_t *)stream_ptr, KMD_STREAM_HDR).length;

   stream_ptr += pvr_cmd_length(KMD_STREAM_HDR);

   memcpy(&regs->tpu_border_colour_table, stream_ptr, sizeof(uint64_t));
   stream_ptr += pvr_cmd_length(CR_TPU_BORDER_COLOUR_TABLE_CDM);

   memcpy(&regs->cdm_ctrl_stream_base, stream_ptr, sizeof(uint64_t));
   stream_ptr += pvr_cmd_length(CR_CDM_CTRL_STREAM_BASE);

   stream_ptr += pvr_cmd_length(CR_CDM_CONTEXT_STATE_BASE);

   cmd->cdm_resume_pds1 = *stream_ptr;
   stream_ptr += pvr_cmd_length(CR_CDM_CONTEXT_PDS1);

   if (PVR_HAS_FEATURE(dev_info, compute_morton_capable))
      stream_ptr += pvr_cmd_length(CR_CDM_ITEM);

   if (PVR_HAS_FEATURE(dev_info, cluster_grouping))
      stream_ptr += pvr_cmd_length(CR_COMPUTE_CLUSTER);

   if (PVR_HAS_FEATURE(dev_info, tpu_dm_global_registers))
      stream_ptr++;

   if (PVR_HAS_FEATURE(dev_info, gpu_multicore_support))
      stream_ptr++;

   assert((const uint8_t *)stream_ptr - stream <= stream_len);
   assert((const uint8_t *)stream_ptr - stream == main_stream_len);

   return main_stream_len;
}

static void pvr_srv_compute_cmd_ext_stream_load(
   struct ddk111_fwif_cmd_compute *const cmd,
   const uint8_t *const stream,
   const uint32_t stream_len,
   const uint32_t ext_stream_offset,
   const struct pvr_device_info *const dev_info)
{
   const uint32_t *ext_stream_ptr =
      (const uint32_t *)((uint8_t *)stream + ext_stream_offset);
   struct ddk111_fwif_cdm_regs *const regs = &cmd->regs;

   struct ROGUE_KMD_STREAM_EXTHDR_COMPUTE0 header0;

   header0 = pvr_csb_unpack(ext_stream_ptr, KMD_STREAM_EXTHDR_COMPUTE0);
   ext_stream_ptr += pvr_cmd_length(KMD_STREAM_EXTHDR_COMPUTE0);

   assert(PVR_HAS_QUIRK(dev_info, 49927) == header0.has_brn49927);
   if (header0.has_brn49927) {
      regs->tpu = *ext_stream_ptr;
      ext_stream_ptr += pvr_cmd_length(CR_TPU);
   }

   assert((const uint8_t *)ext_stream_ptr - stream == stream_len);
}

static void
srv_compute_cmd_init(const struct pvr_winsys_compute_submit_info *submit_info,
                     struct ddk111_fwif_cmd_compute *cmd,
                     const struct pvr_srv_winsys *srv_ws,
                     const struct pvr_device_info *const dev_info)
{
   uint32_t ext_stream_offset;

   memset(cmd, 0, sizeof(*cmd));

   cmd->regs.tpu_yuv_csc_table = pvr_srv_ddk111_yuv_csc_table(srv_ws);

   ext_stream_offset =
      pvr_srv_compute_cmd_stream_load(cmd,
                                      submit_info->fw_stream,
                                      submit_info->fw_stream_len,
                                      dev_info);

   if (ext_stream_offset < submit_info->fw_stream_len) {
      pvr_srv_compute_cmd_ext_stream_load(cmd,
                                          submit_info->fw_stream,
                                          submit_info->fw_stream_len,
                                          ext_stream_offset,
                                          dev_info);
   }

   /* The 1.11 compute flags are unknown and the vendor sends 0, so prevent_all_overlap and
    * use_single_core (meaningless on one core) are not passed on. */

   /* How the vendor derives its value is unknown; send the one it sends. */
   cmd->num_temp_regions = 0x27;
}

#if defined(PVR_SRV_DDK110)
/* DDK 1.10 compute command packer.
 *
 * DDK 1.10 CMD_COMPUTE is 144 bytes (0x90):
 * - sCDMRegs at 0x00 (56 bytes): 7 registers
 * - sCDMRegsCSwitch at 0x38 (56 bytes): 7 registers
 * - sCDMUSRMConfig at 0x70 (16 bytes): PDS_MAX_TEMP, PDS_MIN_ATTR
 * - flags at 0x80, max_deadline_ms at 0x84, frame_num at 0x88
 *
 * The kernel does not decode the firmware command; correct layout and values
 * must be generated by the user-mode packer.
 */
static uint32_t
pvr_srv_compute_cmd_ddk110_stream_load(struct ddk110_fwif_cmd_compute *const cmd,
                                       const uint8_t *const stream,
                                       const uint32_t stream_len,
                                       const struct pvr_device_info *const dev_info)
{
   const uint32_t *stream_ptr = (const uint32_t *)stream;
   struct ddk110_fwif_cdm_regs *const regs = &cmd->regs;
   uint32_t main_stream_len =
      pvr_csb_unpack((uint64_t *)stream_ptr, KMD_STREAM_HDR).length;

   stream_ptr += pvr_cmd_length(KMD_STREAM_HDR);

   /* CR_TPU_BORDER_COLOUR_TABLE_CDM -> tpu_border_colour_table */
   memcpy(&regs->tpu_border_colour_table, stream_ptr, sizeof(uint64_t));
   stream_ptr += pvr_cmd_length(CR_TPU_BORDER_COLOUR_TABLE_CDM);

   /* CR_CDM_CTRL_STREAM_BASE -> cdm_ctrl_stream_base */
   memcpy(&regs->cdm_ctrl_stream_base, stream_ptr, sizeof(uint64_t));
   stream_ptr += pvr_cmd_length(CR_CDM_CTRL_STREAM_BASE);

   /* CR_CDM_CONTEXT_STATE_BASE is skipped in the per-kick command;
    * the context state base address goes in the CSwitch block. */
   stream_ptr += pvr_cmd_length(CR_CDM_CONTEXT_STATE_BASE);

   /* CR_CDM_CONTEXT_PDS1 -> we store this in the CSwitch block as cdm_context_pds1 */
   /* The value is a packed PDS task configuration, not an address. */
   cmd->regs_cswitch.cdm_context_pds1 = *stream_ptr;
   stream_ptr += pvr_cmd_length(CR_CDM_CONTEXT_PDS1);

   if (PVR_HAS_FEATURE(dev_info, compute_morton_capable))
      stream_ptr += pvr_cmd_length(CR_CDM_ITEM);

   if (PVR_HAS_FEATURE(dev_info, cluster_grouping))
      stream_ptr += pvr_cmd_length(CR_COMPUTE_CLUSTER);

   if (PVR_HAS_FEATURE(dev_info, tpu_dm_global_registers))
      stream_ptr++;

   if (PVR_HAS_FEATURE(dev_info, gpu_multicore_support))
      stream_ptr++;

   assert((const uint8_t *)stream_ptr - stream <= stream_len);
   assert((const uint8_t *)stream_ptr - stream == main_stream_len);

   return main_stream_len;
}

static void
pvr_srv_compute_cmd_ddk110_ext_stream_load(struct ddk110_fwif_cmd_compute *const cmd,
                                           const uint8_t *const stream,
                                           const uint32_t stream_len,
                                           const uint32_t ext_stream_offset,
                                           const struct pvr_device_info *const dev_info)
{
   const uint32_t *ext_stream_ptr =
      (const uint32_t *)((uint8_t *)stream + ext_stream_offset);
   struct ddk110_fwif_cdm_regs *const regs = &cmd->regs;

   struct ROGUE_KMD_STREAM_EXTHDR_COMPUTE0 header0;

   header0 = pvr_csb_unpack(ext_stream_ptr, KMD_STREAM_EXTHDR_COMPUTE0);
   ext_stream_ptr += pvr_cmd_length(KMD_STREAM_EXTHDR_COMPUTE0);

   assert(PVR_HAS_QUIRK(dev_info, 49927) == header0.has_brn49927);
   if (header0.has_brn49927) {
      regs->tpu = *ext_stream_ptr;
      ext_stream_ptr += pvr_cmd_length(CR_TPU);
   }

   assert((const uint8_t *)ext_stream_ptr - stream == stream_len);
}

static void
srv_compute_cmd_ddk110_init(const struct pvr_winsys_compute_submit_info *submit_info,
                            struct ddk110_fwif_cmd_compute *cmd,
                            const struct pvr_srv_winsys *srv_ws,
                            const struct pvr_srv_winsys_compute_ctx *srv_ctx,
                            const struct pvr_device_info *const dev_info)
{
   uint32_t ext_stream_offset;

   memset(cmd, 0, sizeof(*cmd));

   /* sCDMRegs: per-kick registers from KMD stream */
   ext_stream_offset =
      pvr_srv_compute_cmd_ddk110_stream_load(cmd,
                                             submit_info->fw_stream,
                                             submit_info->fw_stream_len,
                                             dev_info);

   if (ext_stream_offset < submit_info->fw_stream_len) {
      pvr_srv_compute_cmd_ddk110_ext_stream_load(cmd,
                                                 submit_info->fw_stream,
                                                 submit_info->fw_stream_len,
                                                 ext_stream_offset,
                                                 dev_info);
   }

   /* sCDMRegs: registers not in KMD stream */
   /* TPU YUV CSC coefficients table address (from general heap carveout) */
   cmd->regs.tpu_yuv_csc_coefficients = pvr_srv_ddk111_yuv_csc_table(srv_ws);

   /* COMPUTE_THREAD_BARRIER: not in KMD stream, default to 0 */
   cmd->regs.compute_thread_barrier = 0;

   /* PDS_CTRL: not in KMD stream. DDK 1.11 TA uses 0x9300. */
   cmd->regs.pds_ctrl = 0x9300;

   /* TPU: already set from extended stream if BRN49927, otherwise 0 */
   /* TPU_ARRAYS_CDM: not in KMD stream, default to 0 */
   cmd->regs.tpu_arrays_cdm = 0;

   /* sCDMRegsCSwitch: PDS context-switch values from static state */
   const struct rogue_fwif_static_computecontext_state *static_state =
      &srv_ctx->static_state;

   cmd->regs_cswitch.cdm_context_state_base_addr = 0; /* Filled by kernel from context */
   cmd->regs_cswitch.cdm_context_pds0 = static_state->ctx_switch_regs.cdm_context_pds0;
   cmd->regs_cswitch.cdm_context_pds1 = static_state->ctx_switch_regs.cdm_context_pds1;
   cmd->regs_cswitch.cdm_terminate_pds = static_state->ctx_switch_regs.cdm_terminate_pds;
   cmd->regs_cswitch.cdm_terminate_pds1 = static_state->ctx_switch_regs.cdm_terminate_pds1;
   cmd->regs_cswitch.cdm_resume_pds0 = static_state->ctx_switch_regs.cdm_resume_pds0;
   /* DDK 1.10 has cdm_resume_pds1 (not cdm_resume_pds0_b).
    * Use cdm_context_pds1 as the resume PDS task data (same as DDK 1.11 per-kick). */
   cmd->regs_cswitch.cdm_resume_pds1 = static_state->ctx_switch_regs.cdm_context_pds1;

   /* sCDMUSRMConfig: PDS_MAX_TEMP and PDS_MIN_ATTR.
    * From DDK 1.11 evidence: num_temp_regions = 0x27 (39).
    * PDS_MAX_TEMP matches num_temp_regions; PDS_MIN_ATTR = 0 for GE8320 single-USC. */
   cmd->usrm_config.pds_max_temp = 0x27;
   cmd->usrm_config.pds_min_attr = 0;

   /* Command trailer */
   cmd->flags = 0;
   cmd->max_deadline_ms = 0;
   cmd->frame_num = submit_info->job_num;
}

#endif /* PVR_SRV_DDK110 */

VkResult PVR_PER_ARCH(srv_winsys_compute_submit)(
   const struct pvr_winsys_compute_ctx *ctx,
   const struct pvr_winsys_compute_submit_info *submit_info,
   const struct pvr_device_info *const dev_info,
   struct vk_sync *signal_sync)
{
   const struct pvr_srv_winsys_compute_ctx *srv_ctx =
      to_pvr_srv_winsys_compute_ctx(ctx);
   const struct pvr_srv_winsys *srv_ws = to_pvr_srv_winsys(ctx->ws);
   struct pvr_srv_sync *srv_signal_sync;
   VkResult result;
   int in_fd = -1;
   int fence;

#if defined(PVR_SRV_DDK110)
   struct ddk110_fwif_cmd_compute compute_cmd;

   srv_compute_cmd_ddk110_init(submit_info, &compute_cmd, srv_ws, srv_ctx, dev_info);
#else
   struct ddk111_fwif_cmd_compute compute_cmd;

   srv_compute_cmd_init(submit_info, &compute_cmd, srv_ws, dev_info);
#endif

   if (submit_info->wait) {
      struct pvr_srv_sync *srv_wait_sync = to_srv_sync(submit_info->wait);

      if (srv_wait_sync->fd >= 0) {
         in_fd = os_dupfd_cloexec(srv_wait_sync->fd);
         if (in_fd == -1) {
            return vk_errorf(NULL,
                             VK_ERROR_OUT_OF_HOST_MEMORY,
                             "dup called on wait sync failed, Errno: %s",
                             strerror(errno));
         }
      }
   }

   do {
      result = pvr_srv_rgx_kick_compute2(srv_ws->base.render_fd,
                                         srv_ctx->handle,
                                         0U,
                                         NULL,
                                         NULL,
                                         NULL,
                                         in_fd,
                                         srv_ctx->timeline,
                                         sizeof(compute_cmd),
                                         (uint8_t *)&compute_cmd,
                                         submit_info->job_num,
                                         0,
                                         NULL,
                                         NULL,
                                         0U,
                                         0U,
                                         0U,
                                         0U,
                                         "COMPUTE",
                                         &fence);
   } while (result == VK_NOT_READY);

   if (result != VK_SUCCESS)
      goto end_close_in_fd;

   if (signal_sync) {
      srv_signal_sync = to_srv_sync(signal_sync);
      pvr_srv_set_sync_payload(srv_signal_sync, fence);
   } else if (fence != -1) {
      close(fence);
   }

end_close_in_fd:
   if (in_fd >= 0)
      close(in_fd);

   return result;
}
