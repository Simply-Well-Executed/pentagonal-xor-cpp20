# Batch 08 supplement: mixed temporal wire catalog
SPDX-License-Identifier: 0BSD

Baseline 5476f36a3efeac1d6fb7d6b0a308f5d038c8b317.
Seven route kinds across the five existing physical extents; no schema mutation.
Descriptor carries kind, external record/revision, exact extent, SHA256 seal.
Header routing checks schema, kind, lengths and embedded BINDER link.
Inspect checks independent descriptor seal; it does not authorize a profile
or validate derived coordinates. Caller must run existing domain decoder.
Manifest commitment is LE64 schema/count followed by ordered 64-byte
descriptors (four LE64 words and 32-byte digest). No sort or deduplication.
Duplicate external record/revision rejected in this one-sidecar-per-member
catalog. Multiple sidecars per datum need separate future association rules.
Mixed BANKED/BACKCAP plan = 152 + 352*n + sum(sidecar extents) + existing payload.
Catalog itself (16+64*n), external seals and enclosing storage excluded
unless supplied as existing payload. No confusion with Publishing residual.
Synthetic fixture exercises three mixed formats, ordering, duplicate links,
same-size kind substitution, corruption and missing manifest commitment.
No native tests executed. Actual D07 attachment belongs to Batch 09.
RELEASE HOLD.
