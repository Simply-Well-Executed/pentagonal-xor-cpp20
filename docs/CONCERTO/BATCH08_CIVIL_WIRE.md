# Batch 08 supplement: civil epoch and imported schedule wire
SPDX-License-Identifier: 0BSD

Baseline 68561326df28cea0561ff6fb170e3e066bab9755.
Preserve existing 160-byte temporal and 352-byte period schemas unchanged.
New 416-byte sidecar: 32-byte header, embedded 160-byte temporal frame,
192-byte BITTPARING/ZIPPER coordinate body, 32-byte schedule digest slot.
Gregorian epoch date/source/revision and derived civil date/subday retained.
Imported schedule adds kind, schedule/source/revision/protocol/jurisdiction,
row/day/year/month/intercalary/work labels and independently retained
table digest. Gregorian-only schedule fields and digest are canonical zero.
External epoch and table are required for reconciliation; table content is
not embedded. Outer seal covers the whole frame; derived inner seal is not
independent evidence. Decode reconstructs canonical bytes, including reserved
fields, and rejects discrepancy even if re-sealed. No inferred China dates.
BANKED/BACKCAP extent = 152 + 768*n + existing payload bytes for one
416-byte sidecar per member; excludes external seals/table storage.
Publishing residual from BIOMEASUREMENTS_P is not payload bytes.
Fixture covers leap day, wrong epoch revision, missing commitments, synthetic
work schedule, changed source table, 416 single-bit positions, re-sealed
digest alteration, and archive limits. No native execution. Activity/travel
provenance serialization and actual database attachment remain open.
RELEASE HOLD.
