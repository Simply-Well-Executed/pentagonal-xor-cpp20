# BLOCKCHANGE
SPDX-License-Identifier: 0BSD

Established user designation: BITTPARING × BINDER × BOOK × MAGAZINE × BANKED.
Baseline PR #451 cdab209b8bda285afa29d4f187efa20aefc96026.

Application-level paging model inspired by virtual memory, not a Windows
pagefile implementation. Variable-size datum frames; no OS page size assumed.
Full compartment identity is catalog/object/revision/datum. Inner BINDER
identity is a projection. Backing offsets are not identity.

PAGING prepares immutable frame bytes and admits writeback pending only
after exact identity, length and digest checks. No persistence or eviction
promotion is possible until a native durable backend is integrated.
UNPAGING checks MAGAZINE and BOOK commitments before BINDER recovery.
BANKED accounting uses existing BOOK archive and MAGAZINE manifest extents;
subtotal excludes outer metadata, seals, page-table persistence and disk
allocation overhead. cGMPx qualification fails closed.

Proposed fixtures cover duplicate identity, overlapping allocation, lookup,
writeback and blocked eviction. Hierarchy roundtrip, malformed hierarchy,
account overflow, native storage and CTest registration/execution remain
outstanding. Template adapters have not been compiled or instantiated in
native qualification. No canonical LOT assigned. No prior schema changed.
RELEASE HOLD.
