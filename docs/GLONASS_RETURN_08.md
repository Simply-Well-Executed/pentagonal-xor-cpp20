<!-- SPDX-License-Identifier: 0BSD -->
# GLONASS return checkpoint 08: APEXJEWEL × LONGAPLEX
Provenance: December 8, 2026 return traversal and user designation of NORTHSTAR as a video game renderer, with JIGGER and ACTOR named PLAYER. Predecessor GLONASS_RETURN_07.md. Distinct from SILVERTHREAD gate 08.

## METHOD
INSIDEOUT is an explicitly selected reflection in the horizontal plane z=h, not arbitrary inversion, mesh inside-out winding correction or topology surgery. X'=X, Y'=Y, Z'=2h-Z. Reflect twice about the same plane to recover the source. A focal origin transforms as a point; a direction transforms as (dx,dy,-dz). Angle metadata is retained, not silently interpreted as a recomputed world angle. Reflect all base vertices and apex. LONGAPLEX retains immutable source and derived geometry; SWAP switches YIN/YANG without mutating either. Reject out-of-domain points without clipping or rounding. Recompute BOOLEANSTAR for reflected observations; no validation flags are inherited by the geometry fold.

## Covariance
With R=diag(1,1,-1), covariance transforms as R Sigma R^T. The XZ, YZ, ZX and ZY entries change sign; all other entries and both denominators are preserved. VERIFY recomputes all three numerator matrices from original and reflected raw observations and checks the predicted transformation cell by cell. The three-point synthetic NORTHSTAR fixture changes rows (6,12,-6),(12,24,-12),(-6,-12,6) into (6,12,6),(12,24,12),(6,12,6). Translation of the reflection plane cancels from pairwise differences. This is classical covariance, not quantum physics.

## NORTHSTAR video game renderer
NORTHSTAR retains its established name and receives the user-designated intended application: video game renderer. DAVINCI supplies geometry; ABBY organizes arithmetic; NORTHSTAR supplies spatial geometry/validation; DANCE and DANCING describe independent and shared movement. JIGGER is bounded signed XYZ input; ACTOR retains POSITION and PREVIOUS; PLAYER is the named actor. MOVE accepts only active input and active actor, bounds-checks before committing new coordinates, and leaves state intact on rejection. Actor independence is initialized true. This is a game-state primitive, not a completed renderer. Projection, mesh winding/normal correction, clipping, rasterization, depth, frame delivery, device input mapping and accessibility UI remain separate implementation work.

## Qualification
shared/GLONASS_RETURN_08.hpp includes STD-free bounded integer reflection, immutable source/derived LONGAPLEX views, covariance recomputation, actor input and compile-time fixtures. Native MSVC and CTest not run; independent rights review pending. No exact angular JIG, arbitrary precision, full game loop or production renderer claimed. THISISMEJEWEL, THISAINTMELONGA, KEEPINGITREEL and spatial LONGHAND remain separate pending drafts. No merge, deletion or main change. Next checkpoint 09 LADDERDI × SCENE not commenced.
