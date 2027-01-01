<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR PHASE-SHIFT-KEYSVINLINE / ITEM04 author challenge R01

Entry PR #703 HEAD 1a1fdbd08e1fa014080cbc168e1777be437161fd; branch bleeding/universal-bleed-r01. User explicitly authorized ordered N/G=A and N/B=AC challenges, unauthorized operand rejection, retention of the undefined numerical phase contract, additive native MSVC C++20 regression preparation and attribution reconciliation. BT02-04 author LAB only. [R03 inventory](QUASTAR-ADDITIVE-INVENTORY-R03.md) remains frozen. No new gate, denominator, protocol, physical transmitter or key schedule.

## Authority and source lineage

- TONAR HEXIBITE R01 header 1a11eb893267611e7f96d01c474be5b13adcd362; [R01 notes](QUASTAR-TONAR-HEXIBITE-R01.md) blob 1e5ad23d248375ec54cbbaf2c2a35f14b6a3ee9e. keysvinline accepts exactly from=N and to=G or B; it retains ordered operands and sets derived=A or AC, numeric_defined=false. Rejects before assigning output. KEYSVINLINE_NUMERIC_DEFINED and TONAR_NUMERIC_DEFINED are false.
- PROMIBARB R02 header a8d34c4234be04263aaa2a5c8219dd4891ff8c03; route(beacon_ka,...) uses the R01 function, retaining its metadata, setting has_phase and intentional_tx_model true on success. Rejects before assigning output. The latter flag is a declared model intent, NOT modeled_cast, payload admission, physical RF, a permission to transmit, or a real cryptographic operation. Passive K and operation-mode census are Item05, not this increment.
- Frozen R01 fixture acf0612b4c6548e9ef9fea3b1ab456546138d031, R02 fixture c86a8081382d994650eae892752fc7e82c83e1db, prior ITEM01/02/03 and their evidence retained. No new coefficient for A or AC; no inference from ARC. No commutative, associative, inverse, numerical angle, timing or phase law established.

## Ordered relation proof

| FROM / TO | N | G | B | A | AC |
|---|---|---|---|---|---|
| N | reject | A | AC | reject | reject |
| G | reject | reject | reject | reject | reject |
| B | reject | reject | reject | reject | reject |
| A | reject | reject | reject | reject | reject |
| AC | reject | reject | reject | reject | reject |

The exact admitted relation consists of two ordered pairs: (N,G) and (N,B). Source predicate is false for every other underlying U64 value pair, including reverse pairs, repeated operands, output tags used as inputs, zero and unnamed enum values. This follows from inspection of the frozen predicate, not an exhaustive 2^128 native execution. There is no reverse route admitted and the relation is not commutative. The named-only matrix has 25 pairs (2 accepted, 23 rejected). Numeric tags N=1,G=2,B=3,A=4,AC=5; enum values are identifiers, not magnitudes or IEEE PHY characteristics.

## Authored regression corpus

Nine operand tokens: zero; the five named enum values; 6; 2^63; 2^64-1. Fixed U64 underlying enum permits these cast controls without arithmetic truncation. Cartesian product 81 ordered pairs (2 valid, 79 rejected). A literal table is independent of the production predicate; static assertions pin named enum encodings. Six explicit phase output seeds: default; canonical A; canonical AC; wrong derived plus true numeric flag; reversed route plus true flag; high-bit/maximum/unnamed tags plus true flag. The wrapper additionally traverses all four combinations of has_phase and intentional_tx_model per phase seed, with six associated mode sentinels (not full mode-input enumeration).

| API | Seeds | Pairs per seed | Expected accept | Expected reject | Calls |
|---|---:|---:|---:|---:|---:|
| R01 keysvinline | 6 | 81 | 12 | 474 | 486 |
| R02 route(beacon_ka) | 24 | 81 | 48 | 1896 | 1944 |
| Total | | | 60 | 2370 | 2430 |

Every successful result must preserve input order and exact derived tag and set numeric_defined=false even from stale true output seeds. Every rejection must preserve every represented output field, including stale true flags, not raw padding; preservation does not certify the caller's seed. Wrapper success sets both logical flags true; rejection cannot mint a route or clear prior evidence. Author-side exact integer enumeration of the nine-token domain verified pair census and both reverse rejections against a two-entry expected relation; no execution of C++ was performed. Counts are per authored full traversal, not unique operand pairs across both APIs or multiplied by constexpr/runtime/architecture. No full evaluate/bind or RF admission qualification in this item.

## Handoff, bounds and accessibility

Fixture [BIOFIZZ_QUASTAR_KEYSVINLINE_ITEM04_R01_test.cpp](../../../tests/BIOFIZZ_QUASTAR_KEYSVINLINE_ITEM04_R01_test.cpp) uses explicit WIDE64 bounded loop indices, one U64 shift by 63 (valid for a 64-bit operand), bitwise all-ones sentinel, no floating point, allocation, standard headers or new external dependency. Index guards and fixed loops keep all array accesses in bounds; modulo divisor 6 is nonzero and first+i<=10. Native Windows MSVC C++20 only, Win32/AMD64 /Od and /O2 on approved offline host. Per-seed static assertions plus main with volatile start-index read; optimizer may fold some calls, no emitted-call guarantee. Exit 0 expected; 1 qualification/numeric flags, 2 direct route, 3 wrapper. Text matrix, explicit accept/reject and exit meanings provided; assistive verification NOT_TESTED. Compiler/linker/source/binary hashes, actual imports/defaultlibs/startup/ISA/CRE/STD/CRT/POSIX, aggregate 4 GiB /4096-byte page evidence pending. No native toolchain run, production registration or workflow modification. Full root 0BSD PENNYWORTH and actual blob IDs appended to attribution; independent PENCE pending.

Entry PR open/draft/unmerged; no reviews returned; two success, two pending and one failure (EXCITE) existing workflows at entry, not native receipts for this fixture. No manual dispatch or rerun. No change to 37 conversation items, 18 core lots /36 gates /57 edges, four math lots, 15 SDC lots, six BT02 supplemental lots. Next author item 05 K/Ka operational separation; independent BR02-01/I and BR02-02/I remain HOLD. Chosen, never assumed. RELEASE HOLD.
