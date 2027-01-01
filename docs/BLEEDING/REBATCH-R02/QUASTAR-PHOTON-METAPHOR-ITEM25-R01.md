<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR photon grinding/surfing / ITEM25 author challenge R01

Entry PR #703 branch bleeding/universal-bleed-r01 HEAD 0bd0f39d8935f2ec74632504f67d1c67c7b7a881, tree 0ba816e7e0aa4f3084fcb3e72606f0e4783d12e9, parent 5edcb4f519ac79ab74e9b67386a9e39dd129086e. Explicit user authorization: additive BT02-04 LAB ITEM25 only. Preserve ITEM01-24, frozen production, inventory and 63 inherited attribution discrepancies. No new acceptance or release.

## Authority and scientific separation

[Inventory R03 ITEM25](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be identifies photon grinding/surfing as metaphor/unverified physical hypothesis. It supplies no physical mechanism or operational definition. [ITEM23](QUASTAR-QUBYTE-SIGNED-ITEM23-R01.md) 14c535caeb52a22f4819a69245e906d8ac52d0f2 and [ITEM24](QUASTAR-BIPOLAR-TORSION-ITEM24-R01.md) aa7e3de3fbd9d0b5647f2cd29e7a46753e2f6c9f remain independent signed scalar and geometric torsion candidates. [ITEM21](QUASTAR-AIRGRAP-ROMBUS-ITEM21-R01.md) c7887b2cc637b953b3949815447bf74bc35c5b8c, [ITEM22](QUASTAR-ROMBUS-QUADRATIC-ITEM22-R01.md) afe62c59ed24b09d0391c46aa9477168b6d83f31 and [PROMIBARB R02](../../../shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp) a8d34c4234be04263aaa2a5c8219dd4891ff8c03 unchanged. AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11, STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a, LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No nested AGENTS applicable. No external code or source prose copied; scientific references below are pointers only, not admitted software or new dependencies.

Scientific references consulted 2026-12-31: OpenStax University Physics Vol. 2, [16.2 Plane Electromagnetic Waves](https://openstax.org/books/university-physics-volume-2/pages/16-2-plane-electromagnetic-waves); Vol. 3, [1.7 Polarization](https://openstax.org/books/university-physics-volume-3/pages/1-7-polarization) and [6.3 The Compton Effect](https://openstax.org/books/university-physics-volume-3/pages/6-3-the-compton-effect). Established contextual physics: plane electromagnetic waves in vacuum have transverse fields; polarization concerns field/state structure, phase concerns oscillation relative to a specified reference; a photon of definite frequency has energy h*f and vacuum momentum magnitude h*f/c; Compton scattering exchanges energy and momentum with matter. None of these propositions verifies either project-local metaphor. No experiment, measured frequency, medium, trajectory or polarization state supplied for ITEM25. Do not infer that photons have a classical corkscrew trajectory merely from circular polarization, that a changing phase is a spatial deflection, or that a sharp transition creates a mechanical barb. Real optical systems may bend rays or exchange momentum; the toy cases do not rule out other physical models. No universal claim about individual photon trajectories, path measurements, recovery probabilities or RF performance.

| Quantity | Distinct interpretation |
|---|---|
| Geometry | Declared mathematical curve or ray reference |
| Curvature | Local bending of regular curve |
| Frenet torsion | Signed nonplanarity where defined; not mechanical torque or polarization |
| Phase | Oscillation coordinate relative to reference; not path position |
| Polarization | Transverse field/state structure; not photon orbital path |
| Scattering | Physical interaction requiring a model/evidence; idealized corner only illustrates direction change |
| Grinding/surfing | Independent project-local labels; unverified physical mechanism |

## Exact counterexamples (synthetic, not optical experiment)

Author-selected fixed right-handed frame, propagation reference +z, normalized field amplitudes and phase phi=kz-omega*t sampled at phi=q*pi/2, q=0,1,2,3. Positive/negative rotating labels refer to signs in these formulas as phi increases, not a laboratory handedness or helicity convention (at fixed z phase decreases with increasing t for omega>0). No numeric k, omega, time or wavelength selected. Four classical plane-wave reference field patterns: (cos(phi),0,0), (cos(phi),sin(phi),0), (cos(phi),-sin(phi),0), (-sin(phi),0,0). The last shifts phase by +pi/2 relative to the first without changing linear polarization. All four use the same straight geometric reference direction, curvature zero, Frenet torsion undefined. Field tip rotation is not a spatial photon trajectory. A zero instantaneous linear field sample does not change the declared polarization class. These are normalized mathematical samples, not measured electromagnetic fields or single-photon amplitudes.

| Scene | q=0 | q=1 | q=2 | q=3 |
|---|---|---|---|---|
| Linear | (1,0) | (0,0) | (-1,0) | (0,0) |
| Rotating + | (1,0) | (0,1) | (-1,0) | (0,-1) |
| Rotating - | (1,0) | (0,-1) | (-1,0) | (0,1) |
| Shifted linear | (0,0) | (-1,0) | (0,0) | (1,0) |

All field z components zero. A separate corner proxy has incoming +z and outgoing +x, no field or phase supplied and no defined Frenet derivatives at the corner. It is not a Compton scattering simulation, energy balance or physical observation. Helix proxy only carries a geometry label; no curvature/torsion values or optical state assigned (ITEM24 not duplicated). Unknown scene carries no geometry or field data. These counterexamples show insufficiency of geometry/phase/polarization associations, not impossibility of physically coupled effects in a specified system.

## Test-local evidence contract

[ITEM25 fixture](../../../tests/BIOFIZZ_QUASTAR_PHOTON_METAPHOR_ITEM25_R01_test.cpp) blob b4c2c17f4f342615e68ec1360326f0523b953867. Anonymous namespace project25() uses two independent label tags grinding/surfing, seven scene tags, basis unknown/mathematical/hypothesis, and quarter index. These tags, provenance schema and validation rules are author-selected controls, not adopted operators or a physical claim adjudicator. Unknown scene permits unknown or hypothesis basis; known toy scene permits mathematical or hypothesis basis. Hypothesis remains unverified even with a model reference. Both labels may accompany any valid scene; neither changes its field or geometry. An unsupported basis tag (including 3, reserved only as an invalid challenge, not a measured evidence enum) is rejected; the fixture has no physical-evidence ingestion API. A rejected report is not a falsified hypothesis. No mutation of frozen source or inference of missing definitions.

Nonzero cycle/protocol/model_source/claim_source required, model and claim sources distinct, context aliases allowed. IDs are declared local references, not authentication, independent observation or global proof. Valid plane quarter index 0..3, other scenes require zero placeholder with phase unavailable. All original report fields retained. Directions, phase and field have separate availability flags; curvature_zero true asserts the exact straight reference fact, false means no zero assertion (not nonzero curvature). torsion_defined false throughout this restricted fixture; helix label alone does not supply parameters, not a mathematical assertion that all helices have undefined torsion. Both physical_verified and mechanism_verified always false on successful replacement. Unknown/no sample differs from a known zero field, undefined Frenet torsion, malformed input and prospective NORP NULL. Structural false preserves complete prior represented witness including stale physical_verified=true; caller must honor returned status. No padding comparison. No new payload admission, physical verification or qualification.

WIDE64: only bounded signed values -1,0,+1 used for vectors and signs; multiplication and negation remain within that set. Unsigned table indexes checked before use; provenance extrema use MAX minus at most 3; no signed minimum negation, narrowing, runtime division, rounding, trig, float or physical units conversion. Independent literal field table and author-side integer quarter-turn recurrence verify all 16 samples, four phase-offset and four reflection comparisons. No physical observation or native C++ execution.

## Frozen finite corpus

Matrix: five label tags 0,1,2,3,U64MAX; five basis tags 0,1,2,3,U64MAX; nine scene tags 0..7,U64MAX; six quarter tags 0..4,U64MAX; eight provenance patterns baseline, upper distinct, context aliases, four missing IDs and duplicate model/claim source; three seeds empty, prior valid, stale malformed with physical/mechanism/torsion flags true. 5*5*9*6*8*3=32400 calls; 684 expected true, 31716 false. Valid scene counts unknown 36, each of four plane scenes 144, corner 36, helix proxy 36. Counterexample matrix 4 quarters *3 provenance *4 plane scenes=48 true; same propagation and straight geometry, separate phase/polarization, mirrored field y sign; no torsion or physical verification. Nine seed/provenance sequences: rotating field -> rejected unsupported basis -> unknown hypothesis -> corner analogy -> helix proxy; 45 calls (36 true,9 false). Every represented field compared to literal oracle or prior witness. Finite selected corpus, not all 64-bit input combinations or arbitrary corruption. Compile-time assertions excluded from runtime accounting.

| Test-local project25() | Calls | Expected true | Expected false |
|---|---:|---:|---:|
| Label/basis/scene/provenance matrix |32400|684|31716|
| Plane counterexamples |48|48|0|
| Retention transitions |45|36|9|
| Total |32493|768|31725|

Author-side cardinality enumeration and exact field sample checks performed independently. Native executions 0. Direct production API occurrences added 0; cumulative 2613948 unchanged. 25/37 inventory items authored; ITEM19-25 test-local occurrences 1062239+32493=1094732, separate from production denominator. Counts are expected outcomes, not measured optical probabilities, reception rates, observed trajectories or qualification receipts.

## Attribution and qualification

Entry registry 610b36cd3aa76e7c0428e3ce873b157f42805fc0; 2369 latest-per-path entries checked, 51 ITEM01-24 rows match. Inherited 63 discrepancies (62 differing tracked blobs, one absent path) unchanged since ITEM23 tree, outside scoped source/policy/gates. Self-hash exclusion remains; sidecar matches root LICENSE. Preserve historical prefix, append actual new identities only. Full canonical notice on both new files; independent PENCE HOLD.

Native Windows MSVC Win32/AMD64 C++20 /Od and /O2 intended. No new std headers, heap, CRT math, POSIX, runtime network, build registration or manual dispatch. Exit 0 expected; 1 entry flags; 2 matrix; 3 counterexamples; 4 transitions; 5 final flags. Text labels and vector table independent of color; native accessibility pending. Native NOT_TESTED; CRE/STD/CRT/POSIX closure, PE/COFF/defaultlib/imports/startup/ISA and aggregate 4GiB/4096-page admission unproven. Entry QUADDI NI and DIAERY success, EXCITE in progress, Checks and PR-PARITY pending; no reviews and combined status empty. Core 18 lots/36 gates HOLD NOT_TESTED/57 edges; independent BR02-01/I and BR02-02/I HOLD; four math, 15 SDC and six supplements unchanged. Preserve AIRGRAP/AIRGAP, UZUMAKI, PEACH, 901, Z-PLANE, Pentagonal-NORP, profile labels and X/Y independently. No production edits, force push, merge or release. Next ITEM26 circular Y and y=m*x*c, line-circle intersection, m undefined; not adopted here. Failure never becomes policy. RELEASE HOLD.
