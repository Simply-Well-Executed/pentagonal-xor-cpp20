# TALON-R05 | partial object qualification and width/orientation clarification
SPDX-License-Identifier: 0BSD

RELEASE HOLD. Tested source 815243b76d57838feb4b4b565103ee467cc9aaa7. Operator UTC 2026-12-26T06:26:37.7819548+00:00. R05 authorization scoped to that experiment. Operator source ZIP SHA256 C9669075D32AB4469312F8763081025D17BF5C512964CCF66D86157E8787F25E, source ZIP itself not examined.

Actual uploaded evidence ZIP independently opened in Python in this review: SHA256 C5FE5BEE20776B64F1A9918893E2325DDB195DCAE02A3A77F4E22ADB689CD3A7; CRC clean, 46 unique files, exact inventory and 45/45 manifest byte lengths and SHA256 verified. Manifest SHA256 ADCC45F12E10D133CBD794F7845B551A60366222F7EBEBD1DF84DA0351F8316E. Source ledger lists 21 selected blob IDs matching pinned collector readback; not full repository attestation. Seven preflight/compile/inspection exit records all zero. No RTL64 object. Independent raw ELF header, section and symbol parsing:

| Candidate | Class/data | Object bytes | Executable bytes | Sections | Relocations | Defined global function exports |
|---|---|---:|---:|---:|---:|---:|
| LR32 | ELF32 LE | 69540 | 30788 | 168 | 1578 | 19 |
| LRTRL4326 | ELF64 LE | 89808 | 28642 | 166 | 1447 | 19 |

Both ET_REL, EM_RISCV=243, flags=1. LR32 object SHA256 BC564554D7A3DEEE8545679EEA2DAAB8E5F632BB7F1787C7534D219B2BE21DF7; LRTRL4326 SHA256 323147AC3B935AECA27E0F208B6E91DDA61874E9DDED25BCF8EBFEB35FA5FC35. Both define all 19 expected exports, including nutmeg_supine_bus, nutmeg_alpine_gate, nutmeg_prism_step. Both have precisely four named undefined symbols: __stack_chk_fail, __stack_chk_guard, memcpy, memset. Compilation including static assertions succeeded; no runtime execution. RTL64 macro report still defines __riscv_xlen 64 and __BYTE_ORDER__ __ORDER_LITTLE_ENDIAN__; preflight rejected before object attempt. All three macro query exits zero, not evidence of endian support.

R04 archive also independently reopened in this review: SHA256 2B6807E050D5F8150A066A7D75D109AAE00D8E04B30D308B8DF517FAFB26B7FF, CRC clean, exact 35-row manifest verified, no object. LR32 stderr corroborates two misleading-indentation, five ambiguous decode and six static assertion diagnostics. Present review verifies these facts, not the timing of earlier inspection claims. R05 repaired those compile blockers.

## Width and representation clarification
User observes 32-bit values fit within 64-bit containers, but arbitrary 64-bit values cannot fit within a single 32-bit container. Width and endian order are independent. Unsigned widening zero-extends; narrowing must check high limb zero or retain both 32-bit limbs. For V=(H<<32)|L, the v4 SUPINE bus stores LE32(L) followed by LE32(H); ALPINE gate stores BE64(V). No truncation, whole-record reversal or wire changes. 32-byte base is 256 bits, distinct from 32-bit machine width; four 64-bit words are represented by eight 32-bit limbs. A proposed architecture prioritizes LRTRL4326 as wide execution envelope and LR32 as compact compatible route, not loading an ELF32 object directly into an ELF64 process. True RTL64 BE remains separately required until explicitly revised. Do not infer a canonical retirement from this observation. No source changes in this receipt.

LRTRL4326 code payload is 2146 bytes (6.97%) smaller than LR32, while total relocatable object is 20268 bytes larger; neither is measured runtime speed. Next suggested qualification: native MSVC regression for shared header fixes, exact cross-width runtime witness comparison using independently qualified execution environments, link/security dependency closure, durable v4 checkpoint, resource admission, fault injection. No OS boot, mixed-class linking, real N+1, full toolchain closure or release acceptance. Preserve stack protection and all gates.
