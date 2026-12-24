<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# CRADLE R24: CROWN / CALCI XY / CALCU ZY / CROCODILE ALIGATOR
SPDX-License-Identifier: 0BSD
RELEASE HOLD. Initial verified PR454 HEAD 1306d2d6aefa5a3949d17376c89d83b79eaef453 (R23); branch milletstoned/application-r01, open draft unmerged. Parent PR metadata 2026-12-24T10:07:11+00:00 UTC ZULU, not execution time.

User clarification: CALCI is XY folding, CALCU is ZY folding. CROCODILE ALIGATOR may pair the common Ys to derive an XZ fold. Preserve the ordered labels XY and ZY; do not silently change ZY to YZ. Proposed exact implementation is a keyed common-axis join: (x,y) with (z,y) yields (x,z) plus retained y and both source records. It is not a generic geometric reflection or a projection invertible without retained y. A shared numeric Y alone is insufficient to prove point identity. Match same caller-supplied ZED frame/source/revision, view and point ID and exact rational Y value. Comparison normalizes copies, not raw sources; 2/4 and 1/2 agree numerically and remain distinct raw encodings. Source IDs are not authenticated physical correspondence. Nonfinite or malformed coordinates reject; unmatched or ambiguous records reject transactionally. Grid adapter handles equal-sized arrays of 1..64 points per call, unique key match, retains original right indices and left order; recovery preserves both original representations/orders. This is an explicit selected finite fixture profile, not a universal grid-size limitation or an established folding law. No additional witness votes; derived XZ is metadata, not a sixth inner role.

R23 CROWN and JUNGIAN ROOF untouched. All five VISTA view descriptors retain XY, ZY and derived XZ role, common ZED frame; mounting and rotating the display do not alter source axes or convert UNKNOWN to PASS. Existing FASTPI X-axis/Y-CLINE, LONGPI Y-axis/X-CLINE, THAGHTCHER Z-CLIN, JEWLAS local routing labels, historical CROCODILE/ALIGATOR TINYSTAR phases and older CALCI/CALCULA matrix algorithms preserved. No angle, axis of physical fold, sign/handedness or arbitrary grid transformation inferred. This CROWN is an exploratory C++20 composition, not a proof of all mathematics or a real body/authority.

| Artifact | Commit | Exact readback blob |
|---|---|---|
| shared/DONBASS_CROWN_FOLD_R24.hpp | a6038c12c9649c740b10adbb0909136d39d0fde6 | a7e784c53008a8c359947c55b4509c558539f735 |
| CRADLE_CROWN_FOLD_R24.cpp | 7c730d1fc381b38369a5e4c6d0dcc86b3e7d61c5 | e6df7476488668d0d86109e72ed34ef3efd8fbba |
| CMake append | 77049cec598633cf5669ee218c4e45b1dbbec586 | fb4bb624d5b582880de8fad8614edcffcbf3de60 |

Source readback exact; authored constexpr and runtime fixtures cover five view plane descriptors, unknown preservation, rotation/dismount, mismatched role, reordered two-point grid, rational-equivalent Y, signed X, conflicting Y, duplicate key, frame mismatch, infinite coordinate, corrupt XZ and repeated index. Native MSVC/CTest NOT_TESTED; no claim of actual rendering or independent verification. Intermediate PR HEAD read after header commit did not match expected; stopped and re-reconciled to a6038c12c9649c740b10adbb0909136d39d0fde6 before further mutation. PENCE, runtime aggregate 4 GiB and independent review outstanding. Run milletstoned_cradle_crown_fold_r24 and prior fixtures using approved offline native MSVC C++20 and pinned CMake/CTest 3.30.0. Preserve all R01–R23, HAZARD, GOLDENLOCK 68%, HAODA, LOT41–44, PR453, HYPERNION denominator and CRADLE 0/6 accepted. No alternate compiler or workflow. Root notice embedded; attribution append separate. RELEASE HOLD.
