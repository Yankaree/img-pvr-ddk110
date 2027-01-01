/*
 * DDK 1.10 bridge payloads that differ from the DDK 1.11 declarations.
 * Reconstructed from m1.10ED5130912 generated bridge headers.
 * SPDX-License-Identifier: MIT
 */
#ifndef PVR_SRV_BRIDGE_DDK110_H
#define PVR_SRV_BRIDGE_DDK110_H
#include <stdint.h>

#define DDK110_BRIDGE_RGXTQ_RGXCREATETRANSFERCONTEXT 0U
#define DDK110_BRIDGE_RGXTQ_RGXDESTROYTRANSFERCONTEXT 1U
struct ddk110_in_rgxdestroytransfercontext {
   uint64_t hTransferContext;
} __attribute__((packed));
struct ddk110_out_rgxdestroytransfercontext {
   int32_t eError;
} __attribute__((packed));
_Static_assert(sizeof(struct ddk110_in_rgxdestroytransfercontext) == 8,
               "DDK 1.10 RGXDestroyTransferContext input ABI");
_Static_assert(sizeof(struct ddk110_out_rgxdestroytransfercontext) == 4,
               "DDK 1.10 RGXDestroyTransferContext output ABI");
struct ddk110_in_rgxcreatetransfercontext {
   uint32_t ui32Priority;
   uint32_t ui32FrameworkCmdize;
   uint64_t psFrameworkCmd;
   uint64_t hPrivData;
} __attribute__((packed));
struct ddk110_out_rgxcreatetransfercontext {
   uint64_t hTransferContext;
   uint32_t eError;
} __attribute__((packed));
_Static_assert(sizeof(struct ddk110_in_rgxcreatetransfercontext) == 24,
               "DDK 1.10 RGXCreateTransferContext input ABI");
_Static_assert(sizeof(struct ddk110_out_rgxcreatetransfercontext) == 12,
               "DDK 1.10 RGXCreateTransferContext output ABI");
#define DDK110_BRIDGE_RGXTA3D_RGXCREATERENDERCONTEXT 10U
#define DDK110_BRIDGE_RGXTA3D_RGXKICKTA3D 12U

struct ddk110_in_rgxcreaterendercontext {
   uint32_t ui32Priority;
   uint64_t sVDMCallStackAddr;
   uint32_t ui32FrameworkCmdize;
   uint64_t psFrameworkCmd;
   uint64_t hPrivData;
} __attribute__((packed));

struct ddk110_out_rgxcreaterendercontext {
   uint64_t hRenderContext;
   uint32_t eError;
} __attribute__((packed));

struct ddk110_in_rgxkickta3d {
   uint64_t hRenderContext;
   uint32_t ui32ClientCacheOpSeqNum;
   uint32_t ui32ClientTAFenceCount;
   uint64_t phClientTAFenceSyncPrimBlock;
   uint64_t pui32ClientTAFenceSyncOffset;
   uint64_t pui32ClientTAFenceValue;
   uint32_t ui32ClientTAUpdateCount;
   uint64_t phClientTAUpdateSyncPrimBlock;
   uint64_t pui32ClientTAUpdateSyncOffset;
   uint64_t pui32ClientTAUpdateValue;
   uint32_t ui32ServerTASyncPrims;
   uint64_t pui32ServerTASyncFlags;
   uint64_t phServerTASyncs;
   uint32_t ui32Client3DFenceCount;
   uint64_t phClient3DFenceSyncPrimBlock;
   uint64_t pui32Client3DFenceSyncOffset;
   uint64_t pui32Client3DFenceValue;
   uint32_t ui32Client3DUpdateCount;
   uint64_t phClient3DUpdateSyncPrimBlock;
   uint64_t pui32Client3DUpdateSyncOffset;
   uint64_t pui32Client3DUpdateValue;
   uint32_t ui32Server3DSyncPrims;
   uint64_t pui32Server3DSyncFlags;
   uint64_t phServer3DSyncs;
   uint64_t hPRFenceUFOSyncPrimBlock;
   uint32_t ui32FRFenceUFOSyncOffset;
   uint32_t ui32FRFenceValue;
   int32_t hCheckFence;
   int32_t hUpdateTimeline;
   uint64_t puiUpdateFenceName;
   int32_t hCheckFence3D;
   int32_t hUpdateTimeline3D;
   uint64_t puiUpdateFenceName3D;
   uint32_t ui32TACmdSize;
   uint64_t psTACmd;
   uint32_t ui323DPRCmdSize;
   uint64_t ps3DPRCmd;
   uint32_t ui323DCmdSize;
   uint64_t ps3DCmd;
   uint32_t ui32ExtJobRef;
   uint32_t bbLastTAInScene;
   uint32_t bbKickTA;
   uint32_t bbKickPR;
   uint32_t bbKick3D;
   uint32_t bbAbort;
   uint32_t ui32PDumpFlags;
   uint64_t hRTDataCleanup;
   uint64_t hZBuffer;
   uint64_t hSBuffer;
   uint64_t hMSAAScratchBuffer;
   uint32_t bbCommitRefCountsTA;
   uint32_t bbCommitRefCounts3D;
   uint32_t ui32SyncPMRCount;
   uint64_t pui32SyncPMRFlags;
   uint64_t phSyncPMRs;
   uint32_t ui32RenderTargetSize;
   uint32_t ui32NumberOfDrawCalls;
   uint32_t ui32NumberOfIndices;
   uint32_t ui32NumberOfMRTs;
   uint64_t ui64Deadline;
   uint64_t ssRobustnessResetReason;
} __attribute__((packed));

struct ddk110_out_rgxkickta3d {
   int32_t hUpdateFence;
   int32_t hUpdateFence3D;
   uint32_t bbCommittedRefCountsTA;
   uint32_t bbCommittedRefCounts3D;
   uint32_t eError;
} __attribute__((packed));

