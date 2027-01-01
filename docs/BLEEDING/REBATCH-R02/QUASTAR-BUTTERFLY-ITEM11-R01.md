<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR BUTTERFLY-HOP-SCOTCH / ITEM11 author challenge R01

Entry PR #703 HEAD 421493bd9a395c474eea49e94abf7f99ad06619d; branch bleeding/universal-bleed-r01. Explicit user scope: ordered signed pulses, chronology, source distinctness, one AIRGRAP, unknown physical timing, malformed Duplex investigation, additive native regression and attribution. BT02-04 author LAB only. Frozen [inventory R03](QUASTAR-ADDITIVE-INVENTORY-R03.md) item11. No production mutation, new gate or denominator.

## Source authority and exact relation

PROMIBARB R02 header a8d34c4234be04263aaa2a5c8219dd4891ff8c03, fixture c86a8081382d994650eae892752fc7e82c83e1db and notes 235442f3abf0734c0c4da29cc8e61bc5f56cef31 inspected at entry. ITEM09 prime fixture aed9fe38e22b558e17d375e04475696bc1265fc6 and ITEM10 JIG fixture 93ff9789c13f4dbf158887c40e6f10ce73b02af6 preserved. M tag=1, N tag=2. For positive prime p in 2..1000000, only ordered signed pairs (M,+p),(N,-p) or (N,-p),(M,+p) admitted, with valid metadata. Hop cycle nonzero; hop and both event source IDs nonzero and pairwise distinct; first sequence nonzero; second strictly greater and difference exactly one. No wrap from U64MAX to zero. Cycle is not a source ID; numeric equality with a source ID is permitted by this local predicate. No global ID uniqueness, replay prevention, authentication, timestamp, physical time interval or width established. Success replaces entire Aperture with original Hop, airgraps=1, physical_timing_known=false. Rejection precedes assignment; previous AIRGRAP may remain and is not a new admission. Both orders are frozen abstract candidates, not a physical oscillation law. No signed frequency, force, amplitude, CAST, packet or radiation inferred.

## Authored regression corpus

Pulse matrix: four known prime magnitudes 2,3,23,999983, six tags (0,1,2,3,0x100000001,U64MAX) and seven values (-p-1,-p,0,p,p+1,signed minimum,signed maximum) for each event. Literal two-row sign/order oracle. 1764 ordered tag/value quadruples per magnitude; three seeds (empty, prior valid reverse order, malformed with stale timing=true and airgraps=U64MAX). Every direct call reseeds; compare all represented output fields and verify input Duplex fields unchanged. No raw padding comparison.

Metadata matrix: three cycle tokens (0,1,U64MAX), five source ID tokens (0,1,2,3,U64MAX) in three distinct positions, six sequence tokens (0,1,2,3,U64MAX-1,U64MAX) in two positions, both pulse orders at p=23; one malformed output seed. Reference expected relation uses source subset masks and three literal consecutive index pairs; 24 ordered valid source triples, three consecutive pairs, two nonzero cycles, two orders => 288 accepted. Includes repeated IDs, zero, reversal, gap, equality, maximum-bound consecutive pair and wrap rejection. No general sequence or source allocation API added.

| Runtime butterfly family | Calls | Expected true | Expected false |
|---|---:|---:|---:|
| Pulse/sign matrix | 21168 | 24 | 21144 |
| Metadata matrix | 27000 | 288 | 26712 |
| Canonical and malformed Duplex characterization | 72 | 72 | 0 |
| Invalid/mismatched magnitude characterization | 54 | 0 | 54 |
| Total | 48294 | 384 | 47910 |

Reference counts independently enumerated author-side using exact integer operations for pulse and metadata domains; characterization counts derived from source. Four constexpr anchors overlap the runtime corpus, not added to counts. Direct butterfly calls only; internal duplex()/prime() calls excluded. Matrix families intentionally overlap, not unique input union or exhaustive U64 domain. Expected results, not native passes.

## Finding: malformed Duplex fields not validated by direct butterfly()

Source reads only d.magnitude, reconstructs canonical check via duplex(), and compares pulse signed values with check.prine/check.prime_negative. It never compares the other ten scalar fields of d (two signed associates and eight ratio fields). Therefore direct calls with magnitude 23 and correct pulses are expected to admit even when a supplied Duplex contains inconsistent signs, zero or negative denominators, or signed extremes in ignored fields. No arithmetic is performed on those malformed fields by this function. Tests explicitly characterize this behavior, NOT endorse it as acceptable witness validation. For both pulse orders and all three seeds: one canonical record, ten single-field corruptions, one all-field corruption (other than magnitude) => 72 calls; 66 of these expected to admit malformed aggregates. Eight invalid magnitude values (0,1,-23,4,9,1000001,signed min,max) and valid-but-mismatched prime 29 with +/-23 pulses => 54 expected rejects. No native execution of these cases. Source-level gap is reproducible by inspection; whether intentional magnitude-only input contract or required full witness validation remains a review question. Integrated evaluate constructs a fresh local Duplex via duplex() before butterfly(); do not claim the direct-call gap bypasses that path. Cross-record source reuse also not adjudicated here.

Counterpoint: treating success as validation of the entire supplied Duplex would be incorrect; treating the current characterization as a new permanent acceptance policy would also be incorrect. Proposed future alternatives, requiring explicit scope and revision: narrow input to validated magnitude, or validate the complete canonical Duplex before admission, with independently reviewed compatibility and negative tests. Preserve this record and frozen behavior. A future authorized correction should use a new fixture/revision, not silently rewrite the historical characterization or count its expected-true malformed cases as qualification passes. RELEASE HOLD for unresolved contract. No production fix, no forced rejection of current accepted cases.

## WIDE64 / handoff

[Fixture](../../../tests/BIOFIZZ_QUASTAR_BUTTERFLY_ITEM11_R01_test.cpp) bounds arithmetic to four literal primes: abs(p)+1 <=999984, 3p <=2999949; no negation/absolute value of signed minimum, no ratio arithmetic on malformed records. Source masks use guarded indices 1..4, shifts 0..3, sequence oracle uses literal pairs without unsigned addition at MAX; loop bounds small; modulo 4 nonzero, first+i<=6. No rounding, narrowing, standard headers, heap, new dependency, production registration or workflow edit. Runtime corpus and four static anchors; optimizer may fold calls. Native Windows MSVC C++20 Win32/AMD64 /Od and /O2 on approved offline host; exit 0 expected for historical characterization only, 1 initial flags, 2 pulse matrix, 3 metadata, 4 characterization mismatch, 5 final flags. Native NOT_TESTED. Compiler/linker/source/binary hashes, actual CRE/STD/CRT/POSIX imports/defaultlibs/startup/ISA, aggregate 4 GiB/4096-byte-page admission, independent PENCE and assistive checks pending. Text records and exit meanings provided. Canonical root 0BSD PENNYWORTH and actual blob attribution appended.

Entry PR open/draft/unmerged; no reviews returned; two successful, two pending, one failed EXCITE workflow. No manual dispatch/rerun; not native receipts. Preserve 37-item inventory, 18 core lots /36 gates /57 edges, four math lots, 15 SDC lots and six BT02 supplemental lots. New amplitude/ternary/KLAXON, OSI/Lorenz/helium proposals separate. Item12 HEXIBITE/MORSE remains next author item. BR02-01/I and BR02-02/I HOLD. Chosen, never assumed. RELEASE HOLD.
