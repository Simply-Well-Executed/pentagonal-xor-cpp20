<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR GLINT / JUMP reversible spectrum / ITEM06 author challenge R01

Entry PR #703 HEAD f727c6894b6f07cbfc1786d1fade193fbb92a1b1; branch bleeding/universal-bleed-r01. Explicit user scope: all seven intervals, exact reciprocal coordinate scaling and reverse transformations, invalid band identifiers, additive native MSVC C++20 regression preparation, frozen evidence and attribution. BT02-04 author LAB only. [R03 inventory](QUASTAR-ADDITIVE-INVENTORY-R03.md) unchanged; no new gate, denominator, frequency assignment or production API.

## Frozen source and exact oracle

PROMIBARB R02 header a8d34c4234be04263aaa2a5c8219dd4891ff8c03, fixture c86a8081382d994650eae892752fc7e82c83e1db and notes 235442f3abf0734c0c4da29cc8e61bc5f56cef31; HEXIBITE R01 header 1a11eb893267611e7f96d01c474be5b13adcd362; COREAO R03 5cd34455f1b650f1de7e653b40d99d04acb4fdb7; ITEM05 fixture e535db22fc2e8dfad9355a5c40e1ac9e08fb2963 and notes 60135bb177d1f466c182e44e1382dea7cf095d2a. Read or re-identified at entry. The frozen spectrum() accepts exactly U64 band IDs 1..7 and returns source plus nominal, GLINT and JUMP endpoints; rejection precedes assignment. The nominal GHz labels below are the frozen LAB reference, not independent verification of a regulatory allocation. The transformed columns are rational coordinate witnesses only, not physical RF outputs or authorized emissions.

| Band | Nominal (GHz label) | GLINT raw rational | JUMP | Nominal width |
|---|---|---|---|---:|
| L | 1..2 | 1/3..2/3 | 3..6 | 1 |
| S | 2..4 | 2/3..4/3 | 6..12 | 2 |
| C | 4..8 | 4/3..8/3 | 12..24 | 4 |
| X | 8..12 | 8/3..12/3 | 24..36 | 4 |
| Ku | 12..18 | 12/3..18/3 | 36..54 | 6 |
| K | 18..27 | 18/3..27/3 | 54..81 | 9 |
| Ka | 27..40 | 27/3..40/3 | 81..120 | 13 |

No rounding or reduction of raw source fractions. Shared boundary values do not establish open/closed endpoint ownership, selection of a unique band for a point, or permission to transmit. Operation K/Ka from ITEM05 and Band K/Ka remain distinct types and axes.

## PENNYWORTH exact reversibility

For any endpoint x in the declared reference, let g=x/3 and j=3*x. Scaling factors 1/3 and 3 are multiplicative inverses. Hence 3*g=x, j/3=x, and j=9*g (equivalently j/9=g). This also holds for interval widths and all real/rational x algebraically, but the fixture tests only 14 canonical endpoint occurrences (eight distinct endpoint values). No general production inverse/normalization API is introduced. In particular, JUMP is nine times the numerical GLINT value, not three times. The historical R02 fixture's numerator-only relation 3*glint.n=jump.n remains valid for the raw fields, but is not a numerical ratio of the coordinates.

Use positive denominators and exact cross multiplication: (3*g.n)*x.d=x.n*g.d; j.n*x.d=x.n*(3*j.d); j.n*g.d=(9*g.n)*j.d. The three equations verify both inverse-to-nominal paths and the direct branch ratio. Widths have denominators 1,3,1, so summed raw numerator widths 39,39,117 represent spans 39,13,117 respectively; no gap between adjacent endpoints within a lane and no positive-width overlap. This proves coordinate consistency, not physical frequency conversion, sideband generation, propagation speed, power, oscillator design or modulation.

## Regression census

| Family | Authored calls / witnesses |
|---|---:|
| Seeded valid lookup | 63 |
| Seeded invalid lookup | 63 |
| Fresh geometry lookups | 7 |
| Total spectrum API calls | 133 (70 success / 63 rejection expected) |
| Endpoint occurrences x three exact equations | 42 equations |
| Width triples and positivity | 7 band witnesses |
| Shared boundaries x three lanes | 18 equality witnesses |
| Total spans | 3 raw numerator sums |

Nine seeds: seven canonical prior spectra, empty, and malformed signed/zero-denominator fields plus unnamed band. Invalid IDs: 0,8,9,0xffffffff,0x100000001,2^63,2^64-1. The high-word value whose low 32 bits equal 1 is a truncation control. All represented fields are compared on success/rejection; no raw padding comparison. Malformed seeds are only prior output values, not admitted input records; retaining them on rejection is not validation. Rejected calls must not mutate source or endpoints. Exact oracle enumerated author-side from eight declared edges; C++ table explicitly literal and no production lookup used for expected values. No execution of the C++ fixture. Counts describe one authored traversal, not constexpr/runtime/architecture multiples.

## WIDE64 and qualification

Validate all raw fields against canonical literals before arithmetic; numerators positive <=120, denominators 1 or 3. Endpoint cross-product intermediates conservatively <=9*120*3=3240; widths and cumulative sums <=117 on canonical traversal. No arithmetic on malformed seed values, shift by 63 on U64 only, nonzero modulo 9, first+i<=16, i-1 guarded. No rounding, narrowing, new standard headers, heap, external dependencies, production registration or workflow edits. [Fixture](../../../tests/BIOFIZZ_QUASTAR_GLINT_JUMP_ITEM06_R01_test.cpp) provides per-seed static assertions, fresh geometry controls, runtime traversal with volatile start read; emitted calls may be folded. Offline approved Windows native MSVC Win32/AMD64 /Od and /O2; exit 0 expected, 1 flags, 2 lookup/retention, 3 geometry. Compiler/linker/source/binary hashes, actual CRE/STD/CRT/POSIX imports/defaultlibs/startup and emitted ISA, aggregate 4 GiB/4096-byte-page admission pending. Native NOT_TESTED. Textual table and explicit exit meanings supplied; assistive verification NOT_TESTED. Canonical 0BSD root PENNYWORTH and appended actual Git blob attribution; independent PENCE pending.

Entry PR open/draft/unmerged; no reviews returned; two successful, two pending and one failed EXCITE workflow at entry, not receipts for this fixture. No manual dispatch/rerun. Preserve failures and frozen ITEM01-05. Existing 37-item inventory, 18 core lots /36 gates /57 edges, four math lots, 15 SDC lots and six BT02 supplemental lots unchanged. Proposed items 38-42 remain exploratory, not adopted here. Next author item 07 signed duplex; no full evaluate/bind or real RF qualification in this item. BR02-01/I and BR02-02/I remain HOLD. Chosen, never assumed. RELEASE HOLD.
