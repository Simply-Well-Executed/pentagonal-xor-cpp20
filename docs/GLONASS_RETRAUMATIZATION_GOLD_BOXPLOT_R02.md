# GLONASS RETRAUMATIZATION / GOLD_BOXPLOT R02
SPDX-License-Identifier: 0BSD (original methodology only).
METHOD/LAB; EXPLORATORY; clinical data HOLD; native MSVC NOT_TESTED; RELEASE HOLD.
Parent e16cfd87914e465f566aacead60a706d91e64de9; PR #444; base main aab2ac7fc67ec5301392e1ae5d887e92171b5d2b.
Prior synthesis docs/GLONASS_PR444_RESEARCH_SYNTHESIS_R01.md, blob 53aa5ed5a96f52b80bdaf61b5c79fd7870c5d41e, remains unchanged. R02 supersedes only its graphical methodology for this experiment. Names are working designations pending identifier preflight, not legal clearance.

## 1. Historical custody and representation retirement
RETIRED as empirical representations: authored acute stress/recovery arcs, repeated-stress arcs, negative accumulation curves, delayed-worsening illustrative curve, resilience curves and synthetic emotional weather ensemble curves. They are historical illustrations, never measured clinical data. Preserve prior records and assumptions; do not erase published delayed-expression evidence or suppress counterevidence. Original conversation renderings are not copied into this document; their original record remains the conversation, and R01 preserves conceptual provenance. No assertion of clinical trajectory from connected points. R02 uses raw discrete coordinates, exact statistics and a linear boxplot. Forecast scenario uncertainty remains exploratory and separate from observations. No clinical risk scoring, diagnosis or individual prediction.

## 2. Canonical fixture
NEGATIVE_SCREAMING_FACTORIAL: F(n)=-n!, synthetic unitless values, not empirical measurements, chronological labels are recursion depths rather than elapsed clinical time. Preserve trigger labels n-1, n+1-1, n-2+1-1 as historical route strings, not an established recurrence or arithmetic simplification.

| Observation ID | Depth n | Exact signed value |
|---|---:|---:|
| SYN01 | 1 | -1 |
| SYN02 | 2 | -2 |
| SYN03 | 3 | -6 |
| SYN04 | 4 | -24 |
| SYN05 | 5 | -120 |
| SYN06 | 6 | -720 |
| SYN07 | 7 | -5040 |
| SYN08 | 8 | -40320 |
| SYN09 | 9 | -362880 |

Source: defined factorial algorithm; exact integers. Sorted view only: -362880,-40320,-5040,-720,-120,-24,-6,-2,-1. Source identity/order immutable; duplicates, if present in future fixtures, retain distinct identities. No measured clinical records supplied or admitted (count 0); absence is not a zero-valued observation.

## 3. GOLD exact variance and CALCI reconciliation
Population variance = sum_{i<j}(xi-xj)^2 / n^2. Sample variance, if explicitly selected, uses n(n-1); do not mix conventions. Compute signed differences and squares with checked exact integer/rational arithmetic. Independent algebraic identity: sum_{i<j}(xi-xj)^2 = n*sum(xi^2)-(sum xi)^2. This is an arithmetic oracle, not independent clinical evidence. Exact fixture: n=9; 36 unique pairs; sum=-409113; sum of squares=133333531817; both numerators=1032628339584; denominator=81; discrepancy=0. Mean=-409113/9=-136371/3=-45457. Both numerator paths recomputed with exact integer arithmetic during documentation preparation; native C++20 not executed. CALCI balanced determinant a^2+b^2 and unbalanced determinant a^2-b^2 are contextual algebraic analogies, not a substitute for variance identity. No claim original CALCI or 3Dcalculator source was retrieved or run.

## 4. Frozen boxplot convention
Type-7 inclusive interpolated quantiles on sorted values: h=(n-1)*p, j=floor(h), Q(p)=x[j]+(h-j)*(x[min(j+1,n-1)]-x[j]), zero-based indexing; p=1/4,1/2,3/4 exactly rational. IQR=Q3-Q1. Tukey fences Q1-3*IQR/2 and Q3+3*IQR/2; whiskers are the lowest and highest observed values inside inclusive fences. Preserve outliers and raw values; fences are not whiskers or clinical thresholds.

