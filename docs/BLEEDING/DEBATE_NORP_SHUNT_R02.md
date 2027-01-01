<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# NORP SHUNT R02: five BUS rows, crosshair on the left

EXPLORATORY / LAB. Operator correction to the prospective architecture in [NORP FLIGHT R01](DEBATE_NORP_FLIGHT_R01.md), blob 26612b2095fa654fd18da2f9b13b44b6b210ff35. Entry HEAD 6131a7c35a7aceeeb3276d10260e91c5acae0242, tree 9f852e9e94b22f59b8a3f734c313e8aa10053a8a, PR 703 open, draft, unmerged. Preserve R01 exactly as historical evidence; its provisional stacked-gate wiring is not the desired prospective architecture. No source, gate, frozen protocol or formal lot changed. [AGENTS](../../AGENTS.md), [STANDARD/1](../STANDARD.md).

## X1 ASSERT: operator correction

Use SHUNT with XOR rather than VAULT (operator term for multi-gating). Operator rejects the earlier proposed VAULT arrangement for this candidate, not a universal proof that all multi-gate circuits fail. Each row is a BUS in the project-local logical PLC model. Preserve the operator's notation n=x, with x described as the "decismile"; its precise domain and encoding are not yet established. Crosshair on the left; arithmetic a+b on the right. Requested expression is 3a ^ 3b. No extra gates inferred or activated.

| Operator designation | BUS role | Historical FLIGHT position |
| --- | --- | --- |
| 1 XOR | XOR | Rear PURPLE |
| 2 XOR | XAND | Central GREEN proxy |
| 3 XOR | AND | Inline GREEN ALIGATOR |
| 4 XOR | OR | BLUE CHILD |
| 5 XOR | NOP | RED CROCODILE |

For the proposed diagnostic below the numbers are BUS identifiers, not counts of repeated physical XOR operations. Operator's mapping retained exactly; interpreting the identifiers as literal repetition would require additional definitions. Existing [SWE::XAND](../../shared/XAND.hpp) blob 3e6dac9e027d1cf877602f0c2d192a02effb81e3 remains equivalence/XNOR, not silently redefined. Existing [NORP arithmetic](../../shared/VECTORLONGA_NORP_PROXY_R13.hpp) blob 3c2f5ed53b865a9acdfb3995d85f1011ea65f9c2 remains B+(C-D); neither it nor signed residuals, source references or exact denominator evidence are changed.

## X2 CHALLENGE: keep the crosshair unresolved until it is proved

Write the requested comparison with XOR on the left and total on the right: (3*a) XOR (3*b) ?= a+b. For this diagnostic only, interpret 3a as integer multiplication, ^ as bitwise XOR, and a,b as bits. This is an author-selected interpretation, not a claim about the operator's undefined decismile encoding.

| Input row x | a | b | 3a XOR 3b | a+b | XOR | XAND | AND | OR | NOP(a) |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| 1 | 0 | 1 | 3 | 1 | 1 | 0 | 0 | 1 | 0 |
| 2 | 1 | 0 | 3 | 1 | 1 | 0 | 0 | 1 | 1 |
| 3 | 1 | 1 | 0 | 2 | 0 | 1 | 1 | 1 | 1 |

The left expression equals 3*(a XOR b) for binary a,b; it is not the arithmetic total under this encoding. At a=b=1, 3 XOR 3=0 but a+b=2. Direct equality holds only at 0,0 in the four binary rows. An additional author-selected decimal digit domain 0..9 for each operand was checked: 1/100 direct equalities. This does not establish the user's intended decismile domain. Ordinary repeated XOR of unencoded inputs and constants is affine over GF(2); it cannot create AND or OR because their two-input truth-table parity across four rows is odd. A fixed or data-dependent encoding/decoder can supply nonlinear information, but must be explicit. XOR cancellation is reversible only with the other operand or separate evidence. Do not recover missing input by guessing.

