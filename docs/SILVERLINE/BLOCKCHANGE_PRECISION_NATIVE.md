# PRECISION immutable qualification custody
SPDX-License-Identifier: 0BSD

Baseline 572a7841e5f4e86c116de51e2fc1da463bf1c320.
Native Windows MSVC implementation for 240-byte qualification receipts.
Filename SHA-256 commits to full context, target, pass and executable.
CREATE_NEW, exclusive write, flush, exact extent and byte readback.
No replacement, deletion, retries or automatic execution.
Read-only retrieval checks expected context and slot. Read-only file
hashing supports independent log/binary comparison; no claim of log
authenticity or process execution. Trusted private stable local directory
and path custody are caller preconditions; parent reparse points and
namespace races are not independently qualified. Partial files retained.
Same receipt coordinate conflicts even when bytes are identical.
No new LOT, no power-loss qualification. Native compilation outstanding.
RELEASE HOLD.
