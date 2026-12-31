<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR PROMIBARB / ITEM16 author challenge R01

Entry PR #703 branch bleeding/universal-bleed-r01 HEAD 6514234165856cedebd97b6fc8c4f17809941048, tree c94209d7b93e3c0130d72148ddca38e9e8bc9089; parent 8f1c6ba205c1c35f1862cdaf302d0e8d545b6727. Explicit user authorization: ITEM16 additive BT02-04 LAB only, preserving ITEM01-15, production and 37-item inventory. No gate adoption, optimization or release.

## Authority and scope

Frozen [PROMIBARB R02 header](../../../shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp) a8d34c4234be04263aaa2a5c8219dd4891ff8c03, [R02 test](../../../tests/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02_test.cpp) c86a8081382d994650eae892752fc7e82c83e1db, [R02 record](QUASTAR-TONAR-PROMIBARB-R02.md) 235442f3abf0734c0c4da29cc8e61bc5f56cef31, HEXIBITE R01 1a11eb893267611e7f96d01c474be5b13adcd362, JIG_FREQUENCY_R01 ratio 874b7a18dcfbc82e169722c770557cd26a53381e, [inventory R03](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be, [ITEM15 fixture](../../../tests/BIOFIZZ_QUASTAR_STUMPING_JAMMING_ITEM15_R01_test.cpp) 1c0c2e950e066076aaf5e55243a0011d97682fef and [ITEM15 record](QUASTAR-STUMPING-JAMMING-ITEM15-R01.md) 86e98b7c44125158b470ad592563a10d354e4066. Root AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11, STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a, LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No applicable nested AGENTS in the full tree. Use existing R02 name PROMIBARB and function prominence(); no API rename. No external code copied.

PROMIBARB is a local dimensionless linear power ratio (S+C)/(N+I) for separately reported synthetic picowatts, not standard acoustic prominence (tone distinguishability against surrounding sound) or necessarily physical SINR (desired signal power over interference plus noise). If carrier is already included in desired signal power, addition double-counts it. Equal algebraic forms do not establish common physical measurement, reference plane, detection, calibration or units. No inference of suppression, jamming, signal strength, actual receiver behavior or hardware configuration. Distinct source IDs are declared lineage, not proof of disjoint physical observations. No logarithm, dBi/dBm conversion, acoustic loudness or external standard implementation. ITEM15 reference blockers and energy matrices stay frozen; ITEM17 markers and ITEM18 full exact ratio/boundary corpus remain separate.

## Semantic witness matrix

Structural validity, ratio availability and strict above-threshold are independent levels of the contract. A structural false preserves the previous output: never read retained above=true as a fresh result. A structurally true unavailable witness replaces the old output with its new original input, raw pair (0,0) and flags false,false. This pair is a sentinel, not mathematical zero, infinity, or NORP NULL. Available zero is (0,positive) and above=false. Equality is excluded. A valid metric is not independently sufficient for payload admission.

| Case | S,C,N,I (pW) | Threshold | Raw ratio | Available | Above |
|---|---|---|---|---|---|
| Above |7,5,3,1|5/2|12/4|yes|yes|
| Equal |7,5,3,1|6/2|12/4|yes|no|
| Below |7,5,3,1|7/2|12/4|yes|no|
| Available zero |0,0,3,1|5/2|0/4|yes|no|
| Declared overlap |7,5,3,1|5/2|0,0 sentinel|no|no|
| Zero denominator |7,5,0,0|5/2|0,0 sentinel|no|no|
| Both unavailable reasons |7,5,0,0|5/2|0,0 sentinel|no|no|

Case table multiplied by power scales 1,2,3 and independent threshold representation scales 1,2,3 (both numerator and denominator). Positive uniform power scale preserves classification but raw pair must scale, not reduce. Threshold representation scale preserves strict comparison while retaining raw threshold fields. Example 12/4 and 24/8 both equal 3; 6/2 and 18/6 represent the same threshold, still excluded. All represented fields compared, not padding. R02 bounds each pW <=10^12, threshold fields 1..10^6, sums <=2*10^12 and cross products <=2*10^18 signed WIDE64. Small fixture bounds: individual power <=21, raw sums <=36 and <=12; threshold numerator <=21, denominator <=6; cross products <=252. No division, normalization, rounding or arithmetic on malformed seeds. Fixed U64 indices and IDs; MAX minus 1..3 safe. No narrowing. Full numeric extremes and invalid numeric domain matrix reserved for ITEM18.

Four ID patterns: baseline distinct, MAX metadata and distinct power IDs MAX-3..MAX, metadata aliases corresponding power IDs, reverse power IDs with unchanged role values. The latter three deliberately characterize R02's actual local checks: nonzero cycle/protocol/plane/band, four pairwise-distinct nonzero power IDs; context metadata need not be mutually distinct or disjoint from power IDs. This is a finding, not authorization for cross-record aliasing or proof of physical independence. No global namespace or replay contract adopted. Three output seeds empty, prior above, and malformed stale above=true/available=false. Matrix 7*3*3*4*3=756 expected structurally true, 432 available, 324 unavailable, 108 above; 108 each semantic case.

Rejected provenance: four zero context IDs, four zero power IDs, all six unordered power-ID collision pairs. Seven cases x four ID patterns x fourteen invalidations x three seeds =1176 expected false with unchanged represented input and prior output. No numeric-invalid sweep here. Continuous witness sequence visits above, overlap, available zero, zero denominator, equality, both unavailable, below; after each accepted observation inject one power-ID collision and require retention. 7 true and 7 false, 4 available, 3 unavailable, 1 above. These are state transitions, not physical chronology. Label and qualification flags checked separately.

| Direct runtime prominence() | Authored | Expected true | Expected false |
|---|---:|---:|---:|
| Semantic matrix |756|756|0|
| Invalid provenance |1176|0|1176|
| Continuous witness sequence |14|7|7|
| Total |1946|763|1183|

Author-side integer cardinality enumeration only, no C++ execution. Across structural true: 436 available, 327 unavailable, 109 above. 2479964 + 1946 = 2481910 direct authored occurrences across 16/37 items; overlap intentional, not distinct inputs, instructions, measured statistics, native receipts or accepted gates. Only direct metric function counted; no repeated admit/evaluate matrices and no full exact arithmetic corpus. Static assertions and flag checks not execution evidence.

## Attribution and qualification

Entry registry 52487e06dd1a0c42444071bfc3831f2c9cbd4e10, prior c4a757dc5874d46dade4affd22941cdc2319ab5c; unchanged historical prefix. All 33 ITEM01-15 rows matched current recursive tree. Broader audit of 2351 latest-per-path registry entries found 64 mismatches, including the explicitly self-hash-excluded registry row (sidecar matches root LICENSE). Remaining 63 were inherited unchanged from ITEM14 tree; 62 existing paths with different blobs and one absent path. No matching historical registry row for those 63, none in QUASTAR/TONAR, core gates or root policy/notice scope. This is an unresolved repository-wide attribution custody gap, not a new change or evidence of rights loss. Scope reconciliation: preserve those rows; do not silently refresh unrelated rights or alter frozen evidence; no repository-wide attribution completion claimed. Separate review required, PENCE HOLD. New files carry full root notice, append actual blob IDs only. No self-hash row update.

[ITEM16 fixture](../../../tests/BIOFIZZ_QUASTAR_PROMIBARB_ITEM16_R01_test.cpp) blob 4231e0941ea0c13e51da4082d8a79d0b7f15f4d0. Native MSVC Windows x86/AMD64 C++20 /Od /O2 intended. No new std headers, allocation, CRT math, POSIX or networking; no build registration. Exit 0 expected; 1 initial flags/name; 2 semantic matrix; 3 invalid provenance; 4 transitions; 5 final flags/name. Text states/exit meanings for accessibility; native accessibility pending. Source closure, CRE/STD/CRT/POSIX, imports/defaultlib/startup, binary/ISA, aggregate 4 GiB and 4096-page admission NOT_TESTED. Native executed count 0. Independent PENCE and BR02-01/I, BR02-02/I HOLD. At entry QUADDI NI and DIAERY success, EXCITE failure, Checks and PR-PARITY in progress; combined status list empty, no reviews returned. No manual workflow dispatch/rerun. 18 core lots/36 gates HOLD NOT_TESTED/57 edges; four math, 15 SDC, six supplements unchanged. No production edits, merge, force push, or release. CLEAN_FOLD/NEAT_FOLD not an optimization claim. Next ITEM17 raw dBi markers; keep sign uncertainty and hypothetical dBm distinct. Chosen, never assumed. RELEASE HOLD.
