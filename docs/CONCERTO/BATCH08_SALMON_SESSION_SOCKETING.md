# CONCERTO Batch 08: SALMON, SESSION, SOCKETING
SPDX-License-Identifier: 0BSD

Baseline 35e2d64326eade7d1351325a94e16ebbf97a9a1a. User-selected vocabulary.
SALMON is the bounded immutable caller-owned byte view; SPAN remains an alias.
SESSION binds ordered catalog entries, count, independent anchor and SALMON.
SOCKETING is the catalog-inclusive account produced by socket(session,payload,out).
No new wire schema, allocation, network socket, physical archive creation or
persistence. Existing inspect/locate/account remain compatible. All verification
continues through WIRE_STREAM, CATALOG_WIRE, BINDER and DOGMA/BANKED/BACKCAP.
Archive extent = 168 + 416*n + SESSION bytes + external payload bytes.
External payload contents not authenticated. Missing anchor HOLD; invalid stream
REJECTED; output preserved. Domain validation still separate. Existing regression
extended; no target count change. Native MSVC and CTest unverified. RELEASE HOLD.
