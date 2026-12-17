# Batch 09 D07 MPEGi: COMPARTMENT / BOOK / MAGAZINE
SPDX-License-Identifier: 0BSD

Baseline e4d942750cdf097f0e7ec6497e105d03b368afb0.
First attachment adapter: complete BOOK metadata and payload manifest
independently anchored; optional independently anchored MAGAZINE
membership; authenticated SESSION. One sidecar per BOOK page in original
order. BINDER link = datum, book revision for this adapter; full four-word
embedded temporal key must match compartment. Existing stamped pages
must agree with sidecar stamp. NONE pages may have explicit absence.
Original offsets, payload seals and metadata are not rewritten.
Payload bytes themselves must be verified separately via BOOK::PAYLOAD.
Outer domain projections and profile authorization remain separate.
No physical archive emission, new wire schema, or persistence.
Synthetic fixture exercises attachment, magazine membership, missing
anchors and resealed mismatched full key. Native qualification pending.
RELEASE HOLD.
