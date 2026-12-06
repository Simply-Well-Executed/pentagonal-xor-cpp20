<!-- SPDX-License-Identifier: 0BSD -->
# KUNTING original PRACTUM bank

All exercises and criteria below are newly authored synthetic examples, not Oxford exercises, datasets or answer keys. Use with the corresponding SCAFFOLD module. Student attempts should precede educator review; transfer tasks require new evidence. Numerical fixtures teach mechanics, not population conclusions. No exercise is yet independently assessed.

## 1. PURPOSE

**Student task:** A gardener claims fertilizer improves germination. Define a question, comparison, outcome, population and potential confounder.

**Educator checkpoint:** Question specifies population, treatment, comparator, outcome and period; hypothesis not fact.

**Transfer:** Change the outcome from germination to growth; revise design.

## 2. BASICS

**Student task:** Classify species label, ordered health score 1–4, stem length in mm and count of seeds. Distinguish zero from missing.

**Educator checkpoint:** Nominal, ordinal, quantitative length and discrete count; missing not zero.

**Transfer:** Convert length to cm without changing biological meaning.

## 3. DESCRIPTION

**Student task:** For synthetic measurements 2,4,4,6,9 calculate n, mean, median, range and describe spread.

**Educator checkpoint:** n=5; mean=5; median=4; range=7; state units; no population claim.

**Transfer:** Replace 9 with 90; compare mean and median.

## 4. ESTIMATION

**Student task:** Of 100 eligible seeds, 20 germinated, 60 did not, 20 unknown. Compute observed-only share and worst-case bounds.

**Educator checkpoint:** 20/80=1/4; bounds 1/5 to 2/5; not a confidence interval.

**Transfer:** Change missing to 10 and negative to 70; recalculate.

## 5. METHOD_AND_GRAPH

**Student task:** Choose plots and candidate methods for species counts, paired leaf lengths, and independent group growth.

**Educator checkpoint:** Count plot, paired differences, group distributions; justify units and design, not significance.

**Transfer:** Add a repeated observation per plant; revisit method.

## 6. NHST

**Student task:** An invented result gives p=.04 and a 95% interval 0.1 to 0.3 mm. Explain what can and cannot follow.

**Educator checkpoint:** Conditional evidence under model; magnitude/uncertainty, no probability null true or automatic practical significance.

**Transfer:** Interpret p=.20 with interval −0.2 to 0.5 mm.

## 7. FREQUENCIES

**Student task:** Count labels A,A,B,C,A,B in six artificial observations and tabulate proportions.

**Educator checkpoint:** A=3/6 B=2/6 C=1/6; total six; units dimensionless.

**Transfer:** Add two missing labels with eligible total eight.

## 8. UNRELATED

**Student task:** Two independently assigned groups: A 2,4,6; B 3,5,7. Identify target contrast and candidate test.

**Educator checkpoint:** Means 4 and 5; B−A=1; independence and assumptions explicitly checked.

**Transfer:** Make each B observation belong to same plant as A; change design.

## 9. RELATED

**Student task:** Pair IDs 1,2,3: before 3,4,7; after 4,6,6. Compute paired differences.

**Educator checkpoint:** 1,2,−1; mean 2/3; pairs are units, not six independent observations.

**Transfer:** Remove after value for ID 2; state missing-pair plan.

## 10. MULTIGROUP

**Student task:** Three groups A 1,2,3; B 4,5,6; C 2,3,4. Define omnibus question and planned contrast.

**Educator checkpoint:** Means 2,5,3; omnibus not every pair; multiplicity and residual assumptions.

**Transfer:** Add fourth group; specify contrasts before examining outcomes.

## 11. REGRESSION

**Student task:** For x=1,2,3 and y=3,5,7 propose linear relation and inspect residuals.

**Educator checkpoint:** y=1+2x; zero fixture residuals; no causal or extrapolation guarantee.

**Transfer:** Replace y at x=3 with 9; refit and inspect.

## 12. CORRELATION

**Student task:** Compare x=−2,−1,0,1,2 with y=4,1,0,1,4. Plot and interpret.

**Educator checkpoint:** Clear nonlinear relationship, zero Pearson correlation by symmetry; no causal claim.

**Transfer:** Choose a monotone nonlinear example and contrast rank correlation.

## 13. GENERAL_LINEAR

**Student task:** Encode two groups with intercept and indicator in a design matrix.

**Educator checkpoint:** Reference category explicit; coefficient contrast; identify residual and variance assumptions.

**Transfer:** Add a block covariate; explain coefficient interpretation.

## 14. GENERALIZED_LINEAR

**Student task:** Choose candidate model/link for binary germination and counts per equal exposure.

**Educator checkpoint:** Binomial/logit and Poisson/log as candidates; diagnose dependence and dispersion.

**Transfer:** Unequal observation times: consider exposure offset for counts.

## 15. DATA_ENTRY

**Student task:** Reshape three plants measured twice into records with plant ID, time, value, unit and missing flag.

**Educator checkpoint:** Six records, stable keys, no overwritten values, reversible mapping.

