<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR exact linear PROMIBARB ratio / ITEM18 author challenge R01

Entry PR #703 branch bleeding/universal-bleed-r01 HEAD e8d91de2e723186dde7716eb4b6748a7a091f49f, tree a53a714ee077d95326fe52a98f5e654678619c16, parent 5ff44e912306d477a4b90e41febafa907c44d4c0. User authorization: additive BT02-04 LAB ITEM18 only; preserve ITEM01-17, all frozen production, 37-item inventory and 63 inherited attribution discrepancies. No new acceptance, implementation, calibration or release.

## Authority and invariants

Frozen [PROMIBARB R02 header](../../../shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp) a8d34c4234be04263aaa2a5c8219dd4891ff8c03; [R02 record](QUASTAR-TONAR-PROMIBARB-R02.md) 235442f3abf0734c0c4da29cc8e61bc5f56cef31; [inventory R03](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be; [ITEM15](QUASTAR-STUMPING-JAMMING-ITEM15-R01.md) 86e98b7c44125158b470ad592563a10d354e4066; [ITEM16](QUASTAR-PROMIBARB-ITEM16-R01.md) 33df3548eb72edd5f654f09fff4b7ac7b7e73fc4; [ITEM17](QUASTAR-RAW-DBI-ITEM17-R01.md) ac71548842ae7c4daf840e7c5670f53302d811ea. Root AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11, STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a, LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No applicable nested AGENTS in full tree. No external code copied; field comparison pattern adapted from ITEM16.

Local dimensionless ratio n/d=(S+C)/(N+I), synthetic linear pW, threshold a/b. Each power 0..P inclusive, P=10^12; each threshold field 1..T inclusive, T=10^6. Four context IDs nonzero; four power IDs nonzero and pairwise distinct. Context aliasing allowed by frozen local API, not global authority. If structurally valid and declared disjoint S,C and d>0, retain raw n,d and test n*b>d*a, strictly. Equality excluded. No reduction, floating arithmetic, dB conversion, new threshold, physical recovery claim or operational tuning. Valid unavailable witness uses raw sentinel (0,0) with both flags false; available exact zero has n=0,d>0. Neither represents prospective tagged NORP NULL (no fresh observation/payload); no NORP API exists in this metric. Structural false preserves prior represented output including stale flags, not fresh admission. All original fields retained; input unchanged. No test of padding.

WIDE64 proof: 0<=n,d<=2P=2,000,000,000,000; 0<=n*b,d*a<=2PT=2,000,000,000,000,000,000; difference in [-2PT,+2PT], within signed 64-bit [-9223372036854775808,9223372036854775807]. No multiplication of invalid values. Compile-time bound assertions authored, not compiled. Independent test comparator uses quotient/remainder Euclidean ordering, not production cross-products: if integer quotients differ, decide; if equal and one remainder zero, decide; otherwise reciprocate positive fractional remainders and reverse order. Strictly decreasing positive denominators ensure termination. No rounding, division by zero, negative dividend, negation of MIN or narrow arithmetic. Test-only signed division/remainder may emit compiler helpers on Win32; CRT-free binary closure not inferred. Arithmetic oracle is not a production replacement or optimization.

## Frozen boundary lattice R01

Power axis values 0,1,2,500000000000,999999999999,1000000000000 on each of four fields. Threshold axis 1,2,3,999999,1000000 on each of two fields. Both disjoint flags and two output seeds (empty and deliberately malformed stale above=true with signed extrema). 6^4*5^2*2*2=129600 direct calls, all expected structural true. Available 63000, unavailable 66600; within available above 30052, equality 1146, below 31802 (including 1750 exact-zero numerators). Compare complete original and witness represented fields. This is exhaustive over the declared finite boundary lattice, not all integers in the physical-size domain. Existing small semantic matrix not repeated; boundary overlap intentional.

Seven additional exact sum witnesses, split each sum into capped first term and remainder in [0,P]. Literal signed determinant delta=n*b-d*a, tested against exact cross-product and independent Euclidean comparison:

| n | d | a | b | delta |
|---:|---:|---:|---:|---:|
|1999997000000|1999998999999|999999|1000000|-1|
|1999997000001|1999999000000|999999|1000000|0|
|1999997000002|1999999000001|999999|1000000|1|
|2000000000000|2000000000000|1000000|1000000|0|
|2000000000000|1|1|1000000|1999999999999999999|
|1|2000000000000|1000000|1|-1999999999999999999|
|0|2000000000000|1000000|1|-2000000000000000000|

Two seeds per edge: 14 calls all available; 4 above, 4 equal, 6 below including 2 exact zero. First three cases distinguish a one-integer difference near 2e18 products, not a tolerance or floating approximation.

## Malformed boundary and provenance corpus

26 numeric mutations: each of four power fields receives W64MIN,-1,P+1,W64MAX; each of two threshold fields receives W64MIN,-1,0,T+1,W64MAX. Four missing context IDs, four missing power IDs, all six unordered pair collisions = 14 provenance mutations. Apply each numeric alone, each provenance alone, and every numeric x provenance pair. Three base states: all-max power/threshold available; zero denominator; declared overlap. Two output seeds as above. 3*2*(26+14+26*14)=2424 expected structural false; numeric-only 156, provenance-only 84, combined 2184. No arithmetic with malformed input in oracle; all represented prior output and input checked for retention. Not exhaustive over all multi-field corruption or external caller state. Numeric boundary/provenance interaction is the new scope rather than repeating ITEM16's source-only matrix.

| Direct runtime prominence() | Authored | Expected true | Expected false |
|---|---:|---:|---:|
| Boundary lattice |129600|129600|0|
| Determinant edge cases |14|14|0|
| Invalid boundary/provenance |2424|0|2424|
| Total |132038|129614|2424|

All structural true: 63014 available (30056 above, 1150 equal, 31808 below including 1752 exact-zero), 66600 unavailable. Author-side BigInt exact cross-product counts independently enumerated; Euclidean comparator model agreed for all 31500 available lattice combinations before seed replication. Signed determinant literals checked analytically. This is author-side model verification, not native C++ execution. Cumulative 2481910+132038=2613948 authored direct production API occurrences, 18/37 inventory items; overlap intentional; not unique inputs, instructions, native receipts, observations or accepted gates. New fixture [ITEM18](../../../tests/BIOFIZZ_QUASTAR_EXACT_RATIO_ITEM18_R01_test.cpp) blob b0aa5e0043dd5acfe8d0fc6230d09890b5d716d7.

## Attribution, qualification and handoff

Entry registry be8582c0e5b40af7a2b3862185c7776862ab729f; 2355 latest-per-path entries checked, 37 ITEM01-17 rows match. Inherited 63 discrepancies (62 differing tracked blobs and one absent path) unchanged since ITEM16 tree and outside scoped source/policy/gates. Preserve registry prefix and self-hash exclusion; append two actual new identities only. No repository-wide rights conclusion; independent PENCE HOLD. Full root notice in new artifacts.

Native Windows MSVC C++20 Win32/AMD64 /Od and /O2 intended, no new std headers, CRT math, heap, POSIX, runtime network, build registration or manual workflow dispatch. Exit 0 expected; 1 flags; 2 lattice; 3 determinant edges; 4 malformed retention; 5 final flags. Text table and exit meanings for accessibility; native accessibility pending. Native NOT_TESTED, executed 0; CRE/STD/CRT/POSIX source closure and binary qualification, PE/COFF, defaultlib/imports/startup/ISA, 4GiB/4096-page admission not proven. Entry DIAERY and QUADDI NI success, EXCITE failure, Checks and PR-PARITY in progress; no reviews and combined status list empty. Independent BR02-01/I and BR02-02/I HOLD. Core 18 lots/36 gates HOLD NOT_TESTED/57 edges, four math, 15 SDC and six supplemental lots unchanged. No merge, force push, release or production edits. CLEAN_FOLD/NEAT_FOLD not optimization claim. Prospective UZUMAKI/PEACH/901/Z-PLANE 12:8:4/Pentagonal-NORP 3Pi remain separate exploratory proposals, not ratio thresholds or admission changes. Next ITEM19 20/40/80 MHz local MORSE/NATO/combined labels, not IEEE Wi-Fi mechanism. Failure never becomes policy. RELEASE HOLD.
