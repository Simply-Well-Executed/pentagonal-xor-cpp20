<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR COIL/FOIL sensitivity / ITEM31 author challenge R01

Entry PR #703 branch bleeding/universal-bleed-r01 HEAD b1d931c8c12826cf82e0625d9c682574b030e3aa, tree 3f3323875e67b7b6177dfa908dadfbe7b9dd2bbe, parent d9ad77f30cd9b2351e9e2b309ffa74a6db325da8. Explicit user authorization: additive BT02-04 LAB ITEM31 only. Preserve ITEM01-30, frozen production, inventory and all 63 inherited attribution discrepancies. No new acceptance or release.

## Authority and scope

[Inventory R03 ITEM31](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be specifies circle area pi*c^2 and separates geometric, elastic and sensory response. [ITEM27](QUASTAR-EXACT-QUARTER-ITEM27-R01.md) 477d0cd34d3225d4facd3ce4b36bef0aa25a595a retains its independent c=H/4 relation; no substitution or shared dimension is assumed. [ITEM29](QUASTAR-COIL-DIMENSIONS-ITEM29-R01.md) d63c9a4a3b4885a9f015ee7e270b984953b41a40 retains independent synthetic scale selectors; no assignment of COIL16/32/64 to physical radius. [ITEM30](QUASTAR-TURNED-CURLED-W-ITEM30-R01.md) 489a25f87cd51abeae5fe14675dd53dd6ec1af22 retains unresolved W notation and semantics; no coefficient introduced. [ITEM28](QUASTAR-UZUMAKI-SPRINGCOIL-ITEM28-R01.md) dce791061b4c332bee1dc87c73c5ea52010f4d40 and frozen [PROMIBARB R02](../../../shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp) a8d34c4234be04263aaa2a5c8219dd4891ff8c03 unchanged. AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11, STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a, LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No applicable nested AGENTS; no external code copied.

## Mathematical candidate and counterpoint

For a separately declared nonnegative radius c in an abstract length unit, circle area A(c)=pi*c^2, geometric derivative S(c)=dA/dc=2*pi*c (right derivative at boundary c=0). For finite increment delta with c+delta>=0, A(c+delta)-A(c)=pi*(2*c*delta+delta^2); the derivative alone is not the exact finite difference. For positive dimensionless scale f, A(f*c)=f^2*A(c), S(f*c)=f*S(c). If c>0, relative area sensitivity c*S/A=2; undefined at c=0, not zero. At c=0, A and right derivative are exactly zero. The selected candidate records area and derivative only, not finite-difference or relative-sensitivity calculations. Illustrative c=16,32,64 gives area coefficients 256,1024,4096 and derivative coefficients 32,64,128. Those numbers are synthetic, not anatomical calibration or adopted COIL label assignments. At zero radius the factor identities still hold but ratios of zero outputs are undefined.

Pi is the exact symbolic mathematical constant, not FASTPI, a rounded decimal, frequency or gain. Area has squared length dimension and derivative with respect to radius has length dimension. Geometric area sensitivity does not quantify force/displacement, stiffness, elasticity, pressure, biological perception, neural response, clinical sensitivity or measured performance. Two objects of identical area can have different mechanical or sensory response; those require separate models, units and evidence. No physical verification, anatomy, material mechanism, W coefficient, new operator or inference from prior exploratory labels. ITEM32 XX-FOLD ROMBUS DIAMOND geometry reserved; ITEM33 tactile model and ITEM37 synthetic record untouched.

## Exact symbolic rational contract

[ITEM31 fixture](../../../tests/BIOFIZZ_QUASTAR_COIL_FOIL_SENSITIVITY_ITEM31_R01_test.cpp) blob 45a2fbf50037f39fd7b88550084b1ba2c10a241d. Anonymous namespace project31() accepts raw c=n/d, nonnegative signed WIDE64 n and positive signed WIDE64 d; (0,0) explicitly unavailable radius, negative component or nonzero numerator with zero denominator malformed. Original representation retained. Unit tags unknown/compatible/incompatible are author-selected premises, not physical evidence. Missing radius takes precedence over unit disposition, and unknown/incompatible units withhold both derived quantities. Available area is stored as symbolic pi times raw rational coefficient (n*n)/(d*d); derivative as symbolic pi times (2*n)/d. The Symbolic type indicates the shared constant; no numeric pi evaluation or approximation. Each availability state independent. No fraction normalization: range HOLD refers to the specified raw representation, not mathematical nonexistence. For c=0/HI, area raw denominator square is unavailable but derivative 0/HI is available; a canonical zero could fit under a different protocol. No fallback selected. Valid zero with representable denominator is numeric; undefined, range-held, malformed and NORP NULL remain separate.

WIDE64 HI=9223372036854775807, LO=-9223372036854775808. Let B=3037000499=floor(sqrt(HI)); B^2=9223372030926249001<=HI, (B+1)^2=9223372037000250000>HI. Guard both components by B before squaring. Derivative requires n<=floor(HI/2)=4611686018427387903 before doubling. No unsafe minimum negation, wrap, narrowing, floating point, runtime division/remainder or rounding in evaluator; compile-time constant divisions only. Small scaling test n<=17,d<=3,f<=4 bounds n*f<=68 and square <=4624. Independent arbitrary-precision author oracle generated 91 literal rows and rechecked them after source blob readback, including raw numerator/denominator bounds; 45 small scaling tuples checked separately. Not native execution.

Nonzero cycle/protocol/radius-source/model-source, distinct radius and model source IDs, context aliases allowed. Author-selected local references not authentication or physical independence. Valid projection replaces whole represented witness and sets elastic_verified, sensory_verified, physical_verified false. Malformed false retains all represented prior fields even stale true flags; caller must honor returned status. No padding comparison. No external evidence ingestion or production payload admission.

## Frozen finite corpus

Radius numerators 0,1,2,3,16,32,64,B-1,B,B+1,HI/2,HI/2+1,HI; denominators 1,2,3,B-1,B,B+1,HI. Five unit tags 0,1,2,3,U64MAX; eight provenance patterns baseline, upper distinct, context aliases, four missing IDs, duplicate sources; three seeds empty, prior valid, malformed stale. 91*5*8*3=10920 calls; 2457 structurally true (819 each compatible, unknown units, incompatible units),8463 false. Compatible dispositions: 405 both available,288 derivative only,0 area only,126 both range-held. Eight special rational pairs (0,0),(1,0),(HI,0),(-1,1),(LO,1),(0,-1),(1,LO),(LO,LO) cross same tags and seeds:960 calls,27 tagged unknown radius true,933 false. No unknown radius is numeric zero.

Scaling controls: five numerators 0,1,3,16,17, three denominators 1,2,3, factors 1,2,4, three provenance patterns, two evaluations per tuple:270 true. Exact area factor square and derivative factor challenged, including zero without dividing by zero; no inference of COIL label mapping. Nine seven-call sequences available -> malformed denominator -> unknown radius -> area-only HOLD at zero/HI -> both HOLD at HI/1 -> exact zero -> restored report:63 calls,54 true,9 false. Finite selected corpus, not exhaustive of signed WIDE64 combinations or simultaneous corruption.

| Test-local project31() | Calls | Expected true | Expected false |
|---|---:|---:|---:|
| Rational/unit/provenance matrix |10920|2457|8463|
| Special rational pairs |960|27|933|
| Scaling controls |270|270|0|
| Retention transitions |63|54|9|
| Total |12213|2808|9405|

Compile-time anchors excluded; nested helper calls not counted. Direct production API occurrences added 0; cumulative 2613948 unchanged. 31/37 inventory items authored. ITEM19-31 primary candidate occurrences 1824089+12213=1836302; separately counted ITEM27 inverse 5382 and ITEM29 inverse 156264 unchanged, combined selected top-level count 1997948. Native executions 0. All outcomes expected, not physical observations or qualification receipts.

## Attribution and qualification

Entry registry ec26dd84ca765adba33a55819e6ea0a85b2757fc; 2381 latest-per-path entries checked, 63 ITEM01-30 scoped rows match. Inherited 63 discrepancies (62 differing tracked blobs, one absent path) unchanged since ITEM29 tree, outside scoped source/policy/gates. Historical prefix verified; self-hash exclusion remains; sidecar matches root LICENSE. Append actual new identities only; full canonical notice on both files. Independent PENCE HOLD.

Native Windows MSVC Win32/AMD64 C++20 /Od and /O2 intended. No new std headers, heap, CRT math, POSIX, runtime network, build registration or manual dispatch. Exit 0 expected; 1 entry flags; 2 matrix; 3 special pairs; 4 scaling; 5 transitions; 6 final flags. Text formulas and state labels independent of color; native accessibility pending. Native NOT_TESTED; CRE/STD/CRT/POSIX closure, PE/COFF/defaultlib/imports/startup/ISA and aggregate 4GiB/4096-page admission unproven. Entry QUADDI NI and DIAERY success, EXCITE, Checks and PR-PARITY in progress; no reviews and combined status empty. Core 18 lots/36 gates HOLD NOT_TESTED/57 edges; independent BR02-01/I and BR02-02/I HOLD; four math, 15 SDC and six supplemental lots unchanged. No production edits, force push, merge or release. Next ITEM32 XX-FOLD ROMBUS DIAMOND, independent 3:4:5 candidate vertices and area; no adoption here. Failure never becomes policy. RELEASE HOLD.
