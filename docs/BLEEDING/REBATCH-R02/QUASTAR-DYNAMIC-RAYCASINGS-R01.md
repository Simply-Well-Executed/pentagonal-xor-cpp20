<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# DYNAMIC RAYCASINGS R01 | STARSONLYFLY | MATH × BIOFIZZ × ENGINE23D

Entry PR #703 HEAD 625475570f42678658bb89ea88d1a4cdb7d96ed7. User explicitly requests sunlight beams on growing plants and all three layers. ENGINE23D interpreted as existing native ENGINE2D3D and SLING town presentation, not a new separate engine. Additive sources; R37, STARSONLYFLY R01, prior experiments, historical growth rules unchanged. Source authority: ENGINE2D3D 10f19741fcde9eb393d46f5a7b48352c9be25969; LIGAR ba600e490056e4de4b5243c0d79ee58c7037c08c; BONVOYAGE 42edc382785995e4cca209c11041abdbcb75b641; PRINE PROMIBARB a8d34c4234be04263aaa2a5c8219dd4891ff8c03; CRYPTOSTAR 522e361b00dbb83df109cabea1f3e0f7514116d4; MATH SOUND 5b78ddf2ea93f78d4b49709397a324059cc7c8da; R37 f13f59d30fb1e304bbdc9dfc69ccd2ed8e326908.

| Artifact | Actual blob |
|---|---|
| shared/BIOFIZZ_MATH_DYNAMIC_RAYCASINGS_R01.hpp | 0b569ca71a09aad8f6bd162fb83cdca17fc7a433 |
| shared/BIOFIZZ_DYNAMIC_RAYCASINGS_R01.hpp | 4ddae4a68f0261d1f7df29e6cfdc7d33c00f9437 |
| shared/BIOFIZZ_ENGINE2D3D_SUNLIGHT_R01.hpp | 568175efef537fa5be08caaa57489db84e4d0ae3 |
| labs/MILLETSTONED/CRADLE_TOWN_ENGINE2D3D_R38.xhtml | 670a9646947e974e7e9a160c80d8f316276ad2d4 |
| tests/BIOFIZZ_DYNAMIC_RAYCASINGS_R01_test.cpp | f72f8a10627942097c7d66a99a31d2c5aa2d5c25 |

## MATH and BIOFIZZ
PRINE exact trial division within 2..61 inclusive, existing signed associates independently checked by PROMIBARB. Next-prime search bounded, no secret generation or cryptographic RNG. CRYPTOSTAR public modular multiplication independently checks direct schedule; SHADOW = p-1-r. User-selected UI p=7, stride=5, count=5; author chose start=0. Direct 0,5,3,1,6; SHADOW 6,1,3,5,0. Five unique samples not ten; deduplicate using 64-bit residue mask, retain paired schedule. Full-cycle permutation because nonzero stride is coprime to prime. Not a proof of unbiased estimator; fixed sampled 1D area-light proxy. Signed DOBE reflection retains separate direct and conjugate vectors and magnitude, not physical optical bounce.
Closed AABB segment slab test exact rational, no floating point in new native math. Inclusive boundary/tangent block, including endpoints; self target plant excluded. Source/target coords in [-4096,4096], positive denominators <=8192, numerator abs<=8192; comparisons <=67108864. p<=61 so stride/index product <=3600; residue shift <=60, sun offset <=960, validate actual light point. Max 40 unique blockers, source IDs distinct and nonzero; first_blocker is first in supplied array, NOT nearest intersection. Per-ray visibility retained, blocked+visible=unique count. Exact ratio visible/unique count, no radiometric units, color mapping, stochastic noise guarantee or measured acceleration.

## Native ENGINE23D
Call existing LIGAR DEFAULT_GROVE to retrieve six growing plant meshes; bounding boxes derived from actual parts/anchors, checked against ENGINE2D3D valid_box and new closed proxy domain. Crown target is integer midpoint of top box face (truncation toward zero, selected geometry proxy), not necessarily a physical leaf. Other five plants and up to 32 caller-supplied building proxies block sample segments. Six plant identities and original elapsed growth fraction retained. Up to 366 rays/frame, each with <=37 blockers in this adapter. No modification to existing growth clock, ORCHARD_PHASERS, mesh, renderer, or production registration. Native view adapter produces light witnesses; raster integration pending.

## R38 display lab
Additive successor to existing offline XHTML R37 town; retains town layout, stage controls, construction phases, 2D/3D, historical guard and flag. Separate display-only script follows existing browser lab convention; no new native JavaScript dependency, external assets or networking. Adds Plant seeds, Grow plants, Move sun (three positions), Sunbeams on/off. Uses same p7/stride5/count5 sequence, closed integer-millitick box proxy for current plants and constructed buildings, visible world-space beams projected as SVG overlay after raster; historical sun HUD retained. Tree crown tint indicates full/partial/zero direct sample coverage; flower beams included, flower color unchanged. Overlay is not depth-tested volumetric lighting; no native binary connection or physical reflections, soft shadow integrator, calibrated solar irradiance, photosynthesis or light-driven change of growth rate. Existing growth stages unchanged. Browser self-check adds sample and blocked/miss anchors to original 800-view traversal; not executed. Preview remains separately authored from native six-plant geometry.

## Evidence and limits
Author-side independent combinatorial enumeration: 19976 full-period p/stride/start configurations, all permutations. Native fixture authors same traversal, 60 next-prime queries, selected five unique mask 107, invalid prime and stride retention, blocked/tangent/miss/outside segment, reflection and signed minimum rejection, clear/full/partial rays, duplicate source rejection, 31 growth ages 0..30 seconds, invalid femtosecond retention. No native MSVC execution, browser rendering/800-view execution, CTest integration, dependency/CRE/STD/CRT/POSIX/ISA qualification, stack/page/aggregate 4 GiB accounting, accessibility verification or independent PENCE/POSH. Source additions only; no external libraries. User authorizes additive work, not release; chosen box proxy, sun placement, finite domain, crown tint and stage coupling are author decisions. No measured soft-shadow performance, no perfect continuous lighting, no actual RSA key generation. RELEASE HOLD. Chosen, never assumed.
