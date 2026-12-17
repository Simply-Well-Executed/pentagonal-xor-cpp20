# CONCERTO batch 02 canonical temporal contract
SPDX-License-Identifier: 0BSD

Baseline f1dea1a1049391b5a1abefc5bacf3233577843ec.
Reuse THAIZARKEEPERS CLOCK and TIMETHARVING KEY/STAMP, CONCERTO model/recover.
Separate full datum identity, observation source/revision, timestamp role,
origin, clock source, protocol and time scale. Only LOGICAL_ELAPSED supported
at this stage. Zero elapsed time is valid; explicit absence is HOLD.
No implicit cross-origin, cross-clock, cross-protocol or cross-role ordering.
Transaction sequence remains a separate authority.
MODEL_VIEW retains identity and basis and uses existing QUARTERPHASE,
YEARICLE and YURGUL coordinates; exact roundtrip including maximum U64
seconds and last femtosecond. Invalid operations leave outputs unchanged.
STAMP projection omits origin, role and observation source/revision by design;
bind requires caller supply these explicitly. STAMP alone is not full custody.
No new wire format yet; batch 08 handles serialization. Gregorian civil,
China schedule and other denominations remain future batches. No physical
femtosecond resolution, clock synchronization or native durability claim.
Synthetic compile-time and runtime fixture registered, not executed.
Existing source protocols and historical fixtures unchanged except appended
qualification roster and corresponding count assertion. RELEASE HOLD.
