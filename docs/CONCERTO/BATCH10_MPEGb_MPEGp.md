# Batch 10: D08 ROSÉ MPEGb / D09 ONE LOT MPEGp
SPDX-License-Identifier: 0BSD

Baseline 561158cdec6fdf5941fb4762522385036700a843.
D08 explicitly binds an existing ROSÉ area and ONE LOT PR/LOT route
to magazine and book keys and magazine slot. Reuses MPEGi attachment
with independent magazine, book, payload manifest and SESSION anchors.
D09 projects a route into ordered index descriptors. Existing ONE LOT
roster remains unchanged (36 historical partitions, no new LOT IDs).
One route per partition in this version; duplicate full BOOK keys
rejected to prevent duplicate accounting. Counts are index measurements,
not physical archive sizes. Payload and temporal sidecar bytes separate.
Commitment schema 0x43544d5047500001: LE64 schema/count, then 15 LE64
fields and four SHA256 seals per entry. Independent index seal required.
Index verification alone is not source verification; repeat D08 route
against actual sources. No native qualification or durable persistence.
Synthetic fixture uses existing historical PR451/LOT0 only as a test
coordinate; no real source association or status mutation implied.
No workflows or foreign language files changed. RELEASE HOLD.
