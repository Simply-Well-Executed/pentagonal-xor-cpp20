<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# BIOFIZZ ENGINE2D3D R01 | COOKING11 × CENTROMERE | TALON R13
SPDX-License-Identifier: 0BSD

RELEASE HOLD. User authorizes a more sophisticated 2D3D engine based on the total differential and exact finite increment discovery. Starting PR #458 HEAD 0b989f465ca4213bfac279ea21712a772d7bd761, open draft unmerged, chester-cheeto/pentagonal-xand-r01. Additive candidate; no frozen experiment or historical format changes.

## Source and scope
User photograph: Japanese text page 31 example 2.4, Fig 2.3 and equation (2.13), total differential versus total increment. The identifiable product example is xy. The xyz and five-factor models below are mathematical extensions authored here, not a transcription or a claim that the image contains them. Source review: labs/MILLETSTONED/CRADLE_TOWN_ENGINE2D3D_R37.xhtml blob f13f59d30fb1e304bbdc9dfc69ccd2ed8e326908 and CRADLE_CHECKPOINT_R37.md blob 235eafb85441dcc432b4b2daf89fac8feabeb436. R37 has a 60x44 town, 12 residential 8x8 parcels, 27 footprints, one-cell parcel setback and separate construction/growth state; X FLATS, Y HOUSES, Z MANSIONS. Orthographic software rasterizer uses per-fragment depth tests and deterministic equal-depth color tie; it is not a native renderer. Preserve T/TT route labels and CALCI Y/XZ guard; this new algebraic permutation domain does not authorize guarded display routes. No changes to R37 XHTML/renderer, its 2640-cell classification or historical fixture results. The new header is a native computational substrate for a future adapter, not yet connected to the town UI.

## Mathematical contract
For positive integral factors a_i and b_i, let d_i=b_i-a_i. The subset term for mask M is the product of d_i at selected bits and a_i at unselected bits. Sum all nonzero masks to obtain prod(b)-prod(a) exactly. Group by popcount to retain interaction order (mask 0 is original). Dimensions 2,3,5 only; five factors are not assumed five spatial dimensions or byte lanes. At most 32 terms including original. Each input factor lies in 1..1024, differences in -1023..1023, each product bounded by 2^50 and absolute sum of up to 32 terms by 2^55, within signed 64-bit. No rounding, no floating point, no general nonlinear differential exactness.

Fast path evaluates two products, 2(n-1) mathematical multiplications if initialized from first factor; current literal loop performs 2n multiplications including initial 1. Audit path retains all subset terms, order-specific one-coordinate-at-a-time increments and stage values. Each step uses current other factors. Direct endpoint products, degree sums and sequential final values must reconcile before publication. Route externally retained; same final value does not erase intermediate provenance. No actual concurrent scheduler or new CENTROMERE grant authority. Fast path not a substitute for audit when route witnesses are required. Counterpoint: direct difference may be cheap but does not identify contributing interactions; cancellation does not imply no changed geometry. No measured speedup or power reduction.

| Case | Original | Final | Exact increment | Nonzero-mask degree sums (1 onward) |
|---|---:|---:|---:|---|
| 2 factors (9,6) -> (11,9) |54|99|45|39,6|
| 3 factors (9,6,4) -> (11,9,5) |216|495|279|210,63,6|
| 5 factors (9,6,4,2,3) -> (11,9,5,3,2) |1296|2970|1674|1476,372,-111,-57,-6|

Five-factor negative interactions are legitimate signed terms, not missing evidence. Authored constexpr fixtures: examples, invalid dimension factors/order, extreme shrink 1024^5 -> 1, all 120 five-factor permutations of this mixed-change witness (24 per first axis, bounded separate evaluation), geometry overlap, translation, vertical separation, touching and conflicting footprints, invalid extent and neighbor count. Separate BigInt arithmetic model executed in authoring environment for 2+6+120=128 permutations of those examples; used endpoint-product subtraction per stage, not C++ execution. Explicit 3D lattice cell enumeration verified resize and translation overlap/symmetric difference values. Not independent external review or exhaustive domain testing. No JS product dependency added.

## Engine geometry
Integer half-open boxes [origin,origin+extent), coordinates within +/-1000000 inclusive boundaries and extents 1..1024. XY footprint and XYZ volume use per-axis declared lattice units, not implicit physical units. R37 game heights .33/.48/.65 could be represented as 33/48/65 hundredths of the relevant model height unit; X/Y use plan cells. This scale is an author-selected example, not a completed renderer transform; do not equate cell area × height tick with SI cubic meters.

- Geometry returns old/new footprint and volume, net changes, exact intersection and symmetric difference counts, plus conservative endpoint hull bounds for dirty-region invalidation.
- Touching faces have zero overlap. Same-size translation can have zero net volume change but nonzero changed occupancy. Hull is an endpoint envelope, not swept collision proof, and does not determine screen-space occlusion.
- Parcel edit checks both endpoint boxes inside 8x8 parcel with one-cell setback and against up to 26 caller-supplied other footprints (excluding edited object); any XY overlap HOLD even if vertically separate. Does not validate full world grid, roads, parks, ownership, concurrent edits or full construction zoning. Stable complete neighbor snapshot is caller obligation. HOLD/REJECTED never publishes output. Actual pixel dirty bounds require camera projection, near/far handling, and renderer validation. Never replace Z-CLIP with object sort or volume comparison.
- Example local box 2x2x33 to 4x6x48 at same origin: footprint 4->24, volume 132->1152; shared volume132, changed volume1020. Same-size 1-cell X translation has shared volume66 and changed volume132. Values are lattice measures.

## Qualification
New shared/BIOFIZZ_ENGINE2D3D_R01.hpp, labs/MILLETSTONED/NUTMEG_TALON_R13_CORE.cpp and R13 collector. Zero standard headers, native AMD64 MSVC only, fixed arrays and typed caller-owned output; no stable serialization ABI, no real game loop, no physical simulation. Four C exports for direct delta, audit, geometry and parcel. R13 stages two active source files plus two pinned R37 references and checks pinned cl/dumpbin hashes. Object-only modular/monolith comparison, /GS /WX /X, finite constexpr budget. No native compile/link/run, timing, browser execution, aggregate memory admission, CTest or independent PENCE evidence. Existing TALON/CROWN/OSI/KITCHEN formats unchanged. No new workflows/network/CMake changes. Accessibility: backend data is numeric; eventual UI must expose keyboard controls and text values independent of color, preserve route label and Z-CLIP semantics. No visual preview claimed. User authorized draft work, not release. Full root 0BSD notice retained in new sources; attribution reconciled separately. RELEASE HOLD.

Next implementation gate: qualify native R13 then bridge native geometry to R37 render inputs via explicit integer-to-world conversion and immutable plan snapshot, compare 2D cell accounting and 3D depth output to frozen R37; benchmark fast/audit separately with equivalent outputs and all guard cases. No automatic progression on failed evidence.
