<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR PRINE / PRIME signed associates / ITEM09 full-domain author challenge R01

Entry PR #703 HEAD c2565ed392f45823b2b8ec56547d07aeaacdb339; branch bleeding/universal-bleed-r01. User authorizes full positive magnitude domain, independent exact primality oracle, signed associate preservation, composite rejection, overlap reconciliation, additive native MSVC C++20 regression and attribution. BT02-04 author LAB only. Frozen inventory R03 5a5833fedc15ee160ac01b381c5e913505b9b4be item09. No new production implementation, acceptance gate or denominator.

## Authority and invariant

PROMIBARB R02 header a8d34c4234be04263aaa2a5c8219dd4891ff8c03 and historical fixture c86a8081382d994650eae892752fc7e82c83e1db inspected at entry. [ITEM07](QUASTAR-DUPLEX-ITEM07-R01.md) notes 107b58cc6c19942e2ff821c58a8296c6af64af2e and fixture 3a78598f5a9d279770cf9a136353e91a60d9efbd preserved. Production prime() accepts positive primes in inclusive 2..1000000 by bounded trial division. duplex() rejects before assignment if prime() rejects; success retains p, +p, -p and exact raw TX (3p,1), RX (-p,3), returns (3p,3), (-3p,3). Negative PRIME is a local signed associate of positive prime p, not an admitted negative magnitude. 3p is composite; no physical negative frequency or physical gain. Sum of signed associates is zero without deleting either record.

## Independent oracle

Construct a full-domain Eratosthenes composite bitset at runtime, independent of production trial division. Initialize static 15626 U64 words to zero (125008 bytes, including unused final bits); mark 0 and 1, then for each unmarked p with p*p<=1000000 mark multiples starting at p*p. Every composite has a prime factor <= its square root, and every marked number >=2 has a proper factor, giving exact classification over the declared domain. No production call is used to construct the oracle. Separately executed author-side byte sieve yielded 78498 primes and 921501 composites in 2..1000000. This is reference evidence, not an execution of the C++ bitset or source. No probabilistic primality method, floating point, external dependency or cryptographic strength claim.

## Authored runtime traversal

For every positive magnitude, call prime() and duplex() directly; compare both results against the independent oracle, and compare every represented output field (not padding). Every admitted p also challenges -p through both APIs, requiring rejection and retention of its just-produced signed witness. Composites must preserve prior output. Initial output is deliberately malformed; first positive p replaces it. The signed-minimum, zero, one and other out-of-domain controls remain in ITEM07; no full negative signed-domain sweep claimed.

| Input group | Distinct signed inputs | Direct calls to prime | Direct calls to duplex |
|---|---:|---:|---:|
| Admitted positive primes | 78498 | 78498 | 78498 |
| Positive composites | 921501 | 921501 | 921501 |
| Negative associates of admitted primes | 78498 | 78498 | 78498 |
| Total | 1078497 | 1078497 | 1078497 |

Direct runtime calls total 2156994: 156996 expected true, 1999998 expected false. Internal prime() calls made by duplex() are not additional direct challenges. Seven signed equivalence checks per accepted duplex record (549486 authored comparisons), after full raw field comparison. Three constexpr oracle-check anchors (one canonical positive, one sign mutation, one representational reduction mutation) do not call production; no runtime count or unique input increment. Counts describe the complete expected-successful traversal, not actual native passes, machine-level call counts or architecture/optimization multipliers. Fixture fails early on any discrepancy.

## Overlap accounting (ITEM07 and ITEM09 explicit runtime corpora)

| Set | Count |
|---|---:|
| ITEM07 distinct signed input values (two traces share same domain) | 8301 |
| ITEM09 distinct signed input values | 1078497 |
| Positive intersection (2..4095 and 999900..1000000) | 4195 |
| Negative intersection (564 small prime associates plus -999983) | 565 |
| Total intersection | 4760 |
| ITEM09 incremental distinct signed inputs relative to ITEM07 | 1073737 |
| Union of these two explicit corpora | 1082038 |

Within the positive domain alone, 999999 distinct values are covered, of which 995804 are incremental relative to ITEM07. Historical PROMIBARB small sweep (-1000..1000), ITEM07 constexpr anchors and ITEM08 p=23 overlap this union, not extra unique values. These are scoped input-value counts, not distinct API/input pairs across the entire repository or an exhaustive historical corpus audit. Prior ITEM07 16602 direct duplex calls remain historical; ITEM09 adds 1078497 direct duplex calls plus 1078497 direct prime calls. No change to historical counts or denominator. No nine-dimensional force definition implied; recent OSI/TCP/IP/IPX-SPX and Lorenz/helium proposals remain separate.

## WIDE64 and native handoff

[Fixture](../../../tests/BIOFIZZ_QUASTAR_PRINE_PRIME_ITEM09_R01_test.cpp) uses U64 indices and shifts by x%64 in 0..63; all oracle accesses bounded 0..1000000, index <=15625. Sieve test p<=1001, p*p<=1002001; marking increment <=1001000. Signed cast only from bounded 2..1000000, negation safe, scaled numerator <=3000000. Validate raw fields before products; conservative cross-product bound 27000000. No arithmetic on malformed prior values, no reduction or rounding. Static bitset storage is not a 4 GiB aggregate admission receipt. No new standard headers, heap, production registration or workflow edits. Offline native MSVC C++20 Win32/AMD64 /Od and /O2; exit codes: 1 flags, 2 oracle census, 3 direct primality mismatch, 4 duplex decision, 5 canonical signed witness, 6 negative rejection/retention, 7 composite retention, 8 final census/flags; 0 expected. Native NOT_TESTED, no runtime estimate asserted; compiler/linker/source/binary hashes, actual CRE/STD/CRT/POSIX imports/defaultlibs/startup/ISA, aggregate memory and 4096-byte-page admission, assistive checks and independent PENCE pending. Text records supplied; canonical root 0BSD PENNYWORTH and actual Git blob attribution appended.

Entry PR open/draft/unmerged; no reviews returned; two successful, one pending, one in progress, one failed EXCITE workflow. No dispatch/rerun. No native receipts for this increment. Preserve 37-item inventory, 18 core lots /36 gates /57 edges, four math lots, 15 SDC lots, six BT02 supplemental lots. Proposed items 38..51 separate. Item10 topology remains next, 6ndy numeric contract undefined. BR02-01/I and BR02-02/I remain HOLD. Chosen, never assumed. RELEASE HOLD.
