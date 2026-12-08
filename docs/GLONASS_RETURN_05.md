<!-- SPDX-License-Identifier: 0BSD -->
# GLONASS return checkpoint 05 — SINTOSATO
Provenance: December 8, 2026 conversation. User corrected PENTADECA as the intended composition: SINTOSATO is UZUMAKI + UZUMAKI, not multiplication into a fifteen-arm spiral. PENTADECA is retained as a historical alternative, not the current SINTOSATO definition. Predecessors: GLONASS_RETURN_03.md and GLONASS_RETURN_04.md.

## CANON / METHOD
Represent SINTOSATO as the direct sum of two independent local coordinate states, each with its own immutable source ID, origin, seed, ABBY coefficients, arm-count metadata and lap. The example uses five and three arms respectively. Equal coordinates, coincident origins or shared display space do not establish identity equality. Duplicate source IDs are rejected in this pair.
For each track j, apply Z'[j]=a[j](1+i*b[j])Z[j] in its own local coordinate frame. World coordinate = origin + local coordinate. Neither track is required to share the other's coefficients, handedness, lap, origin or seed. Forward and inverse operations are independently callable; a failure in one track must not mutate the other. A reverse operation at lap zero is rejected. A capacity failure does not erase or advance the last valid state.
No claim of biological anatomy, spiritual mechanism or actual kinship. Parent/child language in the source is a creative metaphor; connection does not imply ownership or required participation.

## LAB / acceptance
shared/GLONASS_RETURN_05.hpp reuses checkpoint 04 ABBY and checkpoint 03 checked rational arithmetic. Compile-time fixtures cover distinct source IDs, independent progression, inverse round-trip, exact origin translation, duplicate rejection and isolated capacity failure. Arm counts are metadata, not generated exact multi-arm seed coordinates. Current witnesses are retained; complete history/append-only event storage remains a caller requirement, not implemented here. Source IDs are caller-assigned, not authenticated globally. PASS means arithmetic operation accepted, not independent empirical validation. Native MSVC C++20 and CTest not run. No renderer or arbitrary precision claim.
0BSD declaration; independent rights review pending. No merge or main change. Next checkpoint 06 BUNTUNTING not commenced.
