# GLONASS SILVERTHREAD-07 ERRATA / 09 commencement
SPDX-License-Identifier: 0BSD

Supersedes only the implementation-status statements of the original 01/07
contract; original history retained. Reference: commit 34de84c3f83472561399c1c23bfa05538875de43.

## ERRATA 07
E01: Nine rate estimates are not nine independent populations. Nine is a
project admission threshold only. A datum count cannot represent people.
E02: Prior chat chart mixed ages, products, endpoints and surveillance
methods; do not pool or interpret its mean/variance as clinical risk.
E03: Earlier displayed variance numbers and source references were not
independently reconciled; quarantine them, do not import as qualified data.
E04: Min/max are not Tukey whiskers. New reference uses interpolated
quartiles at (n-1)p, fences Q1-1.5 IQR and Q3+1.5 IQR, and extrema within
fences. Outliers remain in original observations.
E05: Exact variance of rounded inputs is not exact underlying measurement.
SD is a symbolic square root of rational variance, not a rounded integer.
E06: R-prime definition unavailable; no invented statistic. Unique-person
denominator, weighting, uncertainty and cohort overlap remain unresolved.
E07: New header supplies diagram coordinates and exact statistics, not a
rendered diagram or full clinical admission system. Source IDs are labels,
not authenticated provenance. Duplicate ID rejection is not deduplication
of people. Outlier flags index sorted rows; original order retained.
E08: Reference limits n=2..100, integer values +/-1000000; nine-datum
gate separate from arithmetic validity. Arbitrary rational LONGA pending.
E09: Arithmetic witnesses are not independent clinical evidence; no
geographic exclusion imposed. No clinical data committed.

## 09 qualification plan
1. Verify source blob hashes against attribution rows, retaining history.
2. Verify 0BSD declarations and independent rights review separately.
3. Native MSVC C++20 compile with repository policy; no remote workflows.
4. Execute static assertions and runtime boundary/negative fixtures.
5. Verify sample-size custody and denominator/overlap rejection.
6. Verify exact rational variance, quartiles, fences and symbolic SD.
7. Verify common rendered diagram against canonical coordinates.
8. Verify serial FABRIC/ATOMIC dependencies and independent evidence.
9. Record compiler/version, flags, artifact hashes and actual results.
No PASS for unexecuted tests. RELEASE HOLD. No merge/deletion.