_Static_assert(sizeof(struct ddk110_in_rgxcreaterendercontext) == 32,
               "DDK 1.10 RGXCreateRenderContext input ABI");
_Static_assert(sizeof(struct ddk110_out_rgxcreaterendercontext) == 12,
               "DDK 1.10 RGXCreateRenderContext output ABI");
_Static_assert(sizeof(struct ddk110_in_rgxkickta3d) == 368,
               "DDK 1.10 RGXKickTA3D input ABI");
_Static_assert(sizeof(struct ddk110_out_rgxkickta3d) == 20,
               "DDK 1.10 RGXKickTA3D output ABI");

#define DDK110_BRIDGE_RGXCMP_RGXCREATECOMPUTECONTEXT 0U
#define DDK110_BRIDGE_RGXCMP_RGXDESTROYCOMPUTECONTEXT 1U
#define DDK110_BRIDGE_RGXCMP_RGXKICKCDM 2U

struct ddk110_in_rgxdestroycomputecontext {
   uint64_t hComputeContext;
} __attribute__((packed));

struct ddk110_out_rgxdestroycomputecontext {
   int32_t eError;
} __attribute__((packed));

_Static_assert(sizeof(struct ddk110_in_rgxdestroycomputecontext) == 8,
               "DDK 1.10 RGXDestroyComputeContext input ABI");
_Static_assert(sizeof(struct ddk110_out_rgxdestroycomputecontext) == 4,
               "DDK 1.10 RGXDestroyComputeContext output ABI");

struct ddk110_in_rgxcreatecomputecontext {
   uint32_t ui32Priority;
   uint32_t ui32FrameworkCmdize;
   uint64_t psFrameworkCmd;
   uint64_t hPrivData;
   uint64_t sResumeSignalAddr;
} __attribute__((packed));

struct ddk110_out_rgxcreatecomputecontext {
   uint64_t hComputeContext;
   uint32_t eError;
} __attribute__((packed));

struct ddk110_in_rgxkickcdm {
   uint64_t hComputeContext;
   uint32_t ui32ClientCacheOpSeqNum;
   uint32_t ui32ClientFenceCount;
   uint64_t phClientFenceUFOSyncPrimBlock;
   uint64_t pui32ClientFenceOffset;
   uint64_t pui32ClientFenceValue;
   uint32_t ui32ClientUpdateCount;
   uint64_t phClientUpdateUFOSyncPrimBlock;
   uint64_t pui32ClientUpdateOffset;
   uint64_t pui32ClientUpdateValue;
   uint32_t ui32ServerSyncCount;
   uint64_t pui32ServerSyncFlags;
   uint64_t phServerSyncs;
   int32_t hCheckFenceFd;
   int32_t hUpdateTimeline;
   uint64_t puiUpdateFenceName;
   uint32_t ui32CmdSize;
   uint64_t psDMCmd;
   uint32_t ui32PDumpFlags;
   uint32_t ui32ExtJobRef;
   uint64_t ssRobustnessResetReason;
} __attribute__((packed));

struct ddk110_out_rgxkickcdm {
   int32_t hUpdateFence;
   uint32_t eError;
} __attribute__((packed));

_Static_assert(sizeof(struct ddk110_in_rgxcreatecomputecontext) == 32,
               "DDK 1.10 RGXCreateComputeContext input ABI");
_Static_assert(sizeof(struct ddk110_out_rgxcreatecomputecontext) == 12,
               "DDK 1.10 RGXCreateComputeContext output ABI");
_Static_assert(sizeof(struct ddk110_in_rgxkickcdm) == 132,
               "DDK 1.10 RGXKickCDM input ABI");
_Static_assert(sizeof(struct ddk110_out_rgxkickcdm) == 8,
               "DDK 1.10 RGXKickCDM output ABI");

#define DDK110_BRIDGE_RGXTQ_RGXSUBMITTRANSFER 2U

struct ddk110_in_rgxsubmittransfer {
   uint64_t hTransferContext;
   uint32_t ui32ClientCacheOpSeqNum;
   uint32_t ui32PrepareCount;
   uint64_t pui32ClientFenceCount;
   uint64_t phFenceUFOSyncPrimBlock;
   uint64_t pui32FenceSyncOffset;
   uint64_t pui32FenceValue;
   uint64_t pui32ClientUpdateCount;
   uint64_t phUpdateUFOSyncPrimBlock;
   uint64_t pui32UpdateSyncOffset;
   uint64_t pui32UpdateValue;
   uint64_t pui32ServerSyncCount;
   uint64_t pui32ServerSyncFlags;
   uint64_t phServerSync;
   int32_t hCheckFenceFD;
   int32_t h2DUpdateTimeline;
   int32_t h3DUpdateTimeline;
   uint64_t puiUpdateFenceName;
   uint64_t pui32CommandSize;
   uint64_t pui8FWCommand;
   uint64_t pui32TQPrepareFlags;
   uint32_t ui32ExtJobRef;
   uint32_t ui32SyncPMRCount;
   uint64_t pui32SyncPMRFlags;
   uint64_t phSyncPMRs;
} __attribute__((packed));

struct ddk110_out_rgxsubmittransfer {
   int32_t h2DUpdateFence;
   int32_t h3DUpdateFence;
   uint32_t eError;
} __attribute__((packed));

_Static_assert(sizeof(struct ddk110_in_rgxsubmittransfer) == 172,
               "DDK 1.10 RGXSubmitTransfer input ABI");
_Static_assert(sizeof(struct ddk110_out_rgxsubmittransfer) == 12,
               "DDK 1.10 RGXSubmitTransfer output ABI");

#endif
