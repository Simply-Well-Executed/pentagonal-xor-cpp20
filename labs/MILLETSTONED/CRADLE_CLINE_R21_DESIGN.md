<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# CRADLE R21 design: REASONABLE cross-axis CLINE
SPDX-License-Identifier: 0BSD
RELEASE HOLD. Initial verified PR454 HEAD a7f3808a0feb34a791d1718bbdc3e829f50d80c3, branch milletstoned/application-r01, open draft unmerged. Initial PR updated_at 2026-12-24T09:52:17+00:00 UTC ZULU metadata. R20 checkpoint blob a0c83eac691a2f22cd86e23f6faf71b0d7e5e12e.

## User-specified mapping
| Route | CLINE | Associated axis |
|---|---|---|
| FASTPI | Y-CLINE | X-AXIS |
| LONGPI | X-CLINE | Y-AXIS |
| THAGHTCHER | Z-CLIN | Z-associated closure |

Preserve spelling Z-CLIN as supplied, with earlier Z-CLINE retained in source history. Both FASTPI and statistical LONGPI use a common supine orientation for this comparison. The signed Z landmark remains -18% (model coordinate, not anatomy). Mapping specifies labels/association, not a signed rotation matrix. The proposed Z-axis association for THAGHTCHER is a design interpretation; its exact transform is not established. Do not silently swap raw X and Y values or infer handedness, sign, rotation order or viewing direction. A label swap alone has determinant -1 if interpreted as a coordinate permutation; an actual proper rotation needs an explicit sign or different transform. Keep model axes, viewing frame, displayed CLINE and rotation semantics distinct.

The pilot/yoke analogy illustrates the difference between a rotation axis and its observed movement. In conventional aircraft body coordinates, longitudinal X is roll, lateral Y pitch, vertical Z yaw; standard yoke controls pitch and roll, rudder pedals yaw. Reference: FAA Airplane Flying Handbook, chapter 3, figure 3-2, https://www.faa.gov/sites/faa.gov/files/regulations_policies/handbooks_manuals/aviation/airplane_handbook/04_afh_ch3.pdf . The project mapping does not redefine these conventions or authorize flight controls, physical flight engineering or real aircraft use.

## Qualification
R21 design only, no numerical kernel or native implementation changed. No new FASTPI calibration, LONGPI estimator qualification, numerical UZUMAKI, or actual client overflow correction claimed. Prior 59:41 spherical cap relation is conditional on the -18% landmark in ordinary Euclidean sphere geometry; the local CLINE mapping does not prove independent empirical agreement. Preserve R20 formation, all ten BASE identities and partner map, SLIPSLIDINGLONGA, HAZARD, GOLDENLOCK 68%, HAODA, LOT41–44, PR453, HYPERNION denominator, CRADLE 0/6 acceptance and existing constraints. Native MSVC/CTest NOT_TESTED; independent review, browser and memory qualification outstanding. RELEASE HOLD.
