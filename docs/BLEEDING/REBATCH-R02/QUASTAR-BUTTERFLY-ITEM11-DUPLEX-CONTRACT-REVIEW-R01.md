<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# ITEM11 BUTTERFLY-HOP-SCOTCH / Duplex contract review R01

Status: EXPLORATORY author review; decision pending; RELEASE HOLD. Entry PR #703 HEAD 43a38431a3b77d6de5fe820bc3d359f1eddb77ab, branch bleeding/universal-bleed-r01. User explicitly authorized comparison, compatibility assessment and proposed negative regression controls only. BT02-04 LAB review supplement, not another inventory item or acceptance gate. No production or executable test changes authorized.

## 1. Frozen authority and finding

[Production PROMIBARB R02](../../../shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp) blob a8d34c4234be04263aaa2a5c8219dd4891ff8c03; [ITEM11 historical R01 fixture](../../../tests/BIOFIZZ_QUASTAR_BUTTERFLY_ITEM11_R01_test.cpp) blob 81f71b13e172ec5c5f04a0e393a40caceb03b1d7; [ITEM11 R01 findings](QUASTAR-BUTTERFLY-ITEM11-R01.md) blob ec9e81b40b069674b3977c0abbef48aa9d534d64. Original characterization commit b8511d1e44cd4273631ade25942675868b477d73. [ITEM09](QUASTAR-PRINE-PRIME-ITEM09-R01.md) full-domain fixture aed9fe38e22b558e17d375e04475696bc1265fc6 remains independent reference coverage, not native qualification.

The direct signature is butterfly(const Hop&, const Duplex&, Aperture&). After validating hop metadata, it reads only d.magnitude, reconstructs a fresh Duplex with duplex(), and compares the two pulse tags and signed values against reconstructed associates. A successful result is the original Hop, one logical AIRGRAP and physical_timing_known=false. The other ten scalar fields of d do not participate. Thus the current predicate is equivalent at the source level to a magnitude-only predicate over initialized, valid-lifetime objects; success does not certify the complete supplied Duplex. The defect classification depends on the intended contract, which remains undecided. No claim of native reproduction or uninitialized-object safety.

The integrated evaluate() constructs w.duplex locally from in.prime_magnitude before calling butterfly(); bind() calls evaluate(). Those reviewed paths do not pass a caller-supplied malformed Duplex directly. No integrated bypass established. Default-branch code search for butterfly Duplex returned no matches, but this cannot enumerate PR-branch callers or external clients. Known direct call sites and test witnesses are not an exhaustive usage audit.

## 2. Competing prospective contracts

| Concern | A: explicit magnitude-only input | B: complete canonical Duplex validation |
|---|---|---|
| Conceptual signature (not implementation) | butterfly_from_magnitude(Hop, W, Aperture&) | butterfly_checked(Hop, Duplex, Aperture&) |
| Authority | p and valid Hop | p, all ten remaining scalar fields, valid Hop |
| Construction | reconstruct expected associates from p | reconstruct canonical record from p, compare every represented field |
| Noncanonical but equal rational values | irrelevant to magnitude-only decision; must not claim validated | reject under raw canonical contract |
| Contradictory supplied aggregate | legacy wrapper may accept; new narrow interface cannot carry those fields | reject without mutation |
| Existing canonical callers | same logical outcomes if metadata checks preserved | same logical outcomes if raw representation matches |
| Source compatibility | replacing signature breaks direct callers/function pointers; additive distinct name preserves old entry point | existing signature could remain, but tightening it changes behavioral compatibility |
| ABI compatibility | new symbol/type signature or overload may change linkage/use; review actual Win32/AMD64 binary | same signature alone does not prove ABI or behavior compatibility |
| Evidence custody | caller must retain original aggregate separately when it exists; narrowing cannot erase evidence | retain rejected input and old output; successful equality is not authentication |
| Scope | local magnitude-derived pulse admission | local canonical-record and pulse admission |

A is defensible if butterfly is only a magnitude consumer. B is preferable for a future API expressly promising to validate a complete Duplex witness, because a typed record should not be certified using one field alone. This is an author recommendation, not an approved policy or a claim that every caller requires B. A separately named strict entry point would permit explicit migration and preserve the legacy characterization, subject to review. Do not add either API in this increment. Do not silently change the old function, route legacy calls to a strict implementation, or pretend a wrapper authenticates discarded fields.

No rational normalization by equivalence is authorized: ITEM07/09 preserve raw pairs. For canonical positive prime p, the eleven scalar fields are magnitude p; PRINE p; PRIME -p; TX (3p,1); RX (-p,3); TX return (3p,3); RX return (-3p,3). B should first validate magnitude through the bounded prime constructor, compare raw fields against the reconstructed record, and apply unchanged Hop predicates. No cross multiplication, division, absolute value, sign flip or normalization of attacker-controlled malformed ratio fields is needed. Range-check before scaling p; |3p| <= 3000000. Signed extrema remain comparable without negation. Field equality, not padding equality. No claimed performance gain.

## 3. Compatibility delta against frozen ITEM11 R01

