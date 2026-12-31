<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR YIN-YANG COREAO duplex / ITEM07 author challenge R01

Entry PR #703 HEAD a1907c655e515b1152bccf90c8373e67b2ac5adc; branch bleeding/universal-bleed-r01. User explicitly authorizes additive regression of Buf33 THROW, Vec9a CATCH, signed PRINE/PRIME, exact TX/RX and inverse witnesses, invalid magnitudes, attribution and frozen evidence. BT02-04 author LAB only. [Frozen inventory](QUASTAR-ADDITIVE-INVENTORY-R03.md) item 07; item 09 prime associates overlap only as a prerequisite, not independently completed. No change to source, gate or denominator.

## Source authority and role limits

PROMIBARB R02 header a8d34c4234be04263aaa2a5c8219dd4891ff8c03; fixture c86a8081382d994650eae892752fc7e82c83e1db; notes 235442f3abf0734c0c4da29cc8e61bc5f56cef31. Frozen duplex(p,out) requires integer prime p in 2..1000000, assigns all fields only on success. Existing Actor tags Buf33=1, Vec9a=2, 6ndy=3; caller-selected pole topology remains separate (Item10). Buf33 THROW labels the positive TX witness, Vec9a CATCH labels the negative RX witness in this author reference. Duplex has no actor/source/cycle fields; no claim that production binds identity, implements transport, or verifies actor provenance. This increment pins the distinct enum tags and preserves mathematical input magnitude and signed branch data, not new source IDs or physical direction. Butterfly hop and its provenance checks remain Item11. 6ndy numerical operation remains undefined.

| Witness | Canonical raw fields | Numerical value |
|---|---|---|
| Magnitude | p | p |
| PRINE | +p | +p |
| PRIME | -p | -p |
| Buf33 THROW / TX | (3p,1) | +3p |
| Vec9a CATCH / RX | (-p,3) | -p/3 |
| TX inverse return | (3p,3) | +p |
| RX inverse return | (-3p,3) | -p |

Inverse TX divides by three, inverse RX multiplies by three, yielding the original signed associates. The signed outputs are distinct, their inverse values sum to zero but neither witness is erased. The raw denominators remain unchanged, including (-3,3) for RX at p=3. Negative PRIME is a project-local signed associate, not a negative prime in the conventional positive-prime domain. 3p is composite for every admitted p; no primality claim on the scaled output. No physical negative frequency, amplification, full-duplex RF, transmission or faster propagation. Existing K/Ka, GLINT/JUMP and no-CAST semantics unchanged. New COREO/COREAO sigmoid amplitude/exponent PENTAGONAL-XOR, gain 3, ternary radio, KI/QK/HOMZ and KLAXON timing proposals remain separate exploratory items 38..51; no implicit adoption.

## Independent reference and regression census

Small-domain Eratosthenes oracle covers 0..4095 with 564 positive primes. The C++ fixture independently builds a 4096-bit sieve (512 bytes on asserted U64 layout) using multiplication and marking rather than the frozen trial division predicate. An author-side full 0..1000000 sieve yielded the small count and the eight high-edge primes 999907, 999917, 999931, 999953, 999959, 999961, 999979, 999983 within 999900..1000000. No repository-side non-C++ dependency introduced. All nine extra signed extreme/out-of-range values rejected by domain, including signed minimum/maximum and high-word aliases of 2 and 23. The negative inputs are never negated in the fixture, preventing signed-minimum overflow. Negative associate is output metadata, not valid magnitude input.

| Runtime family | Inputs per trace | Expected accept | Expected reject |
|---|---:|---:|---:|
| Signed sweep -4095..4095 | 8191 | 564 | 7627 |
| Upper edge 999900..1000000 | 101 | 8 | 93 |
| Additional out-of-range controls | 9 | 0 | 9 |
| One trace | 8301 | 572 | 7729 |
| Two traces | 16602 | 1144 | 15458 |

Two traces start with empty and malformed witnesses, respectively, and carry the same object across calls. Reject preserves every represented field, not padding; accepting replaces all fields with the canonical signed record. Six exact signed cross-product equations per expected successful runtime call (6864 authored comparisons); all raw values independently checked first. Eight constexpr anchor calls separately authored (2,3,23,999983 accepted; -1,9,1000000,signed minimum rejected); they overlap the runtime corpus and are not included in runtime call counts. Small sieve count is independently asserted. Counts are not execution receipts or unique repository-wide cases. No exhaustive primality qualification of the entire domain, no claim all mutations detectable. Native NOT_TESTED.

## WIDE64 and handoff

Check p range before signed arithmetic. p<=1000000, triple<=3000000, canonical denominator<=3; conservative cross product bound 3*3000000*3=27000000, far below signed 64-bit maximum. Sieve p<=64 at loop test, p*p<=4096, marking k+p<=4158; index <=63, shift remainder 0..63. Signed sweep and upper sweep increments bounded; no arithmetic on malformed prior output, no absolute value of signed minimum. No rounding/narrowing of result, no new standard headers, heap, external dependency, production registration or workflow edit. Fixture [ITEM07 R01](../../../tests/BIOFIZZ_QUASTAR_DUPLEX_ITEM07_R01_test.cpp) requires native Windows MSVC C++20 Win32/AMD64, /Od and /O2 on approved offline host; exit 0 expected, 1 flags, 2 trace. Compiler/linker/source/binary hashes, actual CRE/STD/CRT/POSIX imports/defaultlibs/startup/ISA, aggregate 4 GiB/4096-byte-page admission and independent PENCE pending. Text labels and explicit expected values provided; assistive verification NOT_TESTED. Canonical root 0BSD PENNYWORTH included, actual blob attribution appended.

Entry PR open/draft/unmerged, no reviews returned, two successful/two pending/one failed EXCITE existing workflows. Not native receipts for this fixture. No manual dispatch/rerun. Preserve 37-item inventory, 18 core lots /36 gates /57 edges, four math lots, 15 SDC lots, six BT02 supplemental lots; proposed 38..51 remain separate. Item08 nine-dimensional force numerical contract undefined, no invented components. BR02-01/I and BR02-02/I remain HOLD. Chosen, never assumed. RELEASE HOLD.
