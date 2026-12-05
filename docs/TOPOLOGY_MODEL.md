<!-- SPDX-License-Identifier: 0BSD -->
# TOPOLOGY MODEL / QUADITIONARY / FIELDING

EXPLORATORY / METHOD, 2026-12-05. Research question: does scientific literature call discrete search spacing "Fielding", and how should spacing be represented? Google Scholar query for the primary paper was attempted but inaccessible; publisher abstract was directly inspected instead. Sources selected for relevance, not systematic exhaustive review.

| ID | Project lane / actual type | Source | Finding |
|---|---|---|---|
| 1 | PRIMARY / original research | [Dolan, Lewis, Torczon, On the Local Convergence of Pattern Search, SIAM J. Optim. 14(2), 567–583 (2003)](https://doi.org/10.1137/S1052623400374495) | Step-length control parameter has a theoretical role under the paper's assumptions. Abstract reviewed; not a proof for our algorithm. |
| 2 | SECONDARY / encyclopedia (normally tertiary) | [Wikipedia: Pattern search (optimization)](https://en.wikipedia.org/wiki/Pattern_search_(optimization)) | Describes gradient-free search and examples of shrinking step size; convergence depends on conditions. |
| 3 | TERTIARY_I / technical blog | [Rick Wicklin, How to find an initial guess for an optimization, SAS The DO Loop, 2014-06-11](https://blogs.sas.com/content/iml/2014/06/11/initial-guess-for-optimization.html) | Uniform coarse grid can supply starting points; full factorial cost grows with dimension. |
| 4 | TERTIARY_II / technical blog | [Hyperparameter Optimization in H2O: Grid Search, Random Search and the Future, R-bloggers, 2016](https://www.r-bloggers.com/2016/06/hyperparameter-optimization-in-h2o-grid-search-random-search-and-the-future/) | Finer targeted grid or alternative random search can be useful; fixed grids have limitations. |

## Synthesis

Standard terminology is step length, step size, mesh size or grid spacing. No reviewed source establishes FIELDING as its standard name; FIELDING is the user-defined alias. The four references concern related but different methods; the blog sources may depend on earlier literature, and four citations are not four independent trials. No comparable effect sizes, sampling variance or systematic eligibility protocol exist, so this is qualitative synthesis, not statistical meta-analysis.

Quaditionary topology preserves four evidence roles and actual source kinds, rather than treating equal display weight as equal authority. The fourth lane records limitations, not a supporting vote. Missing, duplicate or unknown lane holds; explicit contradiction conflicts; source identifiers are references, not authenticated facts. The example source IDs and findings correspond to the table. No external source material/code imported or relicensed.

FIELDING spacing s is in original coordinate units (1..100, existing FORECASTING domain). Each neighbor uses a displacement (2*s*dx, 2*s*dy) on the half-unit lattice. Nine candidate positions remain nine for every spacing; larger spacing covers a wider local neighborhood but is not necessarily better. No adaptive search or convergence guarantee is claimed. Compare fixed spacings only with explicit run parameters and identical other inputs. The original FORECASTING algorithm is reused unchanged; all forecasts retain FORECAST provenance. Native MSVC/CTest NOT_TESTED.
