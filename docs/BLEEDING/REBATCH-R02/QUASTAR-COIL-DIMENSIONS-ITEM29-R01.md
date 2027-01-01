<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR COIL 16/32/64 / ITEM29 author challenge R01

Entry PR #703 branch bleeding/universal-bleed-r01 HEAD 9799e97384ff1daba3d6f5bd1bf02825a78ff5ba, tree 222bf071f620248017755525e83531af618b9ff6, parent 6fe592356869961e055a1845d7b31480ca1d1012. Explicit user authorization: additive BT02-04 LAB ITEM29 only. Preserve ITEM01-28, frozen production, inventory and all 63 inherited attribution discrepancies. No new acceptance or release.

## Authority and scope

[Inventory R03 ITEM29](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be specifies COIL 16/32/64, synthetic dimensions only, no anatomical calibration. [ITEM28](QUASTAR-UZUMAKI-SPRINGCOIL-ITEM28-R01.md) dce791061b4c332bee1dc87c73c5ea52010f4d40 preserves independent radius and signed pitch with a quarter-turn geometry witness; its source and bounds are unchanged. [ITEM27](QUASTAR-EXACT-QUARTER-ITEM27-R01.md) 477d0cd34d3225d4facd3ce4b36bef0aa25a595a and [ITEM24](QUASTAR-BIPOLAR-TORSION-ITEM24-R01.md) aa7e3de3fbd9d0b5647f2cd29e7a46753e2f6c9f remain independent. Frozen [PROMIBARB R02](../../../shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp) a8d34c4234be04263aaa2a5c8219dd4891ff8c03. AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11, STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a, LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No applicable nested AGENTS. No external code copied.

No source-defined mapping of 16/32/64 to radius, diameter, pitch, coil count, time, anatomical dimensions or physical units is inferred. The later selected synthetic COIL64 witness in inventory ITEM37 (force, stiffness and contact fields) is untouched; not input to ITEM29. Turned/curled W coefficient is reserved for ITEM30; COIL/FOIL sensitivity reserved for ITEM31. No material response, anatomy, measured performance, photon mechanism, gain or bandwidth claim. No new operator semantics, policy, codec or physical spring construction.

## Conditional scaling model and counterpoint

Exact label ratio 16:32:64 = 1:2:4. For a deliberately assigned synthetic experiment, define f(L)=L/16 for L in {16,32,64}. This is an author-selected dimensionless normalization, not a recovered source definition. Unassigned label 0 is explicit absence of scale assignment, not COIL0 and not a zero scaling factor for arithmetic. The test caller chooses separate radius and pitch labels independently. Retain separate base rational radius A>=0 and signed pitch P, in unspecified abstract units. Only when the corresponding selector is assigned, evaluate A'=f(L_A)*A and P'=f(L_P)*P. No implicit assignment from one coordinate to the other. No requirement to scale both, and no assumption of common base denominator.

For the same nonzero base quantity and representable scaled outputs, magnitudes are proportional 1:2:4, with sign preserved (f>0). For zero base, all assigned outputs are exactly zero; a ratio of those outputs is undefined, not 1:2:4. The factor ratio itself remains defined. If only radius is scaled and pitch selector stays 16, pitch is exactly unchanged; conversely for pitch-only scaling. If both are scaled by the same positive factor, all coordinates of the ITEM28 continuous reference at fixed parameter and winding would scale by that factor as a conditional similarity; if independently scaled, similarity is not guaranteed. No winding sign, phase, torsion, path or physical behavior is evaluated here. Inverse on each available scaled rational divides its numerator by the retained factor and retains denominator, restoring the exact raw representation. Reversibility is conditional on availability and applies to this derived witness, not arbitrary external records.

## Exact representation and WIDE64 bounds

[ITEM29 fixture](../../../tests/BIOFIZZ_QUASTAR_COIL_DIMENSIONS_ITEM29_R01_test.cpp) blob 7a2745eee391a1411ac6962e5c49c77509171f48. Test-local project29() accepts radius and pitch raw signed-WIDE64 rational pairs (n,d), d>0, radius n>=0, pitch n signed including LO. Separate label selectors accept 0,16,32,64. Unknown selector preserves the raw base and withholds the derived numeric pair; malformed rational/label/metadata returns false and retains all prior represented fields. Valid report always replaces complete witness, clearing physical_verified even if stale prior true. Each derived component separately tagged unassigned, available or range_hold. Failure of one component's representation does not invalidate the other. A range HOLD is not a claim of physical infeasibility or a mathematical failure. No missing base-value encoding; (0,0) is malformed, not NORP NULL. Exact known zero (0,d>0) remains numeric when assigned.

For positive f in {1,2,4}, require LO/f <= n <= HI/f before multiplying n*f, where signed division truncates toward zero; lower bound is the required ceiling for negative LO/f and upper bound the floor for positive HI/f. No negation of LO, overflow, narrowing, wrap, saturation or rounding. Preserve d unchanged. HI=9223372036854775807, LO=-9223372036854775808. Range HOLD refers to this raw numerator representation: HI/HI scaled by 2 could reduce to 2/1 mathematically but the raw doubled numerator cannot fit. No reduction/cancellation fallback selected here; ITEM27's reduction protocol is independent. At LO/4 with f=4 the scaled numerator is exactly LO, while LO/4-1 with f=4 is range-held. Inverse29() requires available state, positive denominator, factor 1/2/4 and exact numerator divisibility; division by positive factor is safe including LO. No inverse output mutation on false. Inverse fixture is derived-record verification, not a general external decoder or provenance authentication. Runtime signed division/remainder may introduce Win32 arithmetic helpers; native closure unverified.

Cycle, protocol, radius source and pitch source nonzero, radius and pitch sources distinct, context aliases allowed. These author-selected metadata rules do not establish physical independence or authentication. Preserve all source fields and compare represented fields rather than padding. Caller must respect structural status even when retained stale flags claim availability or physical verification.

## Frozen finite corpus

Radius numerators {0,1,3,HI/4,HI/4+1,HI/2,HI/2+1,HI-1,HI}; pitch numerators {LO,LO/2-1,LO/2,LO/4-1,LO/4,-3,-1,0,1,3,HI/4,HI/4+1,HI/2,HI/2+1,HI}. Four denominator pairs (1,1),(2,3),(HI,HI),(3,2). Four selectors per component 0,16,32,64. Three provenance patterns baseline, distinct upper IDs, context aliases; three seeds empty, prior valid, malformed stale. 9*15*4*4*4=8640 raw tuples; x3x3=77760 projection calls all structurally true. Independent arbitrary-precision oracle generated 96 literal scalar rows, 52 available. Source blob readback rechecked all literal rows and enumerated all 8640 raw tuples; 9312 available component inverses before provenance/seed replication, exact raw recovery mathematically checked. No native C++ execution.

| Radius state / Pitch state | Unassigned | Available | Range HOLD |
|---|---:|---:|---:|
| Unassigned |4860|10692|3888|
| Available |10260|22572|8208|
| Range HOLD |4320|9504|3456|

Numeric mutations four fields x five values LO,-1,0,1,HI; two selectors x seven tags 0,16,32,64,1,17,U64MAX; five provenance mutations (four missing IDs, duplicate sources); x3x3=351 calls,180 true,171 false. Independent scaling controls: four small radius values, four signed pitch values, four labels, three provenance patterns, two assignments (radius-only and pitch-only); 384 calls all true, unassigned and known zero distinguished. Nine six-call retention sequences: available -> malformed pitch denominator -> unassigned radius -> raw range HOLD radius -> exact zero radius -> restored record. 54 calls,45 true,9 false. Finite selected corpus, not exhaustive 64-bit or simultaneous corruptions. Compile-time assertions excluded.

| Test-local project29() | Calls | Expected true | Expected false |
|---|---:|---:|---:|
| Rational/selector matrix |77760|77760|0|
| Numeric/label/provenance mutations |351|180|171|
| Independent scaling controls |384|384|0|
| Retention transitions |54|45|9|
| Projection total |78549|78369|180|
| Separately counted derived inverse29() |156264|84438|71826|
| Total ITEM29 candidate occurrences |234813|162807|72006|

Inverse counts: matrix 155520 calls (83808 true,71712 false); valid mutation 360 calls (342 true,18 false); independent scaling 384 calls (288 true,96 false). No inverse calls in transition sequence. False derived inverse indicates unavailable output, not malformed projection. No nested arithmetic helper counts. Direct production API occurrences added 0; cumulative 2613948 unchanged. 29/37 inventory items authored. ITEM19-29 primary candidate occurrences 1637342+78549=1715891; ITEM27 separately counted inverse 5382 and ITEM29 inverse 156264 yield combined selected top-level count 1877537. Native execution 0. All expected counts are finite synthetic corpus accounting, not empirical probabilities or qualification receipts.

## Attribution and qualification

Entry registry 0bc7e651d1f379a9792583c3e688653c9a74677b; 2377 latest-per-path entries checked, 59 ITEM01-28 scoped rows match. Inherited 63 discrepancies (62 differing tracked blobs, one absent path) unchanged since ITEM27 tree, outside scoped source/policy/gates. Historical prefix verified; self-hash exclusion remains; sidecar matches root LICENSE. Append actual new identities only; full canonical notice on both files. Independent PENCE HOLD.

Native Windows MSVC Win32/AMD64 C++20 /Od and /O2 intended. No new std headers, heap, CRT math, POSIX, runtime network, build registration or manual dispatch. Exit 0 expected; 1 entry flags; 2 matrix; 3 malformed; 4 independence; 5 transitions; 6 final flags. Text labels/formulas independent of color; native accessibility pending. Native NOT_TESTED; CRE/STD/CRT/POSIX closure, PE/COFF/defaultlib/imports/startup/ISA and aggregate 4GiB/4096-page admission unproven. Entry QUADDI NI and DIAERY success, EXCITE failure, Checks and PR-PARITY in progress; no reviews and combined status empty. Core 18 lots/36 gates HOLD NOT_TESTED/57 edges; independent BR02-01/I and BR02-02/I HOLD; four math, 15 SDC and six supplemental lots unchanged. Preserve AIRGRAP/AIRGAP, UZUMAKI, PEACH, 901, Z-PLANE, Pentagonal-NORP, profile labels, X/Y and all prior models independently. No production edits, force push, merge or release. Next ITEM30 turned/curled W coefficient, symbol and semantics require confirmation; distinguish geometric variable from current. Failure never becomes policy. RELEASE HOLD.