## X3 RECONCILE: proposed BUS encoding rather than a gate cascade

One separate, illustrative finite representation chooses x=2a+b (decimal row index 0..3), and sets n=x within that representation only. Each BUS truth mask is constructed as an XOR of disjoint one-hot row witnesses. The five masks, in operator BUS order, are 0x6,0x9,0x8,0xE,0xC. NOP means preserve a, not a machine instruction, absent request or numeric zero.

| BUS | Asserted rows | Disjoint-mask XOR |
| --- | --- | --- |
| 1 XOR | 1,2 | 0x2 XOR 0x4 = 0x6 |
| 2 XAND | 0,3 | 0x1 XOR 0x8 = 0x9 |
| 3 AND | 3 | 0x8 |
| 4 OR | 1,2,3 | 0x2 XOR 0x4 XOR 0x8 = 0xE |
| 5 NOP | 2,3 | 0x4 XOR 0x8 = 0xC |

This represents truth tables without cascading five gates in a live path. It does not claim to synthesize those truth values from only raw XOR, or avoid the cost of encoding and row selection. The rows, masks and decoding assumptions must remain separate from the operator's original mapping until reviewed.

For the exact binary TOTAL, pack the four known arithmetic results 0,1,1,2 into disjoint two-bit lanes of one word: (0 shifted by 0) XOR (1 shifted by 2) XOR (1 shifted by 4) XOR (2 shifted by 6) = 0x94. The selected two-bit lane at index x gives a+b. The requested raw crosshair instead packs 0,3,3,0 into 0x3C. No carry or borrow is silently discarded; no claim that the packed words are equal. Lane extraction (or indexed lookup) and the known result table are additional operations/data, not a pure XOR-only arithmetic adder. This is a finite author-proposed encoding witness, not a production PLC or an implementation of the unresolved decismile model.

Actual same-author orchestration: 20/20 mask-bit expectations and 8/8 packed-lane expectations matched; direct expression counterexamples retained. Four binary pairs and 100 decimal digit pairs are overlapping diagnostic domains, not formal vectors or independent acceptance. No C++ execution, native PLC, benchmark, I/O or new multi-gate circuit. CLEAN_FOLD equivalence of the requested raw expression to arithmetic SUM is not established; NEAT_FOLD speed claims remain HOLD. Obtain the exact decismile encoding, BUS input/output and treatment of both asserted operands before freezing a different protocol. Use WIDE64 and proven bounds before any prospective arithmetic or shift, preserve invalid inputs, original sources and separate signed rational evidence.

Entry workflows 5 success, 3 failure (EXCITE, HEXADI, LADDERDI), 3 unfinished (Checks and both PR-PARITY). Reviews, threads and comments empty. POSH/GLONASS/HEXADI/OCTANE blockers remain; no corrective gate patch or toolchain install. Preserve 3 projects, 6 stations, 6 batches, 36 lots, 57 edges, 64 BLEEDING vectors, 24 NOP-CX vectors, original 15 attachments, 30 research references, 45 CROWN obligations, 28 unverified journal candidates, IP1/IP2 333/366, prior INTRIGUE snapshot and attribution gaps 1810/62 (not refreshed). L01/L03 independent review and L04 freshness R02 oracle review still HOLD, L02/L04 formal evaluation HOLD, L05 blocked, 0/36 accepted. No additional lot or denominator.

Native Windows MSVC C++20 only, offline, separate x86/AMD64 receipts, no outside libraries or STD/POSIX core, ALONZ/WIDE64, exact rational/ties-to-odd where applicable, CMake/CTest 3.30.0, PowerShell 7.7.0, 4 GiB aggregate with restart overlap, 4096-byte pages, i486 research/i586 reviewed fallback, TARGETTING R12 and PRECISE R13 unchanged. Native NOT_TESTED; independent PENCE and accessibility review pending. First-party document carries full root grant; no external material imported. No approval, merge or release. Failure never becomes policy. Chosen, never assumed.
