# Batch 08 supplement: activity and travel profile provenance
SPDX-License-Identifier: 0BSD

Baseline 8bacd295211d642c1e0fa42105af1a7231697910.
Existing 160/352/416-byte formats unchanged. New distinct profile schema
0x435450524f460001 with explicit activity/travel kind. 32-byte header,
160-byte temporal frame, 128-byte interleaved/folded metadata, followed by
64 bytes per rational (256-bit numerator and denominator, interleaved
64-bit limb pairs, canonical reduced nonnegative finite values).
Activity: 288 x 5 rational values, 92480 bytes. Travel: 288 x 1, 18752 bytes.
Metadata retains subject/source/revision/authorization and purpose/config
or travel scope/phase. Travel scope origin and protocol must match day basis.
Independent frame digest mandatory; caller verifier required on both encode
and decode; authorization identifier is not consent by itself. No scheduling
actuator. Travel and activity independent. No inference from activity to demand.
Activity inspection and YINYANG single-profile aggregation re-run on decode.
Exact five-minute conservation; travel phase wraps within nominal day.
BANKED/BACKCAP counts one profile per member, external seals excluded.
Fixture includes missing/denied authorization, digest mismatch, re-sealed
invalid rational, travel phase wrap, origin mismatch and capacity checks.
No native execution; stack footprint of large profile workspaces requires
native qualification. No physical database attachment or durability claim.
Batch 08 source-level profile serialization gap addressed; Batch 09 hierarchy
attachment next. Authoritative China data and full native qualification open.
RELEASE HOLD.
