# BLOCKCHANGE evidence-derived QJECTS and THAIZARKEEPERS
SPDX-License-Identifier: 0BSD

Baseline PR #451 873d91812cfab2acad4987c6fa86a64ea65ca135.
Fixed 4 GiB and 4096-byte page design unchanged.

SILVERHAND fixture derives all four QJECTS classes from actual encoded
journal observations, checks duplicate identity exclusion and checks
both encoding and checksum-valid decoding beyond the fixed boundary.
No existing test corpus replaced.

THAIZARKEEPERS native observer calls the read-only batch inspector and
projects its counts into an observation receipt and derived QJECTS ledger.
Caller source, revision and logical clock are not authenticated by the
journal. Only consistent inventory is marked complete by this adapter.
No native acknowledgement, disk receipt publication, restart admission
or power-loss guarantee. A missing or incomplete inventory is HOLD,
unless the observed evidence or accounting is contradictory.
Native compile/link and runtime evidence outstanding. RELEASE HOLD.
