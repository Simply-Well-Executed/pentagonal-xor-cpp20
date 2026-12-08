<!-- SPDX-License-Identifier: 0BSD -->
# GLONASS reverse 07: SOUNDBOX
Provenance: December 8, 2026 reverse traversal 11→10→09→08→07. User designation SOUNDBOX for NORTHSTAR × BOOLEANSTAR × RELENTLESS. Project-specific terminology, not a claim that SOUNDBOX is a standard Hollywood cinematography term.

SOUNDBOX composes a frame plan from a RELENTLESS world snapshot, camera center and bounded integer yaw/pitch, frame ID and visibility selections. It retains source state independently of render visibility. Five BOOLEANSTAR points check sky descriptor, environment custody, scene descriptor, actor/camera bounds and frame-plan prerequisites. This is separate from the forward checkpoint 07 covariance witness. PASS means descriptor preflight only; actual terrain mesh, projection, clipping, depth, output and GPU execution remain unqualified.

Draw-plan order: hollow celestial background, MOLD, ACTOR, optional stationary reference ORB, optional debug witnesses. Reference visibility requires both sky debug permission and layer selection. Hollow sky is mandatory for a qualified SOUNDBOX plan; hiding it in the exploratory UI is not a qualified production plan. Hiding other layers retains their underlying source state. No audio recording or audio processing implemented.

User preview selection: yaw 11 degrees, pitch 22 degrees, game time 23:30 (1410 minutes), all five layers visible. Exact sky phase 1410/4 = 352.5 degrees. This is a recorded configuration, not a measured camera or real-world time.

STD-free C++20 header shared/GLONASS_REVERSE_07.hpp contains static_assert fixtures for all layers, normal layers, hidden layers, invalid IDs, camera bounds, invalid sky phase and source retention. Native MSVC and CTest not executed. Independent rights review pending. No merge, deletion or change to main. Next reverse checkpoint 06.
