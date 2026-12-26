# NUTMEG ANENA-R02 | explicit wire / execution split
SPDX-License-Identifier: 0BSD

RELEASE HOLD. Additive response to independently inspected ANENA-R01 evidence. Preserve tested source 6928bb60fa69c7b945dea2f1013fe706c233d062 and R01 receipt. LR32 compiled; RTL64 rejected at the required endian guard (1234 != 4321). No RTL64 object exists in the supplied archive. No mutation of R01.

## R02 experiment
Three separately named profiles:
- LR32: RV32IMAC / ILP32 / ELF32 little-endian, comparison control.
- RV64LE_BRIDGE: RV64IMAC / LP64 / ELF64 little-endian, with the same explicit ALPINE BE64 wire encoding, HEAD, CHORUS, FOOTBALL and MAESTRO. Independent new route, not a replacement or accepted fallback for RTL64.
- RTL64: RV64IMAC / requested LP64 / ELF64 big-endian, still required for the original dual-endian experiment and still experimental.

New adapter NUTMEG_ANENA_R02_CORE.cpp preserves all seven exports and all shared algorithms. Exactly one profile must be defined. The new bridge enforces native 64-bit little-endian compilation; true RTL64 continues to require native big-endian. No forced predefined macros, header editing or byte-order relabeling. The 48/80/128-byte records and region identity rules are unchanged. The existing common-core byte codecs do not require host byte order to match wire byte order.

NUTMEG_ANENA_R02_QUAL.ps1 retains eight selected source pins and prior tool fingerprints/signature checks. Before each object compile, record actual predefined __riscv_xlen and __BYTE_ORDER__ with a separate compiler macro preflight; mismatches stop that case and preserve the evidence without creating an object. Independently inspect each emitted ELF with raw header checks and llvm-readobj, including seven exports and observed undefined names. A result LE_PAIR_INSPECTED_RTL64_HOLD is only a partial object result; THREE_ELF_OBJECTS_INSPECTED does not imply runtime/ABI acceptance. All evidence goes into new NUTMEG-ANENA-R02 paths. New scoped operator authorization required. New source and runner not compiled/executed in this authoring turn.

R01 LR32 unresolved __stack_chk_guard, __stack_chk_fail, memcpy, memset remain link dependencies. Do not disable stack protector or create dummy runtime functions. Native MSVC production restriction unchanged; experimental LLVM only. No link, runtime, real shared-memory migration, durable checkpoint, scheduler, network, aggregate 4 GiB admission or release acceptance. True BE frontend/backend, ABI and suitable hardware qualification remain separate. RELEASE HOLD.
