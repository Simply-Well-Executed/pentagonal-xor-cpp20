<!-- SPDX-License-Identifier: 0BSD -->
# FANON.03 / KILOBYTESISTER module topology
RELEASE HOLD. Reviewed PR453 head 483c45079ed7f7aa36b3725f9e01b25e09032f7c, base 9c992c09325ddab8a4c0e1d5bc79857b27cc10c5. FANON.01 blob dd4b0e225dacc19dfa572707a1d670c7247a71f1; FANON.02 blob 15505610d23b5b78fbac947c85b37483f295c498. Proposed module grouping only. No CANON promotion or DOGMA mutation.
## Primary module register
All A-IDs refer to FANON.02; each has exactly one primary module. Cross-module dependencies are references, not duplicate obligations. Names below are proposed engineering boundaries, not existing header names or exclusive personal authority.
| Module | Primary claims | Count | Responsibility | Existing candidate anchors | Dependencies |
|---|---|---:|---|---|---|
| K01 MEMORYGON_BIND | A01-A07,A13 | 8 | Bank binding, session/generation, leases, admitted capacity | GLITZYTING, POINTERS_MEMORYGON, PENTAGONSTAR | none |
| K02 FOUNDATION_BUDGET | A12 | 1 | One aggregate reservation authority, host and IPC overhead | MEMORYGON_UNIFIED, ORIGIN | none |
| K03 MAIN_MAILBOX | A08-A10 | 3 | Bounded requests, backpressure, immutable verified snapshot, independent cadence | TX_RING, HERTZMARK | K01,K02 |
| K04 TETRIS_PLACEMENT | A18-A20 | 3 | Independent occupancy, reversible slot permutation, locality experiment | PARTITION_XY, PENTAGONSTAR | K02,K05 |
| K05 SEAL_CUSTODY | A21-A23 | 3 | Canonical split/join, reverse enumeration, nested identity | PENTAGONSTAR, TUCKEDINJEWEL | K01 |
| K06 RECOVERY_MANAGER | A11,A24 | 2 | Process isolation candidate, IPC generation, durable relocation and restart | DURABLE_PREFIX, BUMPMAPPING_JOURNAL | K01,K02,K03,K04,K05 |
| K07 NERD_STORAGE | A14-A17 | 4 | Resident/fault/storage paths and HDD/SSD controlled measurements | NERD_BENCH_PAIRED, OCTAPLEX_GUARDED | K02,K04 |
Total 24 distinct primary claims. Suggested topological order K01,K02,K03,K05,K04,K06,K07; K06 and K07 may proceed independently after their prerequisites. K04 static mapping does not depend on durable relocation implementation; K06 owns relocation publication. K03 uses an abstract outage/reply contract and does not depend on the K06 native process implementation, avoiding a cycle. K07 baseline experiments may be designed earlier; comparative placement measurements require K04.
## Source readback and reuse boundaries
At reviewed head, shared/GLONASS_UNICORN_DURABLE_PREFIX.hpp blob 11ec04d6b6572078cea43fef49e4ab17a4d1c77e provides a four-record simulated store, CRC64, write/flush/readback model and prefix recovery. It does not provide OS durability, process restart or authenticated custody. Its single-generation prefix rule needs explicit restart/epoch handoff design before K06 integration.
shared/GLONASS_UNICORN_TX_RING.hpp blob 816ce5b8aaa9712d11ca74f2ed5001066a432e90 supplies bounded FIFO tickets, backpressure and serialized consumer logic, not a thread-safe mailbox or IPC queue. Its 10 ms timing target is not a measured main-loop deadline and must not be inherited without a defined workload.
shared/GLONASS_UNICORN_HERTZMARK.hpp blob 6ab05f6bdb0dbfdbeb31cdcaeca1be47b619afce has independent input/simulation/presentation/network cadence and caller-supplied adaptation observations; no memory-manager lane or real scheduling guarantee. Preserve existing four lanes; memory service cadence is a separate proposed interface.
## Proposed interface boundaries
K01 owns binding token (arena, bank, worker session, generation), never raw escaped pointers; a reader lease remains separate. K02 owns reservation ID, disjoint category charges, reserve/commit/release and rejection without mutation. K03 owns request ID, deadline, session, expected revision and bounded result status; MAIN never waits indefinitely or acknowledges stale replies. K05 owns canonical coordinate and seal identity; K04 owns placement mapping and independent occupancy metadata, never changes canonical address. K06 owns transaction ID, old/new verified placement, durable intent and restart epoch; publish only after verified recovery contract. K07 owns workload, device/media class, clock source, cache state, queue depth and raw latency/throughput receipts, never policy promotion by benchmark alone.
Separate process isolation is exploratory: budget IPC duplication, control state and restart overlap before launch. At FOUNDATION one binding worker plus nonbinding MAIN is allowed by proposed policy; two logical banks permit at most two direct owners but do not imply 8 GiB resident allocation. No arbitrary worker termination in production; isolated test process only.
## Deferred discovery grouping
These IDs are routing groups for FANON.01 discovery pointers, not atomic claims or new canonical lots. Source/intent review remains required.
| Group | Discovery pointers | Review dependency |
|---|---|---|
| D01 geometry and logic | PENTAGONSTAR secondary geometry/lifecycle, BITBROTHER generalized operators, KILOBYTESISTER lifecycle, BooleanSTAR, GLONASS_ZED geometry/block999 | exact definitions and historical source |
| D02 execution and evidence | ZRF coefficients, SMURF eight-role mapping, SHAWTAN geometry, AEREATH physical constraints | distinguish math, runtime evidence and scientific claims |
| D03 dimensional models | JAUNDIS, DIFFERFRANCE, RETREAT typography, STAGGERED_RADIAN_CASCADE | recover original intent and units; no physiological inference |
| D04 graphics/database | RASTER23D, FEARYAMID CLOCK, ALLISEE, PANCAKE_T3, QUARTERBACK, PREBREKKI, RASTER_PIPELINE, TX_RING, SLIDING_TINGZING | existing topology and layer interfaces |
| D05 forecast/valuation | ANNUM, BIOMIZZ, KINGCHARLES, HLINE | lineage, forecast vs valuation, consumer audit |
| D06 remaining references | USCODE_TOPOLOGY, LAW_POWER, remaining changed-file inventory | source review; symbolic models not legal authority |
D-groups remain open; not all source files or historical conversations inspected. FANON.06 must recover exact provenance; FANON.04 records conflicts and dependencies without silently resolving user intent.
## Acceptance and sequencing
Each module needs bounded deterministic fixtures, rejection invariants, resource accounting, exact source identity and independently observed native evidence before promotion. Proposed geometry 4:8:8, stagger permutation, exclusive owner rule and process isolation are not established implementation. No code written or tests run in this lot. Preserve 0BSD, native/offline MSVC C++20, 4096-byte pages, aggregate 4 GiB runtime policy, 32 GiB current logical capacity, 64 GiB exploratory only. FANON.03 initial grouping addressed; FANON.04 next BooleanSTAR contradiction and dependency review. R03 22/22 candidate coverage unchanged. No main/frozen-ref/workflow edits, no release waiver.
