# GLONASS FEARYMID
SPDX-License-Identifier: 0BSD

Status: EXPLORATORY; RELEASE HOLD; native MSVC NOT_TESTED.
Parent: PR 444 head 51c56319861c03cde62d299caaa370a8b41b6058.
Implementation: shared/FEARYMID.hpp.
Existing SILVERTHREAD and DONULONGATHOLE retained unchanged.

The categorical axes are payload, continuity, checkpoint, temporal and
heuristic evaluation in that order (least significant ternary digit first).
Indices 0..242 encode each of the 243 combinations exactly once.
Index 243 is the completion sentinel, not a cell. This is a categorical
fixture space, not an assertion that every real evidence state is covered.

Capacity is measured in abstract work slots: one cell plus at most five
proposed actions. Reserve checks subtraction before addition; resizing
cannot shrink below usage or exceed the caller's ceiling. No allocation
or live collection is performed. One pending cell at a time; backpressure
and missing authorization defer without advancing the cursor. An unknown
axis proposes acquisition, a conflict proposes investigation, a match
proposes no action. Plans never execute or confer authority.

Acknowledgment requires matching protocol and cell index plus a caller
assertion of durable completion. Resume accepts only an externally
validated acknowledged cursor; external persistence/authentication and
idempotent replay of interrupted pending work are not implemented.
Budget and session structs are reference values, not tamper-proof custody.
No claim of actual memory allocation, crash safety or measured freshness.

The compile-time fixture enumerates all 243 coordinates, round-trips each,
checks deferred pending and failed acknowledgments, rejects incorrect
indices, tests shrinking with pending work, resumes after each acknowledgment,
rejects invalid protocol/range and checks unsigned overflow boundaries.
Native MSVC compilation/runtime evidence, independent oracle for heuristic
actions, actual temporal provenance, durable MEMORYGON/THAIZARKEEPERS
integration, attribution ledger and build admission remain pending.
No merge authorization.
