#!/usr/bin/env python3
"""Audit selected DDK 1.10 vs DDK 1.11 PowerVR bridge ABI declarations."""
from __future__ import annotations
import re
import sys
import urllib.request

DDK110_COMMIT = "e14904901fe526651e09c85acee63401bc445024"
DDK110_ROOT = (
    "https://raw.githubusercontent.com/HelloVolla/android_kernel_volla_mt6763/"
    + DDK110_COMMIT
    + "/drivers/misc/mediatek/gpu/gpu_rgx/m1.10ED5130912/"
)
DDK111_HEADER = "src/imagination/vulkan/winsys/pvrsrvkm/pvr_srv_bridge_ddk111.h"
DDK110_BRIDGE_HEADER = "src/imagination/vulkan/winsys/pvrsrvkm/pvr_srv_bridge_ddk110.h"
DDK110_TRANSFER_HEADER = "src/imagination/vulkan/winsys/pvrsrvkm/fw-api/pvr_rogue_fwif_ddk110.h"
HEADERS = {
    "rgxta3d": "generated/rgxta3d_bridge/common_rgxta3d_bridge.h",
    "rgxcmp": "generated/rgxcmp_bridge/common_rgxcmp_bridge.h",
    "rgxtq": "generated/rgxtq_bridge/common_rgxtq_bridge.h",
    "bvnc": "hwdefs/km/rgx_bvnc_table_km.h",
}

def fetch(url: str) -> str:
    request = urllib.request.Request(url, headers={"User-Agent": "img-pvr-ddk110-abi-audit"})
    with urllib.request.urlopen(request, timeout=30) as response:
        return response.read().decode("utf-8")

def require(condition: bool, message: str) -> None:
    if not condition:
        raise RuntimeError(message)
    print("PASS:", message)

