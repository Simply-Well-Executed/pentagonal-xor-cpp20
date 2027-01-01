<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR 6ndy / EULER'S JIG / ITEM10 author challenge R01

Entry PR #703 HEAD 078e9a9b315ae7fcc5e9bf0c51f6cb5c216337c5; branch bleeding/universal-bleed-r01. User explicitly authorizes all six N/S/E actor permutations, invalid pole controls, WEST inverted T, exact 24:32:40 geometry/trigonometry, undefined 6ndy safeguards, additive native MSVC C++20 regression and attribution. BT02-04 author LAB only. Frozen [inventory R03](QUASTAR-ADDITIVE-INVENTORY-R03.md) item10; overlaps item13 drawing reference without completing its separate review. No new production rule, gate, denominator or actor binding.

## Source authority

PROMIBARB R02 header a8d34c4234be04263aaa2a5c8219dd4891ff8c03 and notes 235442f3abf0734c0c4da29cc8e61bc5f56cef31; TRI TRANSPHASE R02 461d5e372bc8c70ccd571c565f232b48f9e71378; original JIG 4ea3f8ef4ca463ac77b3b78748e4f5b2d3f35888. Read at entry. Topology accepts exactly three distinct ordered pole values in 1..3; invokes original geometry then assigns output once. Actor array indices correspond to Buf33, Vec9a, 6ndy. Actor tags 1,2,3 are a distinct enum type from Pole. No fixed assignment, identity merge or numerical opposition inferred. WEST=4 is output ground, not an admissible actor pole. Existing ITEM08 valid permutations and ITEM09 prime regression retained. 6ndy numeric contract remains undefined; opposition is not automatically negation, reciprocal, 180-degree rotation or an inverse function.

| Buf33 | Vec9a | 6ndy | Ground |
|---|---|---|---|
| N | S | E | W |
| N | E | S | W |
| S | N | E | W |
| S | E | N | W |
| E | N | S | W |
| E | S | N | W |

## WEST GROUND reference (plain text)

```text
   WEST
     |
  ---+---................................ horizontal crosshair
   GROUND
```

The inverted T base coincides with the horizontal crosshair, not an off-axis spike. SPIKE is separate; no physical grounding dimension, impedance, lightning arresting performance or hardware design inferred. Dots extend the crosshair; the solid base lies on the same axis. Native topology exposes only WEST and crosshair_aligned=true; it has no glyph renderer. The fixture checks these semantic fields, not visual rendering or physical protection. This drawing restates the frozen R02 reference, not a new topology.

## Exact geometry

x=24, y=32, h=40; x*x+y*y=576+1024=1600=h*h; area=x*y/2=384 reference square units. Angle theta from positive x leg toward y leg: sin=(32,40)=4/5; cos=(24,40)=3/5; tan=(32,24)=4/3. These are exact ratios, not degree-valued angles or measured physical lengths. Original raw fields must remain unreduced. Seven exact equations: Pythagorean, twice-area, three reduced-ratio equivalences, sin squared plus cos squared equals one, tan=sin/cos. Positive denominators and canonical values verified before cross products. No numerical 6ndy result follows from this geometry.

## Regression census

Literal six-row expected relation, independently enumerated over twelve representative U64 tokens: 0,1,2,3,4,5,0xffffffff,0x100000001,0x100000002,0x100000003,2^63,2^64-1. High-word aliases challenge accidental truncation. Per 1728 ordered triples: 6 valid, 21 repeated among in-range tags, 1701 with at least one out-of-range tag (disjoint categories). Source inspection establishes exact full-U64 predicate; finite matrix is not exhaustive over 2^192 triples. Eight seeds: six canonical prior permutations, empty, malformed including WEST duplicates, unnamed tag, contradictory geometry and false alignment. Every call independently reseeds; full represented fields compared, not padding. Rejected calls must preserve prior output, even malformed; successful calls replace it and assert WEST/alignment.

| Runtime topology calls | Expected success | Expected rejection |
|---|---:|---:|
| Eight seed matrices | 48 | 13776 |
| Total | 48 | 13776 |

13824 direct topology calls plus one direct original() geometry call = 13825 direct authored API calls; internal original() calls excluded. Rejections split 168 in-range repeats and 13608 out-of-range triples. Eight additional constexpr topology anchors (six success, two reject) and one constexpr original() geometry check are separate and overlap runtime inputs; not counted as extra runtime calls or unique input values. ITEM08 uses the same six admitted permutations through evaluate(), not additional unique topology triples; no repository-wide deduplication asserted. Independent author-side reference enumerated the matrix counts and basic Pythagorean/trig identity arithmetic, not C++ execution.

## WIDE64 / qualification

[Fixture](../../../tests/BIOFIZZ_QUASTAR_JIG_ITEM10_R01_test.cpp) validates raw values before arithmetic, largest fourth-power cross-product sum 2560000 (40^4); no signed arithmetic on malformed seeds, shift 63 on U64, nonzero modulo 8, first+i<=14, indices bounded. No rounding, narrowing, new standard headers, heap, external dependency, production registration or workflow edit. Native Windows MSVC C++20 Win32/AMD64 /Od and /O2 on approved offline host; exit 0 expected, 1 initial flags, 2 geometry, 3 matrix, 4 final flags. Native NOT_TESTED. Compiler/linker/source/binary hashes, actual CRE/STD/CRT/POSIX imports/defaultlibs/startup/ISA, aggregate 4 GiB/4096-byte-page admission, assistive verification and independent PENCE pending. Text labels, diagram and explicit exit meanings provided. Canonical root 0BSD PENNYWORTH and actual blob attribution appended.

Entry PR open/draft/unmerged; no reviews returned; two successful, two pending, one failed EXCITE workflow; no manual dispatch/rerun. Preserve 37-item inventory, 18 core lots /36 gates /57 edges, four math lots, 15 SDC lots, six BT02 supplemental lots and historical receipts. Recent OSI/TCP/IP/IPX-SPX, Lorenz/helium and items 38..51 remain exploratory outside this increment. Item11 BUTTERFLY-HOP-SCOTCH remains next. BR02-01/I and BR02-02/I remain HOLD. Chosen, never assumed. RELEASE HOLD.
