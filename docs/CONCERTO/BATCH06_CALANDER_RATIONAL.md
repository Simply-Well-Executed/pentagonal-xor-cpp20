# CALANDER publication and CONCERTO batch 06
SPDX-License-Identifier: 0BSD

Baseline 89896a965ba0e81e25b4a1ae5b9cff5ca96dbf30.
User designation: CONCERTO x ISLAND x CIESTA x YEARICLE x YURGUL = CALANDER.
Published shared/CALANDER.hpp first, commit 4a2ecb84b5931fba7674637039c3469a1a36b773.
Facade projects four distinct period views and existing nested model hierarchy;
all must agree with independently retained record and configuration in verify.
Recover checks mutual agreement but does not authenticate the original record.
Gregorian and China interfaces exposed by namespace aliases; no invented data.

Rational phase adapter reuses INFINITI_RATIONAL and existing CONCERTO period
authority. Four domains: model lunar32, model year384, synodic reference
2953059/100000 nominal days, tropical reference 3652422/10000 nominal days.
Reference durations remain approximations even when arithmetic is exact.
Cycle plus normalized fraction multiplied by period recovers elapsed seconds;
fractional second multiplied by 10^15 must be integral or REJECTED.
Capacity/overflow HOLD; no rounding, no output mutation on non-success.
Explicit source, revision, protocol, basis and identity retained.
Conversion to/from SLACKLINE denominations through canonical elapsed time;
ISLAND 768 days = COMPRESSED 12 cycles + 48 days plus any sub-day remainder.
No wire mutation. Tests cover composite identity, 24 phase/time combinations,
approximation flag, period revision, cross-denomination residual, half-fs
rejection and bounded arithmetic HOLD. Fixtures unexecuted.
Next batch 07 TIMECULTURA/YINYANG. China source and semantic inventory open.
Native MSVC/CTest unverified; RELEASE HOLD.
