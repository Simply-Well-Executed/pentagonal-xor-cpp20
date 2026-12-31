<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR UZUMAKI self-winding springcoil / ITEM28 author challenge R01

Entry PR #703 branch bleeding/universal-bleed-r01 HEAD 6fe592356869961e055a1845d7b31480ca1d1012, tree 262d0a69088801d89ceb0b099a4080c4afcc50c6, parent 3445d183a6193da5dcce68e658fc18c9cc99181c. Explicit user authorization: additive BT02-04 LAB ITEM28 only. Preserve ITEM01-27, frozen production, inventory and 63 inherited attribution discrepancies. No new acceptance or release.

## Authority and scope

[Inventory R03 ITEM28](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be specifies candidate circular helix, pitch independent. [ITEM24](QUASTAR-BIPOLAR-TORSION-ITEM24-R01.md) aa7e3de3fbd9d0b5647f2cd29e7a46753e2f6c9f retains its independent curvature and Frenet torsion witness; [ITEM25](QUASTAR-PHOTON-METAPHOR-ITEM25-R01.md) 741e2e34d1de8602a38138cea7d04e184e4186ae retains optical metaphors; [ITEM26](QUASTAR-CIRCULAR-Y-ITEM26-R01.md) ed5967792837cb209267e05e52ec44f60ac6f7a7 retains line/circle constraint; [ITEM27](QUASTAR-EXACT-QUARTER-ITEM27-R01.md) 477d0cd34d3225d4facd3ce4b36bef0aa25a595a retains exact quarter relation. Frozen [PROMIBARB R02](../../../shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp) a8d34c4234be04263aaa2a5c8219dd4891ff8c03 unchanged. AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11, STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a, LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No applicable nested AGENTS. No external code copied.

The name self-winding is exploratory, not a demonstrated self-actuation or energy source. Circular helix is one author-selected geometry, not a definition of every UZUMAKI spiral, PEACH envelope or reverse Fibonacci contraction. No force, spring constant, material, tension, coil thickness, contact, time evolution, photon propagation, gain, bandwidth, anatomical calibration or new PiPi semantics supplied. ITEM24 torsion is not recomputed, ITEM27 c=H/4 is not a radius/pitch constraint. COIL 16/32/64 dimensions reserved for ITEM29.

## Conditional geometry and counterpoint

Use a fixed right-handed Cartesian frame, z-axis through origin, dimensionless parameter u in turns, radius A>=0, signed axial advance P per positive parameter turn, azimuthal sign s=+1 or -1. Abstract common length unit for A and P. The selected continuous reference curve is r(u)=(A cos(2*pi*u),s*A sin(2*pi*u),P*u). With A>0 and P nonzero it is a circular helix. P is independent of A, with magnitude abs(P) the unsigned pitch. No selected ratio between them; no identification of u with time. To relate symbolically to ITEM24, t=2*pi*u, b=P/(2*pi), a=A; no numerical pi conversion or ITEM24 production change. Winding sign denotes direction with increasing u in this frame, not an optical or physical helicity convention.

Transverse radius squared is A^2. For u+1, x,y unchanged and z increases by P. Full 3D position is NOT periodic for P nonzero; only transverse coordinates repeat. For u-1, axial displacement is -P. A>0,P=0 gives a planar circle; A=0,P nonzero an axial line with no visible azimuthal winding; A=P=0 a constant point. The stored azimuthal sign remains a parameter even when geometry cannot distinguish it. A degenerate point is not NORP NULL or missing data. At zero parameter the reference sample is (A,0,0), not necessarily CENTRIX. No implication of a mechanical spring or physical self-winding. Arbitrary angles generally require irrational coordinates; this fixture is a quarter-turn sample validator, not a general trigonometric evaluator.

| Transformation | Parameter change | Coordinate result |
|---|---|---|
| Y mirror | s -> -s | (x,-y,z) |
| Z mirror | P -> -P | (x,y,-z) |
| Parameter reversal with matching sample | (s,P,u)->(-s,-P,-u) | same position |
| Repeat matching reversal | restore all three | same original report |
| Positive full turn | u -> u+1 | (x,y,z+P) |
| Negative full turn | u -> u-1 | (x,y,z-P) |

Parameter reversal changes signed advance per positive parameter turn, not the original point or radial magnitude. Derived transformations retain declared provenance, not new observations or actor identities.

## Exact quarter-turn witness

[ITEM28 fixture](../../../tests/BIOFIZZ_QUASTAR_UZUMAKI_SPRINGCOIL_ITEM28_R01_test.cpp) blob 3e8cb122b797ff44b58544e9fabd44ef0edd88e0. Test-local project28() uses A=a/d, P=p/d, u=q/4 with common positive denominator d. Bound B=1000000000, 0<=a<=B, -B<=p,q<=B, 1<=d<=B, s exactly +/-1. These are author-selected rational representation and arithmetic bounds, not physical limits. Normalize signed quarter residue to j in 0..3; transverse numerators use exact cosine/sine table in {0,+1,-1}, y includes s; raw axial numerator p*q and denominator 4*d. Retain original report, transverse denominator d, squared radius numerator a^2 (denominator d^2), and one-turn axial numerator 4*p (denominator 4*d). No numerical pi, normalization of raw fractions, sqrt, trig, floating arithmetic or rounding. All samples exact at declared phase points; no interpolation. Shape and winding-visible flag distinguish degenerate valid curves. New physical_verified always false.

Nonzero cycle/protocol/axis/source, distinct axis and observation source; context aliases allowed. These local IDs do not prove physical alignment, authentication, independent observation or replay protection. False preserves complete prior represented witness, even a stale physical_verified=true; caller must honor return. All original fields and all witness fields compared, not padding. No unknown-value encoding supplied: malformed denominator/axis/phase rejected; zero radius, pitch or phase remain valid numeric values. No conflation with prospective NORP NULL.

WIDE64 proof: validate before arithmetic; abs(a,p,q)<=B, d<=B, s exactly +/-1. Negations bounded, never LO. Signed q%4 divisor nonzero, normalized index 0..3, independent oracle uses abs(s*q)%4. Products p*q,a^2 <=B^2=10^18, x^2+y^2 <=2B^2 conservative, difference of two valid axial numerators <=2B^2, within HI=9223372036854775807; 4*d and 4*p bounded by 4B. Quarter offset +/-4 checked for model domain before calling project28, intermediate q+step bounded by B+4. All casts of indices occur after nonnegative bounded checks. No physical coordinate scaling. Runtime remainder present; Win32 compiler-generated arithmetic helper closure must be inspected.

## Frozen finite corpus and independent checks

Valid lattice: a={0,1,3,B}; p={-B,-3,-1,0,1,3,B}; q={-B,-B+1,-5,-4,-3,-2,-1,0,1,2,3,4,5,B-1,B}; d={1,2,3,B}; s={-1,+1}. 3360 raw tuples x3 provenance patterns (baseline, distinct upper IDs, context aliases) x3 seeds (empty, prior valid, malformed stale)=30240 calls. Shapes: 1080 constant,6480 axial,3240 planar,19440 helix. All structurally true. Numeric mutations five fields x eleven values LO,-B-1,-B,-2,-1,0,1,2,B,B+1,HI, plus five provenance mutations (four missing IDs, duplicate axis/source), x3x3=540 calls,207 true,333 false. Finite selected corpus, not all integer combinations or simultaneous corruption.

Symmetry: each raw tuple x3 provenance receives original, y mirror, z mirror, matching parameter reversal, and restored reversal (50400 calls); plus 5824 in-envelope raw signed full-turn neighbors x3=17472 calls. Out-of-envelope shifted samples not evaluated in symmetry corpus; numeric boundary mutations challenge rejection separately. 67872 calls all true. Independent author-side BigInt quarter-rotation recurrence (read back committed candidate blob before tree creation) checked 3360 raw samples, exact radius invariance, y reflection, matching reversal, and 5824 signed periodic displacements. These are arithmetic checks, not native receipts. Nine provenance/seed sequences helix -> malformed phase -> planar circle -> axial line -> constant point -> opposite winding and advance; 54 calls,45 true,9 false. No duplicated ITEM24 derivative corpus or ITEM27 reduction corpus.

| Test-local project28() | Calls | Expected true | Expected false |
|---|---:|---:|---:|
| Exact sample lattice |30240|30240|0|
| Malformed/metadata mutations |540|207|333|
| Symmetry and turn displacement |67872|67872|0|
| Retention transitions |54|45|9|
| Total |98706|98364|342|

Compile-time assertions excluded; no nested helper calls in production denominator. Direct production API occurrences added 0; cumulative 2613948 unchanged. 28/37 inventory items authored; ITEM19-28 primary test-local occurrences 1538636+98706=1637342; separately counted ITEM27 inverse 5382 unchanged, combined top-level 1642724. Native execution 0, expected outcomes only.

## Attribution and qualification

Entry registry 3d872efb95b7051b8f66fbe089a8d5638df4ad73; 2375 latest-per-path entries checked, 57 ITEM01-27 rows match. Inherited 63 discrepancies (62 differing tracked blobs, one absent path) unchanged since ITEM26 tree, outside scoped source/policy/gates. Historical registry prefix verified; self-hash exclusion remains, sidecar matches root LICENSE. Append actual new identities only; full canonical notice on both files. Independent PENCE HOLD.

Native Windows MSVC Win32/AMD64 C++20 /Od and /O2 intended. No new std headers, heap, CRT math, POSIX, runtime network, build registration or manual dispatch. Exit 0 expected; 1 entry flags; 2 matrix; 3 malformed; 4 symmetry; 5 transitions; 6 final flags. Text formulas and shape labels independent of color; native accessibility pending. Native NOT_TESTED; CRE/STD/CRT/POSIX closure, PE/COFF/defaultlib/imports/startup/ISA and aggregate 4GiB/4096-page admission unproven. Entry QUADDI NI and DIAERY success, EXCITE, Checks and PR-PARITY failure; no reviews and combined status empty. Core 18 lots/36 gates HOLD NOT_TESTED/57 edges; independent BR02-01/I and BR02-02/I HOLD; four math, 15 SDC and six supplemental lots unchanged. Preserve AIRGRAP/AIRGAP, PEACH, 901, Z-PLANE, Pentagonal-NORP, profile labels, X/Y and all prior models independently. No production edits, force push, merge or release. Next ITEM29 COIL 16/32/64 synthetic dimensions; no anatomical calibration. Failure never becomes policy. RELEASE HOLD.
