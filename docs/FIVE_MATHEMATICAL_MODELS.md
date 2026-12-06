<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# Five mathematical models

EXPLORATORY; native NOT_TESTED; release HOLD. Stacked on PR #394 at 8da596dfbf19c3c1ae3aea815fb028b474397ba4 to preserve dependencies. Review the parent before retargeting to main.

Implementation: [five_mathematical_models.hpp](../shared/five_mathematical_models.hpp).

| Order | Model | Mathematical contract | Boundary |
|---|---|---|---|
| 01 WINKLE | Beta-Bernoulli | posterior mean (alpha+s)/(alpha+beta+s+f) | fixed mechanism; no retry or storage authority |
| 02 FOLIMID | Interval arithmetic | displacement and duration intervals | independent observations; stiffness and modulus UNKNOWN |
| 03 DEKTANA | Finite-set partition | disjoint PASS, FAIL, HOLD; union all domains | conflict subset HOLD; no score overrides failed or missing evidence |
| 04 LANDAU | Discrete spectral indices | n1=nr+max(0,-sign(qB)*ml); coefficients (2n+1)/2 | spinless confined model; no tissue quantization |
| 05 SCAFFOLD | Directed acyclic graph | transitive prerequisite closure minus demonstrated set | prerequisite readiness only, not mastery or consent |

## Source boundary

User-supplied Landau exercise (Griffiths P.4.43, equations 8.1–8.5) and handwritten derivation (recurrence and final equations 96–97): symbolic coefficients independently derived; signed field convention generalized. For K=0 in 3D the axial motion is free, not a zero-energy oscillator; this adapter deliberately excludes that case. The supplied recovery-paper excerpt Figure 3 and equations 2–5 support the fixed-mechanism beta posterior and adaptive mechanism distinction. Bibliographic identity of the recovery paper not supplied; no author/title inferred. No images, article prose or third-party code imported.

The interval, set-partition and graph adapters are original computational extensions of existing repository contracts, not claims made by the supplied papers. F01–F09 are retained in the parent FOLIMID registry; no additional clinical calibration. WINKLE reads existing custody state without replacing LAND/RETAIN. Changed mechanism requires distinct prior/history; previous history remains caller-owned. No attempt-count policy derived from probability. No hardware actuation.

Source assertions cover posterior exact arithmetic, mechanism mismatch, invalid priors, retry authority false, duration bounds and layer mismatch, unknown elasticity, DEKTANA incomplete partition, both magnetic orientations and invalid confinement, and prerequisite readiness. These are source assertions, not executed native tests. No new dependencies or workflows. Reviewers must verify input identities and source evidence; no authenticated provenance claim. Native MSVC and independent qualification remain HOLD.
