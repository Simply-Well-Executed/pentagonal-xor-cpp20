# BLOCKCHANGE native read-only inventory
SPDX-License-Identifier: 0BSD

Baseline PR #451 2826962a6f132c2c7f6499844259895965942117.
Fixed 4 GiB and 4096-byte pages unchanged. Inspection supports the existing
first-write protocol only. Opens existing files exclusively for read,
checks regular single-link file handles, enumerates the exact expected
namespace, reads exact 144-byte journal records, observes the backing
extent, and reads the full 4096-byte page. Uses existing quarantine scan.
Missing, unreadable or unexpected evidence prevents consistent admission.
No file creation, modification, reclamation, eviction or reopen-write.
The trusted private directory and stable parent path remain caller
preconditions; file checks alone do not eliminate directory races.
No independent authenticity or power-loss proof. Native build registration,
execution, fault fixtures and multi-sequence enumeration remain pending.
RELEASE HOLD.
