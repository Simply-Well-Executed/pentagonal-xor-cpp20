<!-- SPDX-License-Identifier: 0BSD -->
# SAPHIRE: nonlinear housing age-grid method

Status: EXPLORATORY / RELEASE HOLD. Companion to [MODEL_MODEL](MODEL_MODEL_CHARTS.md) and [QUANTUM_DEBT_CLOCK](QUANTUM_DEBT_CLOCK.md). This is a proposed method specification, not measured national statistics or an implementation qualification. Age is a cross-sectional coordinate, not a time forecast; do not substitute this for MODEL_MODEL temporal fitting.

## GRID and matrix
Ten bands [0,12), [12,24), [24,36), [36,48), [48,60), [60,72), [72,84), [84,96), [96,108), [108,120] (last inclusive). Reject out-of-domain ages; preserve unknown and top-coded ages as separate evidence. Choose one denominator: persons living in housing of a given tenure, householders, or legally titled owners. These are not interchangeable. Children living in an owned home are not necessarily owners.

For each age, build a weighted contingency matrix with rows nonowner, owner with secured debt, owner without reported secured debt, unknown; columns Medicaid enrollment yes/no/unknown. Separately record actual estate-recovery liability yes/no/unknown and qualifying service history. Reverse mortgages, outstanding HELOC and other secured debt belong in the debt row when identified. A zero balance is not proof of absence of all liens.

For a complete enrollment-proxy scenario let H=owner share, M=secured-debt owner share, L=Medicaid enrollment share, B=intersection of debt-free owners and Medicaid enrollment. Green=H-M-B; blue=L; red=1-green-blue. Blue has display priority over red and green, not additional population. Under an explicitly hypothetical independence scenario B=(H-M)*L; without joint data use Frechet bounds max(0,H-M+L-1) <= B <= min(H-M,L). Do not silently assume independence or use an enrollment proxy as actual recovery. For actual recovery use a separately validated L and B on that basis. Unknowns remain a separate gray category or HOLD; do not normalize away missingness.

## Nonlinear interpolation
For illustrative age profiles only, use shape-preserving piecewise cubic Hermite interpolation (PCHIP). Freeze anchor ages x_i, values y_i, denominator, vintage, evidence IDs, scenario assumptions and endpoint policy. With h_i=x_(i+1)-x_i and d_i=(y_(i+1)-y_i)/h_i, interior slope is zero if adjacent secants have opposite signs or either is zero; otherwise m_i=(w1+w2)/(w1/d_(i-1)+w2/d_i), w1=2*h_i+h_(i-1), w2=h_i+2*h_(i-1). Proposed endpoint policy: zero slopes at both outer anchors (explicit alternative to standard PCHIP endpoint estimation). For t=(x-x_i)/h_i, evaluate (2t^3-3t^2+1)y_i+(t^3-2t^2+t)h_i*m_i+(-2t^3+3t^2)y_(i+1)+(t^3-t^2)h_i*m_(i+1). No extrapolation by default. Missing anchors HOLD; explicit synthetic extrapolation requires a separate scenario ID. Interpolate primitive bounded shares, then derive mutually exclusive categories; enforce M<=H and intersection feasibility at each coordinate, rejecting invalid combinations. Display bands green #22C55E, blue #89CFF0, red #EF4444, gray #D1D5DB. Band totals use population-weighted aggregation, not unweighted midpoint averages unless labeled as such.

## Evidence boundaries
Previous conversation chart was illustrative: mortgage-only inputs unverified, senior Medicaid enrollment assumption 16%, independence assumed, oldest ages extrapolated. Exact original anchor table and renderer not recovered here; this spec is a reproducible proposed successor, not a claim of byte-identical reconstruction. No empirical rates imported. Source routes for future offline snapshots:
- https://www.census.gov/programs-surveys/acs/microdata.html
- https://www.medicaid.gov/medicaid/eligibility-policy/estate-recovery
- https://www.tn.gov/tenncare/legal/estate-recovery.html
- https://www.law.cornell.edu/uscode/text/42/1396p

Federal recovery generally concerns qualifying services from age 55, plus certain institutionalization cases; state scope, exemptions and deferrals matter. Enrollment alone is not a lien. Financial renter and LEANED ON are custom scenario labels, not legal tenure or a finding of debt.

## Acceptance and custody
Proposed native MSVC C++20, 0BSD, offline, exact rational arithmetic with checked overflow, no truncation, ties-to-odd only at explicit display quantization, no network imports or prohibited toolchains. No new dependency. Tests pending: exact anchors; constant and monotone segments; turning points; zero secants; nonuniform spacing; age 0/12/108/120 boundary ownership; top-coded unknowns; invalid denominators and overflow; overlap extremes; nonnegative shares and exact sum one; missing input HOLD; weighted band aggregation; renderer cannot mutate canonical values; reproducible evidence receipts. Compare with piecewise linear baseline and withheld age aggregates before any empirical accuracy claim. Record source, observation period, vintage, weight, age coordinate, scenario ID, classification, evidence status and receipt. Native MSVC/CTest and empirical validation HOLD. No existing frozen heads or main modified by this proposal.
