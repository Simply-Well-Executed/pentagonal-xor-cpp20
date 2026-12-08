<!-- SPDX-License-Identifier: 0BSD -->
# GLONASS return checkpoint 04 — ABBY ORGANIZER
Provenance: December 8, 2026 conversation; user corrected optimizer to organizer. Earlier wording retained as historical terminology, not the current designation. Predecessor: GLONASS_RETURN_03.md.

## Exact organization
Given Z=x+iy, Z'=a(1+ib)Z. Expansion yields x'=ax-aby and y'=abx+ay. For rational source a=A0/d, b=B0/d, precompute A=A0*d, AB=A0*B0, D=d*d. Apply to homogeneous point (x,y,q) as (A*x-AB*y, AB*x+A*y, D*q), then canonicalize with the existing bounded arithmetic. Preserve both axes, signed cross-terms, source coefficients and capacity failure. Reverse delegates to the original inverse, not merely sign reversal of b. No new scalar magnitude authority.
The earlier real-coordinate operation count (six multiplications versus four with a*b precomputed, excluding setup) is a source-expression count only. The rational implementation also multiplies the denominator and canonicalizes; it is not a measured speedup. Closed form Z[n]=(a(1+ib))^n Z[0] permits exponentiation by squaring for random access in principle, not implemented here; full trajectory still needs all points.
Selected display configuration a=0.99,b=0.23 is expanding: squared radial retention 1.03194729. It is an artistic configuration, not a physical measurement.

## Research context
Related published methods: Higham, Stability of a Method for Multiplying Complex Matrices with Three Real Matrix Multiplications, SIAM Journal on Matrix Analysis and Applications, 1992, doi:10.1137/0613043; Transformation of polynomial evaluation to a pipeline via Horner's rule, Science of Computer Programming, doi lookup via https://www.sciencedirect.com/science/article/pii/0167642394000124; On Minimizing the Number of Multiplications Necessary for Matrix Multiplication, SIAM Journal on Applied Mathematics, doi:10.1137/0120004. These support the relevance of algebraic reorganization and operation-count/stability analysis, not a claim that ORGANIZER is a universal technical name or that these algorithms are implemented here. Abstract-level review only; no copied source code.

## Qualification
shared/GLONASS_RETURN_04.hpp uses immutable checked precomputed coefficients, original STEP equivalence fixtures, reverse fixture, signed coordinates, expansion case, invalid input and capacity rejection. Finite exact capacity inherited from 03. Native MSVC C++20 and CTest not run; no benchmark, production renderer or arbitrary precision claim. Independent rights review pending. No merge or main change. Next checkpoint 05 SINTOSATO not commenced.