| R01 runtime family | Calls | A expected true / false | B expected true / false |
|---|---:|---:|---:|
| Pulse/sign matrix, canonical Duplex | 21168 | 24 / 21144 | 24 / 21144 |
| Metadata matrix, canonical Duplex | 27000 | 288 / 26712 | 288 / 26712 |
| Canonical characterization | 6 | 6 / 0 | 6 / 0 |
| Malformed non-magnitude characterization | 66 | 66 / 0 | 0 / 66 |
| Invalid/mismatched magnitude | 54 | 0 / 54 | 0 / 54 |
| Total | 48294 | 384 / 47910 | 318 / 47976 |

A column describes frozen behavior projected onto the magnitude-only contract; if narrow API chosen, historical aggregate mutations are evidence of the discarded fields, not distinguishable arguments to the new API. B column is a prospective expectation only, not a native execution result. The 66 flipped outcomes are historical calls (11 corrupt records x two orders x three seeds), not 66 distinct corrupt records or independent failures. R01 remains unchanged, with its existing expected-true malformed cases and four static anchors. If a future strict function is authorized, create a separate revision-bound fixture and retain the old fixture/source pairing. Do not count the 66 historical acceptances as full validation passes.

## 4. Proposed differential negative corpus (not implemented)

Use p in {2,3,23,999983}; two valid signed pulse orders; three R01-style prior Aperture seeds (empty, canonical previous, malformed previous). Keep metadata valid and record complete original Hop and Duplex. For each p, construct sixteen records:
- One canonical record.
- Ten isolated single-field mutations: PRINE=MINW; PRIME=MAXW; TX numerator=MINW; TX denominator=0; RX numerator=MAXW; RX denominator=-3; TX return numerator=MINW; TX return denominator=0; RX return numerator=MAXW; RX return denominator=-3.
- One combined corruption containing all ten preceding changes.
- Four independently applied value-equivalent but noncanonical representations: TX (6p,2); RX (-2p,6); TX return (p,1); RX return (-p,1). These are not numeric contradictions. Raw-representation B nevertheless rejects them. Each replaces only the named pair.

| Family | Cases per magnitude/order/seed | Planned calls per candidate | A true / false | B true / false |
|---|---:|---:|---:|---:|
| Canonical | 1 | 24 | 24 / 0 | 24 / 0 |
| Single-field corruption | 10 | 240 | 240 / 0 | 0 / 240 |
| Combined corruption | 1 | 24 | 24 / 0 | 0 / 24 |
| Equivalent noncanonical ratios | 4 | 96 | 96 / 0 | 0 / 96 |
| Total | 16 | 384 | 384 / 0 | 24 / 360 |

384 proposed case occurrences per candidate, 360 divergent expectations; 264 contradictory and 96 equivalent noncanonical occurrences. At p=23 the first twelve records intentionally overlap the 72 historical characterization calls. No new executed calls, no new unique repository-input count, no change to historical accounting. For A, call with only p after retaining original aggregate as evidence; do not assert that A inspected it. For B, submit the full record. For rejection compare every represented output field to seed; do not reset old AIRGRAP to zero or claim a new result. For success compare full original Hop, AIRGRAP=1, timing=false; input fields unchanged. Validate canonical values before all arithmetic; proposed fixture products at most 6*999983=5999898. No arithmetic on malformed extremes.

Additional planned controls, outside the 384 census: reuse all R01 invalid/mismatched magnitude cases and metadata/pulse matrices with canonical records; test valid magnitude with invalid pulses, including swapped signs, repeated tags, unknown tags, signed extrema; zero and colliding source IDs; sequence zero, gap, repeat, reversal, MAX-1 to MAX and wrap rejection. Include canonical boundary primes and equivalent-ratio controls for both orders, full output retention from each seed, successful replacement after a rejection, and integrated evaluate()/bind() compatibility on clean and blocked frames. No replay/authentication promise from local checks. Verify unchanged passive no-CAST, unknown physical timing, 6ndy numeric undefined and other frozen qualification flags. Do not use an orientation transform as a substitute for record validation: the recent 1:1 BUTTERFLY orientation clarification and approximate bearing are separate exploratory geometry; current Hop and Duplex have no orientation field.

## 5. Decision and qualification gate

Before selecting either contract: explicitly approve intended authority and scope; inspect all actual branch/external callers and function-pointer/overload compatibility; retain R01 source/receipt linkage; approve candidate interface and new fixture ID; run offline native MSVC C++20 Win32 and AMD64 /Od and /O2 against exact revisions; audit actual imports, defaultlibs, startup, emitted ISA, CRE/STD/CRT/POSIX and 4 GiB aggregate /4096-byte-page admission; obtain independent PENCE and review decisions. Test results must have source/binary/compiler/linker hashes, expected/observed outcomes and preserved rejected evidence. No compiler run or new executable fixture in this review. Native NOT_TESTED; assistive verification NOT_TESTED; no new gate accepted. Text-only tables provide explicit labels.

Entry PR open/draft/unmerged; no submitted reviews returned; two successful, two pending and one failed EXCITE workflow on entry HEAD. These are not receipts for a candidate implementation. No manual workflow dispatch/rerun. Preserve 37-item inventory and all frozen qualification denominators; ITEM12 evidence unchanged. Canonical 0BSD PENNYWORTH attribution reconciled separately from independent PENCE. A/B selection and migration are unapproved; status quo and RELEASE HOLD remain. Chosen, never assumed.
