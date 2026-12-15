# BLOCKCHANGE writeback contract
SPDX-License-Identifier: 0BSD

Baseline PR #451 07f3dcd9ffe9e56bad7f22041bd8ac07996cda3b.
Fixed 4 GiB, 4096-byte blocks. No dynamic sizing.

Prepare canonical zero-padded block; verify BINDER identity and seal;
reserve allocation; publish fresh intent; write/flush/read back full
4096 bytes; compare all bytes; publish matching commit. Any ambiguous
failure retains the reservation. No automatic retry or eviction.

STORE is a backend contract only. It must guarantee exclusive custody,
fresh immutable journal publication, exact write/flush/readback and
reconciliation of unresolved intents before new work. The existing
allocator replay of committed content alone is insufficient for restart
admission: unresolved reservations must be quarantined. OBSERVED is not
proof of physical durability. No native backend or cross-PR FUDGEMEAL,
MEMORYGON, THAIZARKEEPERS integration is claimed.

Synthetic runtime fixtures inject failure at each of three backend calls,
padding corruption and repeat allocation. Native MSVC and CTest
registration/execution outstanding. No LOT assigned. RELEASE HOLD.