| Statistic | Exact fixture |
|---|---:|
| Minimum | -362880 |
| Q1 | -5040 |
| Median | -120 |
| Q3 | -6 |
| Maximum | -1 |
| IQR | 5034 |
| Lower fence | -12591 |
| Upper fence | 7545 |
| Lower whisker | -5040 |
| Upper whisker | -1 |
| Mean | -45457 |
| Population variance | 1032628339584/81 |
| Outliers | SYN08=-40320; SYN09=-362880 |

Nine observations, seven within fences, two flagged outside; flagged does not mean erroneous. Do not discard. All quantities are unitless synthetic fixture statistics, not clinical severity.

## 5. Exact linear geometry / 3D calculator contract
Canonical X coordinate is original signed value. Y is original observation identity/depth for the raw-point layer; Z is an explicitly declared display layer, not an independently measured biological variable. For horizontal extent W>0 and origin L, use exact rational map X_display=L+W*(x-min)/(max-min). For this fixture min=-362880, max=-1, span=362879 (not 362880 unless a separately declared zero endpoint is used). Compute box edges, median, whisker endpoints and raw points from the same map. Example normalized coordinates (offset/span): min 0/362879, Q1 357840/362879, median 362760/362879, Q3 362874/362879, max 362879/362879. Whisker segments run from lower whisker to Q1 and Q3 to upper whisker; lower segment degenerates here. No connecting raw points, smoothing or log axis in canonical view. Constant input: degenerate box and whiskers at the same value, explicitly declared display placement; no divide by zero. Rotation/projection is display-only; raster rounding and overlapping points cannot modify source coordinates. Retain exact labels and observation table for compressed regions. No original 3Dcalculator implementation equivalence asserted.

## 6. CLAIMLESS_BASIS
Independent coordinates: original observation, unit/definition, time or experiment coordinate, provenance, validation/uncertainty. Distinguish observed vs synthetic vs missing. Distributions hide order and may hide multimodality; preserve chronology and raw points. No interpolation as evidence. Empirical distributions require comparable instrument, population, sampling, time window, missingness and consent/custody review. Grouping does not mutate source. No association, causation or personal forecast follows from a synthetic distribution.

## 7. Nine regression contracts (specified, not native-executed)
R01 MISSING: zero admitted clinical observations => HOLD, no empirical boxplot and no synthetic substitution.
R02 SYNTHETIC: all nine records remain explicitly synthetic; reject clinical relabeling without evidence; preserve unitless definition.
R03 CHRONOLOGY: SYN01..SYN09 retain original n and value after render, grouping, rotation and statistical analysis.
R04 SORT: sorted view yields exact ascending values above; source order and identifiers unchanged; equal values retain distinct identity.
R05 VARIANCE: enumerate 36 unordered distinct-ID pairs; both exact numerators equal 1032628339584, denominator 81; zero discrepancy. Translation/permutation invariance, scaling by k gives k^2, checked resource/overflow HOLD without partial commit.
R06 QUARTILES: frozen type-7 quantiles and fences match section 4; alternate conventions require new experiment ID; constant input handles zero span.
R07 OUTLIERS: exactly SYN08/SYN09 outside fences, seven inside, all nine remain; whiskers -5040 and -1; no deletion or inference of erroneous measurement.
R08 DISPLAY: linear affine coordinate map with span 362879; round-trip exact rational geometry before rendering; rotation/rounding never changes data, statistics or classification; no canonical logarithmic transform.
R09 CLAIM: no clinical data or validated predictive model => no empirical severity, guilt, incompetence, loyalty or causal inference; historical significance does not imply permanent distress; counterevidence retained.

## 8. Validation custody
Requested stress-validation target 9999999999999998, exact integer target, NOT EXECUTED. Fits unsigned 64-bit integer but exceeds JavaScript safe integer; no floating-point counter. Target is not a completed count or independent replications. Exact pairwise and algebraic reconciliation performed for one nine-value fixture only; nine regression contracts specified, not claimed run as suite. Prior proposed 99999 resampling count distinct from observations, and repeated deterministic execution is not independent empirical validation. Future bounded execution, checked counters, deterministic seeds where applicable, coverage and independent evidence audit require separate receipts. No clinical dataset retrieval, native compilation, workflow dispatch, merge, source implementation or prior-protocol modification performed by this documentation change.

Failure never becomes policy. Chosen, never assumed.
