# SILVERHAND interrupted writeback model
SPDX-License-Identifier: 0BSD

Baseline d07ce154cb3255df7cdb23b2225e119a918bd3b4.
Separate synthetic corpus; existing fixtures retained.
Seven cuts: success, before intent, after intent with lost acknowledgement,
before data, partial/corrupt data, before commit, after commit with lost
acknowledgement. Verify reservation preservation, session halt, no further
backend calls after uncertainty, scan-derived QJECTS classifications and
verified prefix. A retained valid commit can be observed independently
even when the original writer did not receive acknowledgement. It cannot
authorize restart or eviction. Missing intent means the scanner cannot
reconstruct an unrecorded reservation; writer memory and media inventory
are distinct. Corrupt uncommitted data remains unresolved, not accepted.
No real power interruption or physical media fault is simulated.
Native MSVC compilation and execution outstanding. Two new automatic
repeatability registrations planned; 38 automatic and two manual runs
after registration. Fixed 4 GiB / 4096-byte pages. RELEASE HOLD.
