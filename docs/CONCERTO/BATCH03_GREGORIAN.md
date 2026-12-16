# CONCERTO batch 03 Gregorian civil arithmetic
SPDX-License-Identifier: 0BSD

Baseline 741b850ac7c10b16caca8f141a836929a3936c7d.
Proleptic Gregorian positive-year dates; ordinal zero is 0001-01-01.
400 years = 146097 days; mean = 146097/400 = 365.2425 nominal days.
Leap rule divisible by 4 except centuries unless divisible by 400.
Separate from SLACKLINE fixed 365-day period and CONCERTO tropical reference.
Explicit caller-owned midnight epoch mapping binds logical basis, source,
revision and date; no implied Unix epoch, UTC, leap seconds, timezone or DST.
Elapsed time is nonnegative; dates before epoch rejected. Checked arithmetic
and transactional outputs. The epoch is not independently authenticated.
Date projection/recovery preserve full identity and femtosecond coordinate.
Independent expected record and epoch required by verify.
Fixtures: 1900/2000/2100/2400, known ordinals, invalid dates, U64 ordinal
and elapsed boundaries, epoch tamper, missing and incomparable basis.
Runtime fixture exhausts all 146097 days of one cycle. Not yet executed.
No existing wire mutation. China schedule remains undefined; next batch
must admit only explicitly sourced/versioned schedule data, not guessed dates.
Native MSVC/CTest unverified. RELEASE HOLD.
