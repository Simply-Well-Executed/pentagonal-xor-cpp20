<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR bipolar torsion / ITEM24 author challenge R01

Entry PR #703 branch bleeding/universal-bleed-r01 HEAD 5edcb4f519ac79ab74e9b67386a9e39dd129086e, tree ed2f4b13ed48796213939df0629bb379451d4f53, parent fa850f1665ec5f4d61677852455fb949cb816dc9. Explicit user authorization: additive BT02-04 LAB ITEM24 only. Preserve ITEM01-23, frozen production, inventory and 63 inherited attribution discrepancies. No new acceptance or release.

## Authority and scope

[Inventory R03 ITEM24](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be identifies bipolar torsion as an orientation candidate, no physical mechanism. Its historical circular helix example and decimal results remain separate exploratory records; neither radius nor pitch nor physical units adopted here. [ITEM21](QUASTAR-AIRGRAP-ROMBUS-ITEM21-R01.md) c7887b2cc637b953b3949815447bf74bc35c5b8c, [ITEM22](QUASTAR-ROMBUS-QUADRATIC-ITEM22-R01.md) afe62c59ed24b09d0391c46aa9477168b6d83f31, [ITEM23](QUASTAR-QUBYTE-SIGNED-ITEM23-R01.md) 14c535caeb52a22f4819a69245e906d8ac52d0f2 remain independent. [PROMIBARB R02](../../../shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp) a8d34c4234be04263aaa2a5c8219dd4891ff8c03 unchanged. AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11, STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a, LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No applicable nested AGENTS; no external code copied. AIRGRAP/AIRGAP, UZUMAKI, PEACH, 901, Z-PLANE 12:8:4, Pentagonal-NORP 3Pi, X/Y complement and Upper/Lower-Qubyte remain distinct. No new PiPi or project-local operator definition. ITEM25 photon grinding/surfing reserved, ITEM28 springcoil construction not implemented.

## Mathematical candidate and counterpoint

Author-selected fixed right-handed XYZ frame, common z-axis through origin, t increasing in radians, abstract length units. Smooth circular-helix family r(t)=(a cos t, s a sin t, b t), a>=0, s=+1 or -1, b signed axial advance per radian. No measured trajectory, physical dimensions, pitch adopted from historical model, temporal frequency, photon, material or force input. s is azimuthal winding sign as viewed from +z with standard xy orientation, b sign is axial advance; neither alone determines signed geometric torsion. For a>0, speed squared a^2+b^2, cross-product squared a^2(a^2+b^2), scalar triple product s*a^2*b. Thus curvature k=a/(a^2+b^2), signed Frenet torsion tau=s*b/(a^2+b^2). Curvature nonnegative, denominator strictly positive; signs depend on fixed right-handed frame. Analytic derivation from derivatives, not numerical sampling. Torsion units reciprocal abstract length, distinct from mechanical torque (force times lever arm), material twist and optical polarization/helicity. No physical mechanism established.

| Transformation | Parameter map | Curvature | Torsion |
|---|---|---|---|
| Mirror y -> -y | (s,b)->(-s,b) | same | negative of original |
| Mirror z -> -z | (s,b)->(s,-b) | same | negative of original |
| Both mirrors | (s,b)->(-s,-b) | same | same |
| Reverse parameter t -> -t | (s,b)->(-s,-b) | same | same |

Both mirrors give a proper half-turn about x; reversal traverses the same curve oppositely, not a single spatial reflection. Same axis as an unoriented line; positive z convention remains fixed in the reports. Two identical mirrors restore original parameters and provenance, not a new measurement. At b=0 and a>0 the planar circle has exactly zero torsion, positive curvature. At a=0,b!=0 straight line has zero curvature mathematically but Frenet torsion undefined; at a=b=0 constant curve is nonregular, neither curvature nor torsion defined by Frenet formulas. Test-local witness deliberately withholds both ratios for a=0 rather than pretending curvature or torsion measured; denominator and numerator zero placeholders only. Undefined is not numerical zero, malformed, missing, NORP NULL, or CENTRIX. Signed scalar q in ITEM23 is not torsion.

## Exact implementation and bounds

[ITEM24 fixture](../../../tests/BIOFIZZ_QUASTAR_BIPOLAR_TORSION_ITEM24_R01_test.cpp) blob a127b05e2ee78db47b8ae92a6bacf26269fca326. Test-local project24() accepts 0<=a<=B, -B<=b<=B, B=1000000000, s exactly +/-1; cycle/protocol/axis/source nonzero, axis and observation source distinct; context aliases allowed. These are author-selected arithmetic and provenance controls, not a source-defined universal torsion operator. Common axis is a declared reference identifier, not proof of physical alignment, authentication or independent observation. Original signed inputs and IDs retained, exact raw numerator and denominator not reduced. Valid degenerate record structurally true with unavailable ratios; malformed false retains all prior represented fields, even stale flags. No padding comparison; caller must check status. Derived mirrors keep provenance, no new source identity. Independent oracle uses bounded abs(b), sign classification and explicit degeneracy; separate literal witnesses 3/25 curvature, +/-4/25 torsion, planar zero, undefined line and maximum denominator.

WIDE64: a^2,b^2<=10^18, sum<=2*10^18<9223372036854775807; signed s*b in [-B,B]. Guard before multiplication or negation, no signed MIN negation, no narrowing, floating arithmetic, rounding, sqrt, trig or runtime division in evaluator. Rational pair retains common positive denominator. Derivative expressions with a^2 factors could exceed signed W64 and are NOT evaluated by native candidate. Author-side arbitrary-precision derivative oracle independently checks scalar triple/cross quotient identity at t=0 for all 90 nondegenerate selected triples and 18 degenerate triples; by rotational symmetry the analytic formula is t-independent. This is not C++ execution.

## Frozen finite corpus

Radius values LO,-1,0,1,3,24,B-1,B,B+1,HI; axial values LO,-B-1,-B,-B+1,-4,-1,0,1,4,B-1,B,B+1,HI; winding LO,-2,-1,0,1,2,HI. Eight provenance patterns (baseline, upper distinct IDs, context aliases, missing cycle, missing protocol, missing axis, missing source, duplicate axis/source); three seeds (empty, prior valid, malformed stale). 10*13*7*8*3=21840 calls, 972 structural true, 20868 false. Valid dispositions 360 positive,360 negative,90 zero,162 undefined. Exact extrema and malformed values challenged before arithmetic. Finite corpus not exhaustive across all integers or simultaneous corruption. Each of 108 valid triples x3 provenance patterns is evaluated in original, y-mirror, z-mirror, both-mirror, restored states: 1620 calls all true, 270 defined and 54 undefined original controls, verify signed invariants and full restoration. No assumption of physical mirror operation. Nine seed/provenance sequences: positive -> malformed LO axial -> planar zero -> undefined line -> negative; 45 calls,36 true,9 false. Five literal runtime checks in main counted separately; compile-time repetitions excluded.

| Test-local project24() | Calls | Expected true | Expected false |
|---|---:|---:|---:|
| Parameter/provenance matrix |21840|972|20868|
| Reflection invariants |1620|1620|0|
| Retention transitions |45|36|9|
| Runtime literal anchors |5|5|0|
| Total |23510|2633|20877|

Direct production API occurrences added 0; cumulative 2613948 unchanged. 24/37 inventory items authored; ITEM19-24 test-local occurrences 1038729+23510=1062239 separate from production denominator. Native executions 0. Expected outcomes not native receipts, physical observations, throughput or probabilities.

## Attribution and qualification

Entry registry b67d30cf13b46a0a34552ab919f0e1aa869d25d5; 2367 latest-per-path entries checked, 49 ITEM01-23 rows match. Inherited 63 discrepancies (62 differing tracked blobs, one absent path) unchanged since ITEM22 tree, outside scoped source/policy/gates. Self-hash exclusion remains; sidecar matches root LICENSE. Preserve historical prefix, append actual new identities only. Full canonical notice on both new files; independent PENCE HOLD.

Native Windows MSVC Win32/AMD64 C++20 /Od and /O2 intended. No new std headers, heap, CRT math, POSIX, runtime network, build registration or manual dispatch. Exit 0 expected; 1 entry flags/literals; 2 matrix; 3 symmetry; 4 transitions; 5 final flags. Text labels and formulas independent of color; native accessibility pending. Native NOT_TESTED; CRE/STD/CRT/POSIX closure, PE/COFF/defaultlib/imports/startup/ISA and aggregate 4GiB/4096-page admission unproven. Entry QUADDI NI and DIAERY success, EXCITE failure, Checks and PR-PARITY pending; no reviews and combined status empty. Core 18 lots/36 gates HOLD NOT_TESTED/57 edges; independent BR02-01/I and BR02-02/I HOLD; four math, 15 SDC and six supplements unchanged. No production edits, force push, merge or release. Next ITEM25 photon grinding/surfing, metaphor and unverified physical hypothesis only. Failure never becomes policy. RELEASE HOLD.
