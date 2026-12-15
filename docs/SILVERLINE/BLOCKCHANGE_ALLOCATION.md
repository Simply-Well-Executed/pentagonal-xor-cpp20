# BLOCKCHANGE fixed allocation custody
SPDX-License-Identifier: 0BSD

Baseline PR #451 b2b70bb3141f3103c3e115f7243a535cd414a6a8.
Fixed 4 GiB, 4096-byte pages, 1048576 slots. No RAM or volume formula.
One bit per slot: 131072 bytes of in-memory allocation metadata, separate
from the fixed logical data region. First free slot selection is deterministic.
No automatic freeing, eviction or reuse. Replay admits only a contiguous
content-verified prefix and stops at the first duplicate physical allocation.
Caller must provide exclusive access and a fresh allocator for full replay.
This bitmap does not authenticate identities, persist state or replace the
existing logical page table. Full identity collision validation and native
durable backing store remain outstanding. Tests authored, not executed;
native MSVC and CTest registration remain HOLD. No new LOT number.
RELEASE HOLD.
