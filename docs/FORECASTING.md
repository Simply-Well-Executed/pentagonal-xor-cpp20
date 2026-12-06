<!-- SPDX-License-Identifier: 0BSD -->
# FORECASTING / CENTRIX / UZUMAKI

EXPLORATORY / LAB, user proposal 2026-12-05. Source: user-supplied
25-style Japanese outfit chart and generated 42-style star chart. No source
images are copied into the repository. The generated image was a creative
illustration, not output from a numerical fitting algorithm; its 17 additions
are hypotheses, not established fashion categories.

Replace stigmatizing labels with garment-only aesthetic axes: understated
to expressive, soft to structured. Coordinates are authored features,
not measured facts, chronological maturity, sexuality, or personal value.
The sample X=(-6,-3), Y=(4,4) are illustrative fixtures, not coordinates
extracted from the original image. 25 is not a universal endpoint of adulthood.

## Algorithm

For each dimension store the midpoint numerator X+Y with denominator 2.
Observed coordinates are projected as 2*X and 2*Y on the same half-unit
lattice. No floating point or discarded fractional coordinate.
For a positive integer spacing s, inspect center followed by eight neighbors
in a discrete square spiral: E, NE, N, NW, W, SW, S, SE. This is an original
bounded search, not the existing Archimedean tangent UZUMAKI model.
Associate each trace position with one existing ARTISM::PYRAMID eye in
row-major order. The eye name is a trace label, not a simulated visual organ.

Reject out-of-domain points, occupied coordinates and the two source points.
Minimize squared distance from midpoint; ties retain earlier spiral order.
No eligible candidate means HOLD (valid=false). Keep the ordered source
records, candidate identity, all nine scored traces, and selection.
Same display scale does not imply equal evidence status: render observed
and forecast with the same prominence and clearly distinct provenance markers.
No inferred candidate can become observed by this function.

Example: X=(-6,-3), Y=(4,4), CENTRIX=(-1,1/2). If center occupied and
spacing=2, first admissible nearest neighbor is (1,1/2). Centrix #42 is an
illustrative styling hypothesis, not statistical prediction or proof that
exactly 42 styles exist. A five-style collage may be a creative design
constraint; no physical balance or universal clothing rule is inferred.

Domain +/-1000 units, spacing 1..100, occupancy count <=42. Intermediates
fit signed int: midpoint numerator +/-2000, offsets +/-200, squared distance
<=80000. Preserve original records; no external code, standard headers,
network access or runtime dependencies. Native MSVC/CTest NOT_TESTED.
