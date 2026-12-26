<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
SPDX-License-Identifier: 0BSD

# FLOMOTION R02 | TALON R15 | finite increment and motion custody
RELEASE HOLD. Parent PR #458, 999747b2a56405764558e9d95e6ba65c9b33dee7, open draft. PR #454 already merged; no mutation of main or its historical branch. Additive successor to FLOMOTION_PROJECT_V01, same six local lots; no new global lot number, accepted 0/6.

## Source and scope
User-supplied photograph Haa1uOJaUAAL8D6(7).webp, SHA-256 720c26267718af0e5c7497c3b7817fc6a89aab4ba6c6756f1d7419619ce0a896, 2048x1536. Visible Japanese textbook p.31, Example 2.4, Fig.2.3, equations (2.9)-(2.13): total increment vs total differential; for f(x,y)=xy, first-order total differential is y dx+x dy and the exact finite difference includes dx dy. General multivariable differential is a first-order linearization, not generally the exact finite increment. Source title/author and hidden passage not established. Image is referenced by digest, not copied into repo. New cube/temporal rules are author-selected engineering extrapolations, not claims in the photograph.

## Exact witnesses
- Product: x,y and new coordinates signed integer lattice [-1000000,1000000]. Retain before, after, delta, individual x/y terms, mixed term and linear approximation. Exact identity Delta f = y Delta x + x Delta y + Delta x Delta y. E.g. 6x4 -> 8x3: before=24, after=24, first-order=2, mixed=-2, actual delta=0; geometry occupancy change=12 in the aligned example. Do not substitute zero net scalar change for no movement.
- Cube: bounded 2x2 spatial stencil at two observed frames; bit 0=X, bit 1=Y, bit 2=T. Stable camera, same source/protocol/unit/size and strictly increasing ticks; all eight cells explicitly observed. Preserve two source keys, anchor, tick gap and eight full resolved tuples. Boolean-lattice finite differences retain base, 3 first-order, 3 pair and 1 triple terms. Every corner reconstructs from subset terms. These are exact discrete differences, not derivatives or a Taylor approximation for an arbitrary smooth field. The diagonal change is the sum of all nonempty terms. Owner changes are explicitly counted, not forbidden for an Eulerian image-coordinate witness. No material tracking or proof of a continuous field. Missing observation or camera mismatch yields HOLD; malformed geometry/scope/time yields REJECTED. Output untouched on either.
- Example corners mask 0..7: 10,12,13,19,15,20,21,35. Terms mask 0..7: 10,2,3,4,5,3,3,5. First degree=10, mixed degrees=15, diagonal delta=25. Interaction survives even when other effects cancel.
- Track: 2..16 frames, fixed image coordinate, stable camera and observed owner, unique frame IDs, strict tick order, same source/protocol/unit/shape, elapsed <=1000000 logical ticks. A user/caller must select PIECEWISE_LINEAR; UNSPECIFIED gives HOLD. Track retains source keys and samples. Exact unweighted sample average differs from the modeled time average: sum(dt*(v0+v1))/(2*elapsed), with explicit interpolation. For ticks 0,2,6 and intensities 10,15,35: sample average=60/3=20; modeled integral=250/2=125 intensity*tick; modeled time average=250/12=125/6; endpoint rate=25/6 intensity/tick. No measured continuous trajectory, acceleration, material motion, population inference or missing-value fill. An owner match is not proof of material tracking; even a fixed output does not establish inactivity. Tick not seconds or UTC duration.
- XY fold stages the original R01 four-ligand report and new cube in an additive report. PiPiPi map and remainder, ANOVO scope, Z-CLINE evidence, SHRUG actions and PURE OCTANE counts retained. No change to prior layout, wire formats, published cache, render or R14 fixtures. R02 strict stencil HOLD does not invalidate R01 descriptive observations. XX receives read-only candidate geometry and differential reports; no world-to-screen binding or publication, acceptance=false. No real BIOFIZZ organism/physiology, MPEG or renderer integration, causal biology, or measured OCTANE performance.

## Lots and qualification
FLO.01: R01 mapping unchanged; R02 exact scalar and cube reconstruction candidate.
FLO.02: R02 finite interaction and explicitly modeled temporal weighting; no variance promotion or adaptive renderer reuse.
FLO.03: R02 full corner/sample custody and scope checks; actual Z-CLIP binding still pending.
FLO.04: R01 action counts carried forward; no performance estimate.
FLO.05: R02 read-only XX geometry/product reconciliation; qualified receiving path still blocked.
FLO.06: separate R15 native AMD64 MSVC object collector. R14 sources and qualification frozen. No new lot, accepted 0/6.

Authoring arithmetic (separate JS integer model): 6561 signed small-domain product cases and 256 binary cubes checked; explicit independent transform/formula comparison and temporal arithmetic example. These are not C++ execution and not an independent human reviewer. C++ constexpr fixtures authored: finite cancellation, extrema, invalid domain, 256 binary cube cases, camera/missing/owner/stale rejection or HOLD, unequal-time track, repeated ID and span guards, XY and XX. No native compilation, link, runtime, CTest, aggregate 4 GiB admission, ABI/stack/CRT closure, real scene integration, independent PENCE or release approval. Input pointers must denote stable, correctly sized and non-overlapping caller-owned objects; no runtime memory safety certification. Native only, no standard headers, POSIX or network in model. Preserve all historic gates.