**Transfer:** Introduce a duplicate key; reject or investigate explicitly.

## 16. CRITICAL_VALUES

**Student task:** Given two-sided alpha .05, t distribution with 9 df, find relevant quantile using a documented table.

**Educator checkpoint:** Use 0.975 quantile about 2.262; correct tail and df; cite table.

**Transfer:** Change to one-sided alpha .05 and compare threshold.

## 17. REPORTING

**Student task:** Write a short result for invented effect 2 mm, interval −1 to 5 mm, 12 experimental units.

**Educator checkpoint:** Report units, sample size, interval and limitations; not evidence of equivalence.

**Transfer:** Report same estimate with interval 1 to 3 mm.

## 18. EXPERIMENTAL_DESIGN

**Student task:** Three pots per treatment with four leaves measured per pot; treatment assigned to pots.

**Educator checkpoint:** Pot is experimental unit; leaves are subsamples; block/randomize appropriately.

**Transfer:** Assign treatments to whole greenhouses instead; identify unit.

## 19. CHI_GOODNESS

**Student task:** Observed 12,8 in two classes; expected 10,10. Calculate Pearson chi-square statistic.

**Educator checkpoint:** (2²/10)+(−2)²/10=0.8; df=1 for fixed probabilities; assumptions before inference.

**Transfer:** Change expected proportions to 3:1; recalculate statistic.

## 20. CHI_INDEPENDENCE

**Student task:** 2×2 counts [[20,10],[10,20]]. Calculate expected counts and Pearson statistic.

**Educator checkpoint:** All expected 15; statistic 20/3; df=1; independent observations and scope.

**Transfer:** Recast same counts as repeated observations; reject independence assumption.

## 21. INDEPENDENT_T

**Student task:** A=2,4,6; B=3,5,7. Derive Welch contrast and standard error for B−A.

**Educator checkpoint:** Contrast 1; sample variances 4 each; SE=sqrt(8/3); t=sqrt(3/8); df=4; fixture only.

**Transfer:** Change B spread; use Welch df rather than assume equal variances.

## 22. MANN_WHITNEY

**Student task:** A=1,3,5; B=2,4,6. Rank combined values and calculate U for A.

**Educator checkpoint:** Rank sum 9; U_A=3, U_B=6; specify orientation and assumptions.

**Transfer:** Add a tied rank; use average ranks and appropriate reference distribution.

## 23. PAIRED_T

**Student task:** Paired differences 1,2,−1. Calculate mean, variance and t statistic.

**Educator checkpoint:** Mean 2/3; sample variance 7/3; SE=sqrt(7)/3; t=2/sqrt(7); df=2.

**Transfer:** Use all zero differences; explain undefined conventional t statistic.

## 24. WILCOXON

**Student task:** Differences −1,+2,+3,−4. Rank absolute values and sum signed ranks.

**Educator checkpoint:** W+=5 W−=5; symmetry assumption for location interpretation; small-sample method documented.

**Transfer:** Introduce zero and ties; state handling convention.

## 25. ANOVA

**Student task:** A=1,2,3; B=4,5,6; C=2,3,4. Compute between and within sums of squares.

**Educator checkpoint:** Grand mean 10/3; SS_between=14; SS_within=6; df=2,6; F=7.

**Transfer:** Duplicate each observation without new experimental units; explain invalid replication.

## 26. KRUSKAL_WALLIS

**Student task:** Groups A=1,2; B=3,4; C=5,6; calculate rank sums and H.

**Educator checkpoint:** Rank sums 3,7,11; H=32/7; no ties; small-sample caution.

**Transfer:** Introduce ties and apply correction with documented method.

## 27. PEARSON

**Student task:** x=1,2,3; y=2,4,6. Calculate Pearson r and explain scope.

**Educator checkpoint:** r=1 for nonconstant fixture; no causation; three points insufficient for broad inference.

**Transfer:** Make x constant; r undefined.

## 28. SPEARMAN

**Student task:** x=1,2,3,4; y=10,20,40,80. Rank both and compare.

**Educator checkpoint:** Rank correlation 1; monotonic but not linear; no causal claim.

**Transfer:** Swap two y values and recalculate rank correlation.

## 29. LINEAR_REGRESSION

**Student task:** Fit x=1,2,3,4; y=2,3,5,6. Compute least-squares slope/intercept.

**Educator checkpoint:** Slope 7/5; intercept 1/2; inspect residuals; report training scope.

**Transfer:** Predict held-out x=5; report actual comparison only if observation supplied.

## 30. LOGISTIC

**Student task:** At two synthetic settings observed success shares are 1/4 and 1/2. Compute odds and odds ratio.

**Educator checkpoint:** Odds 1/3 and 1; OR=3; no adjusted causal interpretation or inference without counts.

**Transfer:** Change success share to 1; explain boundary and separation risk.

## 31. LOGLINEAR

**Student task:** For positive 2×2 counts [[12,8],[6,4]], examine independence expected counts.

**Educator checkpoint:** Row/column margins imply exact expected cells; OR=1; no proof of population independence.

**Transfer:** Change one count; compare expected cells and residuals.