def field_names(body: str) -> set[str]:
    body = re.sub(r"/\*.*?\*/|//[^\n]*", "", body, flags=re.S)
    result = set()
    for declaration in body.split(";"):
        declaration = declaration.strip()
        if not declaration:
            continue
        match = re.search(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?$", declaration)
        if match:
            result.add(match.group(1))
    return result

def ddk110_fields(source: str, typedef_name: str) -> set[str]:
    pattern = (r"typedef\s+struct\s+" + re.escape(typedef_name)
               + r"_TAG\s*\{(.*?)\}\s*__attribute__\s*\(\(\s*packed\s*\)\)\s*"
               + re.escape(typedef_name) + r"\s*;")
    match = re.search(pattern, source, re.S)
    if not match:
        raise RuntimeError(f"cannot locate DDK 1.10 structure {typedef_name}")
    return field_names(match.group(1))

def ddk111_fields(source: str, direction: str, function: str) -> set[str]:
    name = f"ddk111_{direction}_{function.lower()}"
    pattern = (r"struct\s+" + re.escape(name)
               + r"\s*\{(.*?)\}\s*__attribute__\s*\(\(\s*packed\s*\)\)\s*;")
    match = re.search(pattern, source, re.S)
    if not match:
        raise RuntimeError(f"cannot locate DDK 1.11 structure {name}")
    return field_names(match.group(1))

def macro_value(source: str, macro: str, first_macro: str | None = None) -> int:
    match = re.search(r"^\s*#define\s+" + re.escape(macro) + r"\s+([^\s/]+)", source, re.M)
    if not match:
        raise RuntimeError(f"missing bridge command macro {macro}")
    value = match.group(1).removesuffix("U")
    if value.isdigit():
        return int(value)
    if first_macro and value.startswith(first_macro + "+"):
        first = re.search(r"^\s*#define\s+" + re.escape(first_macro) + r"\s+(\d+)", source, re.M)
        if first:
            return int(first.group(1)) + int(value.split("+", 1)[1])
    raise RuntimeError(f"cannot evaluate {macro}: {value}")

def main() -> int:
    ddk111 = open(DDK111_HEADER, encoding="utf-8").read()
    ddk110_bridge = open(DDK110_BRIDGE_HEADER, encoding="utf-8").read()
    ddk110_transfer = open(DDK110_TRANSFER_HEADER, encoding="utf-8").read()
    ta3d = fetch(DDK110_ROOT + HEADERS["rgxta3d"])
    cmp = fetch(DDK110_ROOT + HEADERS["rgxcmp"])
    tq = fetch(DDK110_ROOT + HEADERS["rgxtq"])
    bvnc = fetch(DDK110_ROOT + HEADERS["bvnc"])
    require("22.87.104.18" in bvnc, "pinned DDK 1.10 reference contains GE8320 BVNC 22.87.104.18")

    for group, function, legacy_source, first_macro in [
        ("RGXTA3D", "RGXCREATERENDERCONTEXT", ta3d, "PVRSRV_BRIDGE_RGXTA3D_CMD_FIRST"),
        ("RGXTA3D", "RGXKICKTA3D", ta3d, "PVRSRV_BRIDGE_RGXTA3D_CMD_FIRST"),
        ("RGXCMP", "RGXCREATECOMPUTECONTEXT", cmp, "PVRSRV_BRIDGE_RGXCMP_CMD_FIRST"),
        ("RGXCMP", "RGXDESTROYCOMPUTECONTEXT", cmp, "PVRSRV_BRIDGE_RGXCMP_CMD_FIRST"),
        ("RGXCMP", "RGXKICKCDM", cmp, "PVRSRV_BRIDGE_RGXCMP_CMD_FIRST"),
        ("RGXTQ", "RGXCREATETRANSFERCONTEXT", tq, "PVRSRV_BRIDGE_RGXTQ_CMD_FIRST"),
        ("RGXTQ", "RGXDESTROYTRANSFERCONTEXT", tq, "PVRSRV_BRIDGE_RGXTQ_CMD_FIRST"),
        ("RGXTQ", "RGXSUBMITTRANSFER", tq, "PVRSRV_BRIDGE_RGXTQ_CMD_FIRST"),
    ]:
        old_value = macro_value(legacy_source, f"PVRSRV_BRIDGE_{group}_{function}", first_macro)
        new_value = macro_value(ddk111, f"DDK111_BRIDGE_{group}_{function}")
        require(old_value == new_value, f"{group}.{function} command index matches ({old_value})")

    old_render = ddk110_fields(ta3d, "PVRSRV_BRIDGE_IN_RGXCREATERENDERCONTEXT")
    new_render = ddk111_fields(ddk111, "in", "rgxcreaterendercontext")
    require("sVDMCallStackAddr" in old_render and "sVDMCallStackAddr" in new_render,
            "render-context declarations share the VDM stack field")
    render_only_new = {"ui32CtxSwitchSize", "psRegs", "ui32StaticRendercontextStateSize",
                       "psStaticRendercontextState", "ui32PackedCCBSizeU8888"}
    require(render_only_new <= new_render - old_render,
            "DDK 1.11 render-context declaration has the known additional fields")

    old_ta = ddk110_fields(ta3d, "PVRSRV_BRIDGE_IN_RGXKICKTA3D")
    new_ta = ddk111_fields(ddk111, "in", "rgxkickta3d")
    legacy_ta_only = {"bbCommitRefCountsTA", "bbCommitRefCounts3D", "ssRobustnessResetReason"}
    require(legacy_ta_only <= old_ta - new_ta,
            "DDK 1.10 TA3D input-only fields differ from DDK 1.11")

    old_ta_out = ddk110_fields(ta3d, "PVRSRV_BRIDGE_OUT_RGXKICKTA3D")
    new_ta_out = ddk111_fields(ddk111, "out", "rgxkickta3d")
    require({"bbCommittedRefCountsTA", "bbCommittedRefCounts3D"} <= old_ta_out - new_ta_out,
            "DDK 1.10 TA3D output refcount fields differ from DDK 1.11")

    old_create_transfer = ddk110_fields(tq, "PVRSRV_BRIDGE_IN_RGXCREATETRANSFERCONTEXT")
    new_create_transfer = ddk111_fields(ddk111, "in", "rgxcreatetransfercontext")
    require(old_create_transfer == {"ui32Priority", "ui32FrameworkCmdize",
                                    "psFrameworkCmd", "hPrivData"},
            "DDK 1.10 transfer-context create payload has four fields")
    require(new_create_transfer - old_create_transfer == {"ui32PackedCCBSizeU8888"},
            "DDK 1.11 transfer-context create adds packed CCB size")
    old_create_transfer_out = ddk110_fields(tq, "PVRSRV_BRIDGE_OUT_RGXCREATETRANSFERCONTEXT")
    new_create_transfer_out = ddk111_fields(ddk111, "out", "rgxcreatetransfercontext")
    require(old_create_transfer_out == new_create_transfer_out,
            "DDK 1.10 and DDK 1.11 transfer-context create outputs match")
    require("struct ddk110_in_rgxcreatetransfercontext" in ddk110_bridge
            and "ui32PackedCCBSizeU8888" not in ddk110_bridge,
            "production transfer-context bridge uses the DDK 1.10 payload")
    require("struct ddk110_fwif_cmd_transfer" in ddk110_transfer
            and "sizeof(struct ddk110_fwif_cmd_transfer) == 0x110" in ddk110_transfer,
            "production transfer command uses the 272-byte DDK 1.10 layout")

    old_transfer = ddk110_fields(tq, "PVRSRV_BRIDGE_IN_RGXSUBMITTRANSFER")
    new_transfer = ddk111_fields(ddk111, "in", "rgxsubmittransfer")
    require(old_transfer == new_transfer,
            "legacy DDK 1.10 and DDK 1.11 RGXSubmitTransfer input fields match")

    old_transfer_out = ddk110_fields(tq, "PVRSRV_BRIDGE_OUT_RGXSUBMITTRANSFER")
    new_transfer_out = ddk111_fields(ddk111, "out", "rgxsubmittransfer")
    require(old_transfer_out == new_transfer_out,
            "legacy DDK 1.10 and DDK 1.11 RGXSubmitTransfer output fields match")

    new_transfer2 = ddk111_fields(ddk111, "in", "rgxsubmittransfer2")
    require({"pui32ServerSyncCount", "pui32ServerSyncFlags", "phServerSync"}
            == new_transfer - new_transfer2,
            "DDK 1.11 SUBMITTRANSFER2 removes the three legacy server-sync fields")

    old_compute_create = ddk110_fields(cmp, "PVRSRV_BRIDGE_IN_RGXCREATECOMPUTECONTEXT")
    new_compute_create = ddk111_fields(ddk111, "in", "rgxcreatecomputecontext")
    require(old_compute_create == {"ui32Priority", "ui32FrameworkCmdize",
                                   "psFrameworkCmd", "hPrivData", "sResumeSignalAddr"},
            "DDK 1.10 compute-context create has its legacy five-field payload")
    require(new_compute_create - old_compute_create ==
            {"ui32StaticComputecontextStateSize", "psStaticComputecontextState",
             "ui32PackedCCBSizeU88"},
            "DDK 1.11 compute-context create adds static state and packed CCB size")
    require("struct ddk110_in_rgxcreatecomputecontext" in ddk110_bridge
            and "struct ddk110_in_rgxdestroycomputecontext" in ddk110_bridge
            and "struct ddk110_in_rgxkickcdm" in ddk110_bridge,
            "production compute create/destroy/kick bridge payloads are modeled")
    old_cdm = ddk110_fields(cmp, "PVRSRV_BRIDGE_IN_RGXKICKCDM")
    new_cdm = ddk111_fields(ddk111, "in", "rgxkickcdm")
    require("ssRobustnessResetReason" in old_cdm - new_cdm,
            "DDK 1.10 CDM robustness-reset field is absent from DDK 1.11")

    print("DDK ABI audit passed: command indices checked; known payload-layout drift detected.")
    print("Not proof of structure sizes, offsets, pointer conversion, or runtime compatibility.")
    return 0

if __name__ == "__main__":
    try:
        sys.exit(main())
    except Exception as error:
        print(f"DDK ABI audit failed: {error}", file=sys.stderr)
        sys.exit(1)
