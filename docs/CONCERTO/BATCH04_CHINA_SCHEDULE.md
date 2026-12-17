# CONCERTO batch 04: China schedule admission
SPDX-License-Identifier: 0BSD

Baseline 896305fef9442c9f48b7dfd5514c7bc25d01d714.
Recursive tree filename search China/Chinese/lunar/calendar/schedule found only existing generic scheduler/taskmaster paths; no matching named China dataset. This is not proof none exists under other names.
Original China schedule definition remains unresolved. No external calendar imported, no real holidays or lunar dates asserted.

Introduce two distinct imported schedule kinds: LUNISOLAR_MONTHS (29/30 day spans, year/month/intercalary labels, at most one observed leap month per observed year) and WORK_DAYS (explicit working/rest labels for contiguous single days). Partial-year windows allowed; structural validation does not establish astronomical correctness, official status, completeness outside range or labor-law compliance. Jurisdiction is a caller-supplied identifier, not verified country metadata.

Bound 4096 rows, contiguous nominal Gregorian ordinals, checked extent, explicit schedule/source/revision/protocol/jurisdiction. Domain-separated SHA256 of canonical LE64 metadata and rows using existing DIMEPIECE helper. Independently retained expected digest required; digest agreement is not source authentication. Missing anchor or out-of-range date HOLD. Invalid data or mismatch REJECTED. Reversible projection retains Gregorian epoch and exact sub-day coordinates. Stable table custody is caller responsibility. No automatic scheduling or changes to existing wires.

Synthetic regression includes leap month, work/rest labels, tampered row, revised metadata, missing anchor and outside-range HOLD. No native execution. Actual China source definition, source acquisition and validation remain open; do not mark total coverage complete. RELEASE HOLD.
