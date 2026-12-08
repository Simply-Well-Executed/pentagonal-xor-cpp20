<!-- SPDX-License-Identifier: 0BSD -->
# GLONASS reverse 02: MASKGASGASGAS
User designation MASKGASGASGAS for the game projectile engine normalization layer. This revision implements abstract game-coordinate descriptors only; no real-world ballistics, targeting, launch mechanics, trajectory solver or hardware control.
## Canonical contract
Reuse GLONASS_RETURN_01_02.hpp NORMALIZE and RESTORE. Nine independently identified channels retain their original integer values, baseline, positive scale and exact rational normalized coordinates. Explicit inverse reconstruction checks x=z*s+b. No rounding. Duplicate IDs and invalid domains fail; missing IDs are incomplete. The conjunction starts TRUE but a separate PASS and nine completed checks are required. No partial normalized output is published on failure. VERIFY checks a receipt against an independently supplied expected source. This is structural validation, not authenticated provenance.
## Preview custody
Observed UI state: raw=5, baseline=-8, scale=3, reverse=false, display rotation=180 degrees. Normalized value 13/3, exact reconstruction 5. The display rotation is metadata only. The synthetic nine-channel fixture repeats these values with distinct IDs, not nine measured quantities.
## Integration and qualification
The existing FABRICNOTFABRIC interface is included without modifying prior checkpoint formulas. Full game projectile lifecycle, movement, collisions, nine-channel semantic assignment, and native runtime integration are not implemented. Static_assert fixtures authored for exact reconstruction, tampering, invalid scale, duplicate and missing IDs; native MSVC and CTest not run. Transitive dependency policy and independent rights review pending. No main change, merge or deletion. Next reverse checkpoint 01.
