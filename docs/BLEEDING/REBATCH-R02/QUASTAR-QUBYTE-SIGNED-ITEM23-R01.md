<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR Upper-Qubyte +Q / Lower-Qubyte -Q / ITEM23 author challenge R01

Entry PR #703 branch bleeding/universal-bleed-r01 HEAD fa850f1665ec5f4d61677852455fb949cb816dc9, tree 7f527c3f5ef2e621e5f0aa279659a3446818e5fa, parent a204b24396c95ad1493a94fca1354c18065ef743. Explicit user authorization: additive BT02-04 LAB ITEM23 only. Preserve ITEM01-22, frozen production, inventory and 63 inherited attribution discrepancies. No new acceptance or release.

## Authority, scope and counterpoint

[Inventory R03 ITEM23](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be specifies signed Upper-Qubyte +Q and Lower-Qubyte -Q witnesses with packing undefined. [ITEM21](QUASTAR-AIRGRAP-ROMBUS-ITEM21-R01.md) c7887b2cc637b953b3949815447bf74bc35c5b8c and [ITEM22](QUASTAR-ROMBUS-QUADRATIC-ITEM22-R01.md) afe62c59ed24b09d0391c46aa9477168b6d83f31 retain Cartesian vertices, center, area and restricted quadratic separately. [PROMIBARB R02](../../../shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp) a8d34c4234be04263aaa2a5c8219dd4891ff8c03 and [HEXIBITE R01](../../../shared/BIOFIZZ_QUASTAR_TONAR_HEXIBITE_R01.hpp) 1a11eb893267611e7f96d01c474be5b13adcd362 remain frozen; no Qubyte codec found in these inspected headers, not a repository-wide absence claim. AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11, STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a, LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No applicable nested AGENTS; no external code copied.

Author-selected scalar candidate only: q is an abstract signed WIDE64 integer witness, not an established Qubyte bit width, wire format, physical unit, coordinate, area, charge, phase, quaternion or quantum state. No inference of PiPi, X/Y encoding or reflection operator semantics beyond ordinary scalar negation in this test. No physical modulation, timing, throughput or payload admission. Upper/lower names do not identify ITEM21's areas or ITEM22's quadratic residual. AIRGRAP and AIRGAP remain distinct; UZUMAKI, PEACH, 901, Z-PLANE 12:8:4 and Pentagonal-NORP 3Pi remain exploratory and independent. ITEM19 20/40/80 MHz labels and ITEM20 complement candidate unchanged. Bipolar torsion reserved for ITEM24.

## Signed witness contract (test-local, not production)

| Kind | Raw q | Numeric available | Reflection |
|---|---|---|---|
| Upper-Qubyte | q>0 | true | lower, -q |
| Lower-Qubyte | q<0 | true | upper, -q if representable |
| CENTRIX | q=0 | true | centrix, 0 |
| NORP NULL | 0 placeholder | false | unavailable |
| Missing/unknown/mismatched | any | structural false | previous witness retained |

NORP NULL is a separately tagged prospective non-observation; its zero placeholder is not a measured zero, arithmetic operand or fresh payload. A successful tagged record is structural bookkeeping only, not a numerical observation or implemented NORP return-to-GROUND route. Missing/invalid differs from tagged NULL. CENTRIX fixes scalar reflection at zero only in this model; no geometric or payload policy adopted. Upper/lower strict sign tags and the two zero cases are explicit author choices, not assertions of a source-defined codec.

Magnitude is exact unsigned WIDE64 derived without losing the signed original. For q<0 compute U(-(q+1))+1; q+1 lies in [LO+1,0], its negation in [0,HI], then the nonnegative conversion and final unsigned addition are representable. For q>=0 convert directly. No implicit negative-to-unsigned reinterpretation. HI=9223372036854775807, LO=-9223372036854775808; magnitude(LO)=9223372036854775808, one larger than signed HI. Reflection of LO would require +9223372036854775808, so retain LO and its exact magnitude but set reflection unavailable, kind missing and value zero placeholder. Never evaluate -LO, wrap, saturate, substitute zero or silently narrow. Reflection twice on all other numeric q is the original signed value and kind, magnitude invariant. No signed reflection of NORP NULL. Unsigned magnitude is an explicit author modeling choice, not approval of wider signed packing. Independent oracle special-cases LO with a literal magnitude and otherwise uses direct safe negation; no rounding or floating point.

## Fixture and finite corpus

[ITEM23 fixture](../../../tests/BIOFIZZ_QUASTAR_QUBYTE_SIGNED_ITEM23_R01_test.cpp) blob 7adeff5abd5e13137b1dadb186d132147708ba50. Anonymous namespace project23() requires nonzero cycle/protocol and distinct nonzero reference/observation IDs. Context aliases allowed; IDs do not prove independent measurements, authentication, global identity, authorization or replay protection. Success retains all original fields and separately records magnitude, numeric availability and reflection availability/kind/value; structural false preserves all represented prior fields even stale contradictory flags. Caller must check status. Derived reflections keep provenance without creating new observations. No padding comparison.

Matrix: eight kind tags (0,1,2,3,4,5,4294967297,U64MAX); sixteen signed values (LO, LO+1, LO+2, -4294967296, -2147483649, -2147483648, -32, -1, 0, 1, 32, 2147483647, 2147483648, 4294967296, HI-1, HI); eight provenance patterns (baseline, upper-bound distinct, context aliases, missing cycle, missing protocol, missing reference ID, missing observation ID, duplicate source IDs); three output seeds (empty, prior valid, stale malformed). 8*16*8*3=3072 calls; 153 true, 2919 false. Among true: 144 numeric, 135 reflectable (including 9 CENTRIX), 9 signed minima with unavailable reflection, 9 tagged NORP NULL. High-word alias tag and signed 32-bit transitions challenge accidental narrowing. Finite coverage, not exhaustive of all signed integers or all simultaneous corruptions.

Roundtrip: 16 numeric values x3 provenance patterns =48 initial calls, 45 reflected-input calls for representable opposites, 3 LO controls without a second call. All 93 true; 45 exact double-reflection identities and 3 unavailable-reflection controls. Nine seed/provenance sequences: valid zero, reject nonzero tagged NULL (retain zero), valid tagged NULL (replace numeric availability), valid LO, valid HI. 45 calls:36 true,9 false. Author-side exact BigInt magnitude check agrees for all sixteen selected signed values; cardinalities independently enumerated. Compile-time anchors are authored, not compiled receipts.

| Test-local project23() | Calls | Expected true | Expected false |
|---|---:|---:|---:|
| Kind/value/provenance matrix |3072|153|2919|
| Reflection roundtrip |93|93|0|
| Availability transitions |45|36|9|
| Total |3210|282|2928|

Direct production API occurrences added 0; cumulative 2613948 unchanged. 23/37 inventory items authored; ITEM19-23 test-local occurrences 1035519+3210=1038729, separate from production denominator. Native execution count 0; no throughput or recovery probability inferred.

## Attribution and qualification

Entry registry 116e122ed06e081e944fadc9e2dd2187659ef616; 2365 latest-per-path entries checked, 47 ITEM01-22 rows match. Inherited 63 discrepancies (62 differing tracked blobs, one absent path) unchanged since ITEM21 tree, outside scoped source/policy/gates. Self-hash exclusion remains; sidecar matches root LICENSE. Preserve historical prefix, append actual new identities only. Full canonical notice on both new files; independent PENCE HOLD.

Native Windows MSVC Win32/AMD64 C++20 /Od and /O2 intended. No new std headers, heap, CRT math, POSIX, runtime network, build registration or manual dispatch. Exit 0 expected; 1 entry flags; 2 matrix; 3 roundtrip; 4 transitions; 5 final flags. Text names, values and exit meanings independent of color; native accessibility pending. Native NOT_TESTED; CRE/STD/CRT/POSIX closure, PE/COFF/defaultlib/imports/startup/ISA and aggregate 4GiB/4096-page admission unproven. Entry QUADDI NI and DIAERY success, EXCITE failure, Checks and PR-PARITY pending; no reviews and combined status empty. Core 18 lots/36 gates HOLD NOT_TESTED/57 edges; independent BR02-01/I and BR02-02/I HOLD; four math, 15 SDC and six supplements unchanged. No production edits, force push, merge or release. Next ITEM24 bipolar torsion, orientation candidate only, no physical mechanism. Failure never becomes policy. RELEASE HOLD.
