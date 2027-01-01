<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR PENTAPI five witnesses / ITEM35 author challenge R01

Entry PR #703 branch bleeding/universal-bleed-r01 HEAD b491fec6f04375c0768d545d10859ec999354d6d, tree 3a1e73f784f7e84e24307bb518462f6a8817c27b, parent c6eab430ce618c121275a9ee6ea1815e77ab6f79. User authorization: additive BT02-04 LAB ITEM35 only. Preserve ITEM01-34, SPRUNG nomenclature, inventory including ITEM37, frozen production and all 63 inherited attribution discrepancies. No new acceptance or release.

## Authority and assumptions

[Inventory R03 ITEM35](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be lists geometry, force, displacement, pressure and energy as related, not independent measurements. [ITEM32](QUASTAR-XX-FOLD-ROMBUS-DIAMOND-ITEM32-R01.md) dba8881d4311136046b1ec2059182509f7e9f8f5 supplies diamond geometry; [ITEM33](QUASTAR-ABSTRACT-TACTILE-ITEM33-R01.md) a6211a77217640fdf60550f70b5bb28674b845b6 supplies conditional signed linear elasticity, named [SPRUNG](QUASTAR-ITEM33-SPRUNG-NOMENCLATURE-R01.md) 58b9d0fd3924d5fdd18642c42103701f33f321f2. [ITEM34](QUASTAR-COREO-ACCESSIBLE-CONTROLS-ITEM34-R01.md) a2d2d57c699b722cda99e3031ec1a2c85efb8e02 remains independent; no renderer invoked. ITEM28 helix, ITEM29 synthetic scale, ITEM30 unresolved W, ITEM31 symbolic circle area/derivative, ITEM32/33 and all historical witnesses remain unchanged. ITEM37's selected synthetic COIL64 negative winding record and assumptions preserved byte-for-byte; not used as input. No substitution of c=H/4 or physical assignment of COIL labels. Frozen PROMIBARB R02 a8d34c4234be04263aaa2a5c8219dd4891ff8c03; AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11; STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a; LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No nested AGENTS or external code copied.

Select a conditional abstract model with nonnegative geometric scale c, nonnegative constant stiffness k, signed displacement x from reference zero, and contact fraction f in [0,1]. Assume compatible units, diamond geometry, contact area equal to fraction of diamond area, static linear elastic balancing force, force magnitude acting normally on that area, and ideal recoverable elastic work from x=0 at constant k. These assumptions do not assert actual contact distribution, material response, shock absorption, damping, anatomy, clinical response, measured thresholds or SPRUNGCOIL dynamics. Equal pressure averages need not imply equal local pressure or sensation; geometry alone does not determine k or f. Energy is stored elastic energy relative to reference, not energy dissipated, power, RF energy or a biological measure. Pressure magnitude is unsigned and not a signed stress tensor. No independent observation established by five displayed fields.

## Conditional five-witness contract

| Witness | Formula | Dimension | Source-role dependency mask |
|---|---|---|---:|
| Geometry (diamond area) | A=3*c^2/2 | length squared | 17 |
| Force (signed external balance) | F=k*x | force | 22 |
| Displacement | x (raw source) | length | 4 |
| Mean pressure magnitude | p=abs(F)/(f*A), only if f*A>0 | force/length squared | 31 |
| Elastic energy | E=k*x^2/2=F*x/2 | force times length | 22 |

Supporting contact area C=f*A is not a sixth PENTAPI witness; mask 25. Masks c=1,k=2,x=4,f=8,model=16 identify direct/transitive quantity dependencies; global unit declaration gates all results. Force sign reverses when x is reflected; pressure magnitude and energy remain invariant at fixed c,k,f. Energy nonnegative; x=0 or k=0 gives zero force/energy if required operands known; pressure zero only when available force zero and positive available contact area. If known representable contact area is zero, pressure undefined even if force missing or held (zero denominator already established); not zero even for zero force. If contact unknown or held, do not infer zero contact by symbolic cancellation. Missing required operand otherwise takes precedence over unit hold and range hold. Geometry does not depend on force or displacement; force/energy independent of geometry/contact availability; known displacement can be retained as available in full signed WIDE64 even when derived force/energy held. This is independent availability, not independent measurement.

## Exact representation and arithmetic

[ITEM35 fixture](../../../tests/BIOFIZZ_QUASTAR_PENTAPI_FIVE_WITNESSES_ITEM35_R01_test.cpp) blob e53e46897516c468705206077ab207d09ca80129. Test-local project35() retains raw pairs c=Cn/Cd, k=Kn/Kd, x=Xn/Xd, f=Fn/Fd. Denominators positive for known values, (0,0) individually denotes unknown; negative denominator or nonzero numerator with zero denominator malformed. c,k,f nonnegative, f<=1, signed x including LO allowed as raw evidence. Five distinct nonzero source-role IDs, cycle and protocol nonzero; context aliases allowed. Source IDs not authentication or independence. Unknown/incompatible units share unit_hold but original unit tag retained. Output includes explicit dependency masks, exact raw unreduced rational pairs and per-quantity availability. Successful structural projection clears physical_verified, sensory_verified and independent_measurements; rejection leaves every prior represented field unchanged, including stale flags. No padding comparison, physical measurement or new payload admission.

A=3*Cn^2/(2*Cd^2), C=3*Cn^2*Fn/(2*Cd^2*Fd), F=Kn*Xn/(Kd*Xd), E=Kn*Xn^2/(2*Kd*Xd^2), p=2*Kn*abs(Xn)*Cd^2*Fd/(3*Kd*Xd*Cn^2*Fn). These are exact raw fractions, not numerical division; pressure is computed only with known positive contact denominator and available force. No normalization, implicit unit conversion, FASTPI substitution, floating point, rounding, saturation or wrap. For a concrete synthetic anchor c=3/2,k=5/3,x=-3/2,f=1/4 in abstract consistent units: A=27/8, C=27/32, F=-15/6, x=-3/2, p=480/162, E=45/24. This is distinct from ITEM37. Reflection x=+3/2 changes F sign only among derived force/pressure/energy. Display text should retain units, signs, availability and dependency information without reliance on color; renderer/assistive tests remain NOT_TESTED.

WIDE64: HI=9223372036854775807, LO=-HI-1. Author-selected B=10000 for raw arithmetic inputs except pressure and raw displacement passthrough; abs(n), positive d<=B before products. Geometry <=3B^2, contact and energy <=3B^3=3000000000000, force <=B^2. Pressure uses separate raw envelope P=4000 after its dependency checks; numerator <=2P^5 and denominator <=3P^5=3072000000000000000<HI. No unsafe abs(LO); LO is preserved by raw displacement but force/energy range-held. Products proven before evaluation, compile-time bound assertions use division; no runtime division/remainder. Pressure HOLD can occur although other four witnesses available; no reduction fallback even if equivalent simplified fraction could fit. Limits are conservative representation controls, not physical operating limits. Fifteen boundary calls: all raw numerators/denominators at +/-P (valid fraction 1), exact maximum pressure coefficients, then each of four denominators separately P+1 holds pressure only, three provenance patterns.

## Frozen finite corpus and author-side verification

Scalar pair tables from source: seven c, six k, seven x, six f; 1764 raw combinations; 900 structurally valid. Five unit tags 0,1,2,3,U64MAX; five provenance patterns baseline, upper distinct, context aliases, missing displacement ID, duplicate model/stiffness IDs; three prior seeds empty, valid, stale. 1764*5*5*3=132300 calls, 24300 true,108000 false. This selected corpus is not exhaustive of WIDE64 or all source collision mutations. Independent arbitrary-precision readback enumerated all raw combinations, checked literal sample states and pressure coefficient equality via force/contact product. Counts below are compatible-unit subset replicated across three valid provenance patterns and three seeds. Counts overlap because witnesses share dependencies.

| Available witness | Raw combinations | Replicated available | Replicated zero |
|---|---:|---:|---:|
| Geometry |450|4050|1350|
| Force |360|3240|1620|
| Displacement |750|6750|1350|
| Pressure |12|108|72|
| Energy |360|3240|1620|

108 all-five-available cases; 1350 undefined pressure due to known zero contact; 324 pressure-only envelope HOLD cases (36 raw). Unknown/held other cases retain their own state. Six ten-call chains: valid -> invalid fraction reject -> zero contact -> missing geometry -> missing displacement -> pressure-specific range HOLD -> reflection -> incompatible units -> duplicate source reject -> restored report. 60 calls,48 true,12 false. Boundary stress 15 true. Exact literal anchor and compile-time assertions excluded from runtime call accounting.

| Test-local project35() | Calls | Expected true | Expected false |
|---|---:|---:|---:|
| Operand/unit/provenance matrix |132300|24300|108000|
| Retention/reflection chains |60|48|12|
| Pressure envelope boundary |15|15|0|
| Total |132375|24363|108012|

Direct production API occurrences added 0; cumulative 2613948 unchanged. 35/37 inventory items authored. ITEM19-35 primary candidate occurrences 2011529+132375=2143904; ITEM27 inverse 5382 and ITEM29 inverse 156264 unchanged; combined selected top-level count 2305550. Native executions 0. Author-side arithmetic verification is not independent PENCE or native receipts. No empirical probabilities or independent physical observations inferred.

## Attribution and qualification

Entry registry 3dbec3e73bb2dbb0c1999a3ea6ba9a7ffecd412f; 2390 latest-per-path entries checked, 72 scoped ITEM01-34/inventory/nomenclature rows match. All 63 inherited discrepancies (62 differing tracked blobs, one absent path) unchanged since ITEM34 parent tree; outside scope. Preserve prefix, self-hash exclusion and root license sidecar. Append actual new blob identities only. Independent PENCE HOLD.

Native Windows MSVC Win32/AMD64 C++20 /Od and /O2 intended. Exit 0 expected; 1 entry flags; 2 matrix; 3 retention; 4 pressure bounds; 5 final flags. No new standard headers, heap, CRT math, POSIX, runtime network, build registration or manual dispatch. Native NOT_TESTED; CRE/STD/CRT/POSIX closure, PE/COFF/defaultlib/imports/startup/ISA, 4GiB/4096-page admission and renderer/assistive verification outstanding. Entry QUADDI NI and DIAERY success, EXCITE failure, PR-PARITY in progress and Checks pending; no reviews or combined statuses. Core 18 lots/36 gates HOLD NOT_TESTED/57 edges; independent BR02-01/I and BR02-02/I HOLD; four math, 15 SDC and six supplements unchanged. No production edits, force push, merge or release. Reserve ITEM36 QUAREM explicit review and copyable record; no simulated votes or independent approval. ITEM37 untouched. Failure never becomes policy. RELEASE HOLD.
