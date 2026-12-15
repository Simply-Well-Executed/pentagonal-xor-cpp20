# BLOCKCHANGE restart quarantine
SPDX-License-Identifier: 0BSD

Baseline PR #451 e627aac020ae166cc3c67ad698f25fc368c3677c.
Fixed 4 GiB / 4096-byte page design unchanged.

Scan supplied journal inventory from sequence one. Reserve known intent
locations even without a commit; preserve known orphan commit locations.
Continue inventory inspection after a gap rather than interpreting the
verified prefix as free space. Duplicate locations, mismatched records
and full-block corruption are contradictions. Missing/unreadable evidence
requires reconciliation. No restart write permission is issued.

The inventory is caller supplied; completeness is not independently
established. Native directory enumeration, exclusive storage ownership,
full datum identity collision checking and durable file operations remain
outstanding. The bitmap is reconstructed, not itself persisted. No
automatic retry, reclamation, eviction or cross-PR integration claimed.
Regression source authored, not executed. RELEASE HOLD.
