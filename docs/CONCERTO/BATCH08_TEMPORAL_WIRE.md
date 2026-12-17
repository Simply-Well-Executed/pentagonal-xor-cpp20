# CONCERTO batch 08 canonical temporal serialization
SPDX-License-Identifier: 0BSD

Baseline 5942bd8b6c8954496027d87c316840ba8f738c91.
New independent versioned 160-byte temporal sidecar; existing schemas unchanged.
32-byte LE64 header (schema, external record, external revision, body extent).
16 fixed U64 words (14 meaningful, two reserved zero) encode full datum identity,
source/revision/role, origin/clock source/protocol/scale, seconds/femtoseconds,
presence. Each word is reversibly interleaved using BITTPARING on two 32-bit
halves, then existing BINDER ZIPPER folds the whole 128-byte body.
Independent SHA256 commitment and external LINK required at decode.
Explicit absent record roundtrips; serialization EXACT is distinct from
temporal assess HOLD. No native padding, rounding, implicit origin or compression.
BANKED member bounds and BACKCAP archive accounting include additional
160 bytes per member; external seals and any additional enclosing framing
not included in this measurement. No physical length or durability claim.
Fixture covers maximum U64 seconds, last femtosecond, deterministic re-encode,
single-bit mutation of every byte, wrong link, truncation, absent timestamp,
invalid absence and accounting limits. No fixture execution performed.
Only canonical elapsed record serialized here; denomination/rational views
remain derived from separately retained period definitions. Their own
versioned wire records and activity/travel provenance bindings remain open.
Batch 09 BOOK/MAGAZINE/COMPARTMENT integration next. RELEASE HOLD.
