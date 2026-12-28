<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# BLEEDING R02 rebatch: active scheduling index

User authorized a fresh rebatch and retirement of old lot numbers as information. Entry PR703 c6800f791a086416d9023a37d30bd8512adac1c6, tree 0a65d00dae72765c2b81078a9d9bfb5984706c2e. Open/draft/unmerged, no independent review submissions at entry. Scope: scheduling reorganization, not a change to the operand contract, proof criteria, or release. **R01 lot numbers are RETIRED for scheduling, retained as historical information. No old obligation is retired.** Original [R01 lot register](../LOTS.tsv) blob 998e0719269c8877e02926a73b8e20989aa75fe2 and [vectors](../VECTORS.tsv) blob 1129bfa4adcf73ff2b506472280fbd6ce37da49f unchanged; original station chapters and qualification remain the exact evidence requirements (translate IDs using GATES.tsv). Earlier PR description snapshots are historical. No original receipt is relabeled, deleted or treated as accepted. This plan is not independent technical approval.

## Fresh lots

18 core lots, each with distinct implementation /I and independent validation /V gates. 36 gates, 57 exact translated prerequisite edges. Five core batches group work for navigation, not extra barriers. Three projects and six stations unchanged. A lot closes only when both gates are independently accepted; gate readiness follows the individual edges, NOT whole-lot completion or batch order. Thus BR02-03/I may become admissible after BR02-01/I and BR02-02/I without waiting for their /V gates, exactly as in R01. The /V reviewer remains separate from the implementer. All 18 core lots open, 0 accepted; all 36 gates HOLD. L01/L03 author deliverables carry as proposals to BR02-01/I and BR02-02/I, L02/L04 preparation remains blocked, not new approvals. No duplicate denominator.

| Batch | New lot | Project | Scope | Retired R01 IDs |
| --- | --- | --- | --- | --- |
| R02-A-ADMISSION | BR02-01 | P0 | ZERO request | L01,L02 |
| R02-A-ADMISSION | BR02-02 | P1 | ONE request | L03,L04 |
| R02-A-ADMISSION | BR02-03 | PN | NULL contract | L05,L06 |
| R02-B-IDENTITY | BR02-04 | P0 | Win32 representation | L07,L08 |
| R02-B-IDENTITY | BR02-05 | P1 | AMD64 representation | L09,L10 |
| R02-B-IDENTITY | BR02-06 | PN | Ordered projection | L11,L12 |
| R02-B-IDENTITY | BR02-07 | P0 | P0 exact matching | L13,L14 |
| R02-B-IDENTITY | BR02-08 | P1 | P1 exact matching | L15,L16 |
| R02-B-IDENTITY | BR02-09 | PN | Pair exact matching | L17,L18 |
| R02-C-INTEGRATION | BR02-10 | P0 | Win32 TARGETTING | L19,L20 |
| R02-C-INTEGRATION | BR02-11 | P1 | AMD64 controls | L21,L22 |
| R02-C-INTEGRATION | BR02-12 | PN | Cohort reconciliation | L23,L24 |
| R02-D-NATIVE | BR02-13 | P0 | Win32 native evidence | L25,L26 |
| R02-D-NATIVE | BR02-14 | P1 | AMD64 native evidence | L27,L28 |
| R02-D-NATIVE | BR02-15 | PN | Paired recovery | L29,L30 |
| R02-E-DISPOSITION | BR02-16 | P0 | P0 handoff | L31,L32 |
| R02-E-DISPOSITION | BR02-17 | P1 | P1 handoff | L33,L34 |
| R02-E-DISPOSITION | BR02-18 | PN | Program disposition | L35,L36 |

[Active lot register](LOTS.tsv); [gate register and historical crosswalk](GATES.tsv). Both TSV files carry this full root grant as sidecar. The gate map is bijective; every old work/evidence/station field preserved, every predecessor maps back in original order, no extra or omitted dependency. Fresh author-side graph validation: 36 unique historical and current gate IDs, 57 translated edges, 14 acyclic topological waves. Original independent roots map to BR02-01/I and BR02-02/I. Wave sizes: 2,3,3,3,3,3,3,3,3,3,3,2,1,1. This is schedule arithmetic, not acceptance.

## First active work

- BR02-01/I and BR02-02/I: independently review the existing exact [root handoff](../DEBATE_B01_ROOT_REVIEW_HANDOFF_R01.md) and [runtime corpus](../DEBATE_B01_ROOT_RUNTIME_R01.md). Require attributable decisions with source, scope and dissent. Native qualification remains NOT_TESTED. Use current repository policy and approved offline MSVC toolchain and aggregate admission; no inferred acceptance from user authorization to continue.
- BR02-01/V and BR02-02/V: formal work waits for its own accepted I gate. Prior L02 and L04 freshness evidence remain proposals.
- BR02-03/I and /V: explicit null contract remains exploratory until its actual gate prerequisites and decision. No default selection, no third Windows ABI.
- All later gates follow GATES.tsv. [R01 closure audit](../FRONT_PAGE_CLOSURE_AUDIT_R01.md) supplies historical blocker context, not a new acceptance table.

## Separate mathematical LAB batch

R02-F-MATH is a separate exploratory lane of four fresh LAB lots, defined in [MATH-LAB.md](MATH-LAB.md). No edges added to the original 57 and no release dependency waived or created. Math work cannot certify PE selector, native storage, physics, authentication, TARGETTING or release. Adoption into production requires separately reviewed scope and exact revision-bound regression. The SILVERTHREAD/UNBLOCKEDNCHANGE SDC plan remains 15 lots / 28 edges, unchanged; it is outside this rebatch, as are IDR and other prior supplements.

## Custody and stop

[Exact previous front-page snapshot](PR703_FRONT_PAGE_R01.md) is retained verbatim; this plan provides its full grant sidecar for first-party material only; external references retain their rights. [Original long snapshot](../PR703_DESCRIPTION_ARCHIVE_R01.md) remains retained. The parent index now points here; no historical lot file is physically moved or edited. No automatic status migration, no merge, no gate or source policy relaxation. Any change in semantics or dependency requires a new explicit revision, provenance and review. Independent PENCE, native MSVC, actual memory and release HOLD. Existing exact pins, ALONZ WIDE64, 4GiB aggregate and 4096-byte pages, no STD/POSIX, exact arithmetic and original controls unchanged. Accessible textual IDs and status; assistive review pending. Chosen, never assumed.
