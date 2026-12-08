<!-- SPDX-License-Identifier: 0BSD -->
# GLONASS return checkpoint 03 — DAVINCI × UZUMAKI
Source: December 8, 2026 conversational return traversal. Predecessors: GLONASS_RETURN_01_02.md and shared/GLONASS_RETURN_01_02.hpp. Distinct from SILVERTHREAD gate 03.

## METHOD
User constraint: construct UZUMAKI from y=mx+b without premature scalarization. A single fixed affine line cannot spiral; use ordered segments with distinct slopes and intercepts. Proposed coupled linear recurrence:
x[n+1]=a*x[n]-a*b*y[n]; y[n+1]=a*b*x[n]+a*y[n].
Both signed coordinates remain authoritative. Segment slope m=(y1-y0)/(x1-x0), intercept y0-m*x0 when x1 differs from x0. Vertical segments use implicit line L*x+M*y+K=0. The homogeneous cross product in the header preserves both endpoints and all line coefficients. A coincident pair has no unique line and is rejected.
Contraction requires a²(1+b²)<1, equality gives constant radius, greater gives expansion. This scalar diagnostic does not replace the coordinate pair. For a=0.97,b=0.23, squared radial retention=0.99067361; radial retention about 99.53%, not a temperature or percentile. For a=0.92,b=0.23, starting (1,0), the first point is (2300/2500,529/2500). Reverse uses the matrix inverse; negating b alone does not invert the transformation.
The earlier 0.386000 checkpoint is a user-selected normalized display timeline, not measured wall time or proof of a computational error. Mapping t to a discrete segment uses floor(t*N); retain t, N and source configuration. No trigonometry or continuous spiral is necessary for the piecewise-linear construction. Rendering may round pixels but must not mutate the canonical rational coordinates.

## LAB / acceptance
Header shared/GLONASS_RETURN_03.hpp retains bounded rational homogeneous coordinates, exact radial regime classification, implicit segments, forward and reverse step and compile-time fixtures. Numerator and denominator capacity is finite; a long traversal can exhaust it and must stop rather than silently round. Original coordinates and ordered segment provenance remain the caller's custody responsibility. No arbitrary-precision arithmetic, full trajectory storage, graphical renderer or benchmarking is claimed. Golden-ratio logarithmic spiral is a separate continuous model; this recurrence is not necessarily golden. ABBY optimization belongs to checkpoint 04 and is not commenced here.
Native MSVC C++20 and CTest not run. 0BSD declaration; independent rights review pending. No merge, deletion or changes to main authorized. No physical or biological interpretation claimed.
