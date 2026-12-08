# GLONASS SILVERTHREAD 01 / 07

SPDX-License-Identifier: 0BSD

Status: candidate; RELEASE HOLD; native MSVC NOT_TESTED.

01: shared/JEWLIESTLONSTAR.hpp is a bounded STD-free serial reference.
Three independently evaluated expressions A=sum(i<j)(xi-xj)^2,
B=nQ-S^2, C=(n-1)Q-2P reconcile; S=sum(x), Q=sum(x^2),
P=sum(i<j)xi*xj. Population variance C/n^2; sample variance
C/[n(n-1)]. No division truncation. Nine synthetic fixtures plus
invalid-domain and insufficient-count checks. Arbitrary precision LONGA
integration remains open; no SHA inversion or clinical authenticity claim.

07: common diagram contract (commenced, not implemented):
- Canonical record: source ID, lineage, cohort, period, case definition,
  vaccine/dose, risk window, exposure unit, count and denominator,
  exact rational measurement, uncertainty, missingness.
- Distinguish unique people, exposures, events, estimates and witnesses.
  Never sum overlapping cohorts or count multicast copies as participants.
  Unknown overlap means combined unique-person count UNKNOWN.
- Preserve all eligible geography; document eligibility before analysis.
- Display original observations, denominators, weighted/unweighted estimates
  where meaningful, exact population/sample variance, symbolic SD and
  boxplot with declared quartile convention and Tukey whiskers together.
- Nine observations is a project gate, not a universal scientific threshold.
  Nine publications or strata do not imply independent observations.
- R-prime definition unresolved; no substituted statistic.
- Freeze protocol, source versions and observation coordinates; retain
  dissent, unknowns and rejected records. Repeated arithmetic validation
  is not empirical replication. No bootstrap-generated extra people.
- Clinical example must be independently source-verified before admission.
  No clinical records or previously unverified rates committed here.

Dependencies 02-06: DORSEL witnesses, JEWEL/LONGA composition with overlap
checks, FABRIC unicast/multicast, serial THEADER ordering, ATOMIC custody.
01 reference is bounded; 07 requires exact rational support, sorted original
observations or exact frequency counts, and separate population custody.
No physical switching, clinical safety certification or production scheduler
claim. Native MSVC, attribution rights review and independent evidence HOLD.
