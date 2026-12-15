# BLOCKCHANGE multipage session
SPDX-License-Identifier: 0BSD

Baseline PR #451 c21ee442462ffabf0ac6803746518a8307fe17fa.
Fixed 4 GiB / 4096-byte pages unchanged.
Fresh-session coordinator uses existing ordered writeback and allocation
bitmap. Requires consecutive sequence starting at one, distinct full
canonical datum keys, distinct physical allocations, caller-provided
exclusive storage custody. Any ambiguous writeback halts subsequent
session admission and preserves reservations. No automatic retries.
Session capacity is a compile-time bounded identity array, not dynamic
pagefile sizing. Linear identity lookup is intentional for this first
bounded model. This does not connect the native first-write-only backend
to multi-page persistence; that integration and restart identity recovery
remain outstanding. Synthetic tests authored but not compiled/executed.
No release or eviction authorization. RELEASE HOLD.
