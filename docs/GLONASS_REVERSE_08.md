<!-- SPDX-License-Identifier: 0BSD -->
# GLONASS reverse 08: RELENTLESS
Provenance: reverse traversal 11 → 10 → 09 → 08, December 8, 2026. User named the double ORB SKYBOX RELENTLESS. AEREATH is an environment molded rather than sculpted. The skybox is a distant painted or parameterized celestial backdrop, not simulation of the universe.

## Architecture
MOLD remains local playable environment. Every valid RELENTLESS world wraps a valid AEREATH world with a SKYBOX. REFERENCE and HOLLOW are independent conceptual ORB descriptors sharing a mesh identifier: the stationary reference is ordinarily hidden, the hollow inward-facing ORB is visible. Neither participates in collision. The camera-relative frame descriptor centers the sky on the camera to support distant-background rendering without translational parallax. Rotation is a separate sky presentation state; terrain and PLAYER do not rotate with it. TICK takes absolute elapsed game minutes, not a delta. REMOLD changes environment parameters without changing sky phase or actor coordinates. Original LONGAPLEX reflection remains separate and unmodified.

## Exact phase
For elapsed game minutes t, m=t mod 1440, hollow phase=m/4 degrees; reference phase=0. No integer division of the phase numerator, no truncation of quarter-degree positions. One full game day wraps to zero. The selected illustrative daylight envelope rises linearly from zero at 06:00 to full at 12:00 and falls to zero at 18:00. This is an artistic game convention, not astronomical prediction. Observed interactive preview selection 09:30, 47-degree MOLD viewing tilt, reference visible: phase 570/4 = 142.5 degrees. Tilt is preview metadata only and not implemented here.

## Qualification
shared/GLONASS_REVERSE_08.hpp supplies STD-free C++20 descriptors, exact rational phase, camera-relative frame contract, wrap/tick/remold operations and compile-time fixtures. Shared mesh ID is not proof of GPU allocation; actual mesh generation, inward winding, texture sampling, sky rotation axis, shader, camera projection, depth and render passes remain pending. The original 9D globe from the election visualization was not recovered; current conceptual sphere is not a verified reuse of that implementation. Native MSVC and CTest not run. Independent rights review pending. No merge, deletion or changes to main. Next reverse stop 07.
