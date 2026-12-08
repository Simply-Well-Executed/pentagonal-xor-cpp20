<!-- SPDX-License-Identifier: 0BSD -->
# GLONASS reverse 03: FABRICNOTFABRIC
User designation FABRICNOTFABRIC for the reversible JEWEL/LONGA transformation augmentation, December 8, 2026. Selected UI state: scale 797/1000, twist 448/1000, nine steps, forward, wireframe enabled, display rotation 33 degrees. UI is approximate visualization, not native execution.

## Contract
Reuse canonical GLONASS_RETURN_03 and ABBY from GLONASS_RETURN_04. Nine independently identified planar lanes retain source and transformed rational coordinates. A step is published only after every lane is admissible and its exact inverse reconstructs its input. Reject duplicate IDs and invalid domain. Capacity or unavailable inverse is INCOMPLETE, not rounded output. Conjunction begins TRUE; PASS is required separately. HISTORY retains original and last fully accepted state, requested and completed steps; it is not a full event log. A failed step does not publish partial geometry.

## Selected fixture
Nine synthetic lanes each begin at (1,0), distinct IDs. First forward output equals (797000/1000000,357056/1000000). Exact inverse restores source. Second forward step exceeds the existing reduced rational denominator limit of 1e9; nine-step traversal is explicitly INCOMPLETE/CAPACITY after one accepted step for this fixture. No automatic rounding or capacity expansion. The UI's nine distinct radial seeds are not these synthetic rational test inputs. Display rotation does not alter canonical coordinates.

## Qualification
Nine planar lanes are not a general nine-dimensional matrix, nor a direct mapping into PRIMEJEWEL's integer channels. That mapping, full game event rewind, arbitrary-precision backend, native MSVC/CTest, and independent rights review remain pending. Static assertions authored, not executed. No merge, deletion or main changes. Next reverse checkpoint 02.
