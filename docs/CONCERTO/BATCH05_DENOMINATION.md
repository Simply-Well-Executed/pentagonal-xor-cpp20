# CONCERTO batch 05: modeled denomination projection
SPDX-License-Identifier: 0BSD

Baseline b8d33351d828d9e3c77401a42ca72e1911e71a24.
Nine kinds derived from QUARTERPHASE, YEARICLE, YURGUL and SLACKLINE:
8, 32, 96, 384 (YEARICLE), 384 (CIESTA), 768, 60, 365 fixed,
and configurable 384 * span days. CIESTA and YEARICLE retain distinct kind
identities despite equal durations. Gregorian fixed is not civil Gregorian.
No China or astronomical claims.

Canonical identity/basis, explicit period source/revision/protocol, zero-based
cycle/day and exact sub-day second/femtosecond. Re-denomination preserves
elapsed time rather than scaling cycle counts; 768 = 12 * 60 + 48.
Checked arithmetic; very large YURGUL spans supported when days fit U64,
even if their seconds duration would overflow. No total-femtoseconds multiplication.
Cross-protocol conversion incomparable. Missing timestamp HOLD. Invalid coordinates
rejected. Output unchanged on non-success. Verification requires independent
expected period and record; conversion alone is not authenticity evidence.
No changes to existing serialized formats. No physical calendar assumption.

Fixture covers 54 boundary cases (9 kinds x 6 elapsed coordinates), identity
and period tampering, exact Island/Compressed roundtrip with residual,
large spans, overflow and missing observations. Synthetic compile-time/runtime
fixture registered but unexecuted. Batch 06 rational reference phases and
SLACKLINE remainder conservation next. China source pending. Native MSVC
and CTest unverified; RELEASE HOLD.
