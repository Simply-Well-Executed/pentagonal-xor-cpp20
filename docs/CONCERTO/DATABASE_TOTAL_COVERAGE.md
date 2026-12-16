# CONCERTO database total coverage
SPDX-License-Identifier: 0BSD

Stacked on PR #451 exact head d0483b3f7f6a5aadeb3f322644ab206b7669f172; PR #448 source reviewed at 70d6f1f2f026e4c89d99c8eba2fc17f3d3cf2ca5. No changes to either source branch.
CONCERTO PERIOD/PHASE and MODEL_COORD, SLACKLINE CLOCK/PERIOD and TIMECULTURA ALLOCATION remain authorities. Preserve elapsed seconds + femtoseconds, origin, source, revision, protocol and calendar-specific coordinate; projections never replace identity or transaction order.
ISLAND 768, CIESTA 384, GREGORIAN fixed 365, COMPRESSED 60 modeled days; MODEL_LUNAR32 32, QUARTERPHASE 8, YEARICLE 384, YURGUL configurable span. SYNODIC_REFERENCE and TROPICAL_REFERENCE are approximate reference periods, not civil dates. China schedule is unresolved: require explicit versioned schedule and provenance; never substitute MODEL_LUNAR32 for Chinese lunisolar dates or assume a work schedule. Gregorian civil leap rules and 400-year cycle separate from fixed duration.

Estimated 18 work batches (planning coordinates, not canonical LOT IDs):
01 inventory all database schemas, adapters, PR dependencies and source heads
02 canonical elapsed/temporal coordinate contract and exact roundtrip
03 Gregorian civil date and leap rules; explicit origin/time-scale
04 China schedule import/validation, leap month or work schedule definition as supplied
05 ISLAND/CIESTA/COMPRESSED, QUARTERPHASE/YEARICLE/YURGUL exact projection
06 rational reference phases and SLACKLINE remainder conservation
07 TIMECULTURA/YINYANG allocations, voluntary scheduling and source identity
08 BINDER/BITTPARING/BANKED/BACKCAP canonical temporal serialization
09 COMPARTMENT/BOOK/MAGAZINE and MPEGi payload metadata
10 ROSÉ/ONE LOT MPEGb/MPEGp routing and temporal indexes
11 REEL_TIME/MEMORYGON/FUDGEMEAL/SUPERPINE transaction/WAL/REDO/UNDO
12 PAGEFILE/THAIZARKEEPERS 4GiB/4096 storage and recovery
13 DIMEPIECE chain historical payloads and temporal provenance
14 MPEGf/BLOCKCHAIN composite/envelope/ATOMIC storage versioned sidecar
15 query/range/order/index and migration compatibility across databases
16 accounting, traffic and graphics/document consumers where inventory establishes relevance
17 SILVERHAND/COREAO regression, interruption, overflow and coverage reconciliation
18 exact-head native MSVC C++20/CTest qualification and independent receipts

Coverage denominator is discovered schema x operation x supported domain matrix; each cell requires implementation, source reference, fixture, actual native evidence or justified not-applicable. Missing/contradictory cells block release. No invented percentage. Existing wire schemas frozen; new versioned sidecars/adapters only. 0BSD, STD-free, offline native, no new workflow, no prohibited languages, no merge, no destructive changes. RELEASE HOLD.
