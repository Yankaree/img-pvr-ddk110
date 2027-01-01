/*
 * DDK 1.10 bridge payloads that differ from the DDK 1.11 declarations.
 * Reconstructed from m1.10ED5130912 generated bridge headers.
 * SPDX-License-Identifier: MIT
 */
#ifndef PVR_SRV_BRIDGE_DDK110_H
#define PVR_SRV_BRIDGE_DDK110_H
#include <stdint.h>

#define DDK110_BRIDGE_RGXTQ_RGXCREATETRANSFERCONTEXT 0U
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
#endif
