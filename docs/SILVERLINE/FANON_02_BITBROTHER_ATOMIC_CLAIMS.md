<!-- SPDX-License-Identifier: 0BSD -->
# FANON.02 / BITBROTHER atomic claims
RELEASE HOLD. Reviewed PR453 head 59670dac884557b37ffa851412c5fa1ba63561a5, base 9c992c09325ddab8a4c0e1d5bc79857b27cc10c5. Parent FANON.01 inventory blob dd4b0e225dacc19dfa572707a1d670c7247a71f1. No CANON promotion, DOGMA amendment, runtime change or native qualification. All proposed acceptance tests below are unexecuted.
## Sources and classification
User directive: one direct binding thread per logical 4 GiB bank, main preferably delegates, two banks permit two binding workers, consider staggered storage and reverse nested SEAL traversal. This is application policy, not a hardware constraint. Exact-head readback: shared/GLONASS_MEMORYGON_GLITZYTING.hpp 79ef9e3458c9ce5fbcedbf77e4d1b5aeea5b097b (external serialization, sparse vaults); shared/GLONASS_UNICORN_POINTERS_MEMORYGON.hpp 41dbf8621aec571759cb6a30dc4ca5eecef3f972 (owner/generation/slot token, reader serial, retire/recycle gates); shared/GLONASS_MEMORYGON_PENTAGONSTAR.hpp 6790725e1223d91d5ad63624834419ee969c452e (bit coordinates, exploratory 64 GiB). Existing tokens are logical labels, not authenticated thread identities.
## Atomic claim register
Each A-ID is one requirement or hypothesis, not one new scheduling lot. P=proposed policy, M=exact model mathematics, E=empirical question, G=existing gap. A test oracle is a proposed criterion, not a result.
| ID | Type | Atomic claim | Proposed acceptance / falsifier |
|---|---|---|---|
| A01 | P | At most one live direct binding per bank | second concurrent bind rejected; original token unchanged |
| A02 | P | One binding worker owns at most one bank | same worker cannot bind second bank until release |
| A03 | P | MAIN has no direct binding in default profile | reject MAIN bind; permit bounded request submission |
| A04 | P | Binding identity includes arena, bank, worker session, generation | wrong field rejected; no reliance on reusable OS thread ID alone |
| A05 | P | Release requires quiesced in-flight work and readers per existing lease contract | active request prevents reclamation; stale token cannot release new owner |
| A06 | P | Restart advances generation, never wraps or reuses retained token | max generation HOLD; pre-restart token rejected |
| A07 | P | Reader leases remain distinct from binding authority | multiple valid readers do not increase direct owner count; no mutable pointer escape |
| A08 | P | Bounded mailbox with backpressure | full queue rejects/defer without dropping admitted request or blocking main indefinitely |
| A09 | P | Main loop consumes last verified snapshot during recoverable manager outage | injected stall/failure retains revision; stale status explicit; deadline measured |
| A10 | E | Thread delegation limits handled delay, not arbitrary process crash | compare handled failure, stalled worker and isolated process death; no guarantee for system crash |
| A11 | G | Separate-process manager requires IPC, supervision and independent recovery | terminate test manager in isolated fixture; recover verified prefix; reject old session replies |
| A12 | P | All participating application allocations share one 4 GiB admission authority | cap exact accepted, cap+1 rejected, simultaneous reservations cannot oversubscribe; OS cost scope explicit |
| A13 | M | Binding maximum equals admitted logical banks under policy, not hardware thread capacity | 1/2/4/8/16 theoretical; 16 exploration only; no mandatory worker count |
| A14 | E | Resident access, soft fault, hard fault and explicit storage I/O are separate paths | native counters plus workload identity; do not classify every translation as disk I/O |
| A15 | M | 4200 RPM mean rotational wait under uniform phase is 1/140 s | exact rational, seek and transfer excluded; device rate hypothetical |
| A16 | E | HDD placement and request order affect latency | compare contiguous vs fragmented logical extents with controlled cache/queue; physical mapping unknown |
| A17 | E | SSD removes rotational wait, not storage bottlenecks | observe queue depth, latency, throughput, write amplification where supported |
| A18 | P | Allocation state independent of payload bits | all-zero/all-one/random pages with identical occupancy metadata yield same allocation decision |
| A19 | P | Staggered placement is reversible and collision-free | exhaustive bounded bijection, inverse, range rejection, no data mutation |
| A20 | E | Staggering may improve or degrade locality depending on media and workload | compare against contiguous and first-fit baselines; report both directions and fragmentation |
| A21 | P | Nested SEAL coordinates preserve canonical bit identity | checked split/join, boundary/overflow fixtures; no physical sector claim |
| A22 | P | Reverse traversal is an enumeration, not an address rewrite | each valid coordinate visited once, reverse is exact reverse of selected forward order |
| A23 | P | Nested seals bind namespace, coordinate, generation and payload evidence | wrong parent/child/generation rejected; checksum not authentication |
| A24 | G | Durable relocation requires staged intent, verified copy, commit and recovery | interrupt each transition; no duplicate live ownership, old or new verified state only |
## Candidate geometry (assistant-selected, exploratory)
Use existing 20 page bits within each bank; propose 4 subbank bits + 8 row bits + 8 logical sector bits, one logical sector per 4096-byte page in this model. Sector here is an application label, not physical disk geometry. Do not add an extra page-index field: that would double count. page=(subbank<<16)|(row<<8)|sector. Inverse extracts the three fields. Existing bit offset = 8*byte+bit. For a candidate stagger mapping within each row, physical-slot label=(sector+row) mod 256; inverse=(slot+256-row) mod 256; subbank unchanged. This is a reversible placement permutation, not a filesystem allocator or guarantee of disk contiguity. Canonical page ID remains independent of placement. Reverse enumeration of a fixed range uses i=N-1-k, for 0<=k<N; empty range rejected or explicitly represented, no unsigned underflow. A later allocator must separately track occupancy and extent length and prove relocation atomicity.
## Dependency and evidence custody
A01-A07 precede any binding adapter; A08-A12 precede asynchronous/native fault tests; A13 preserves current 32 GiB logical design; A14-A17 need measured media evidence; A18-A24 precede any placement mutation. No test may use physical disk damage, live production data, forced system crash, or unapproved toolchain. Use bounded fixtures then approved isolated native MSVC C++20 tests. 0BSD only, offline/native, 4096-byte pages, aggregate application ceiling 4 GiB. No assumption of disk access on every RAM load, hardware bank/thread equivalence, or fault immunity.
FANON.02 decomposition addressed for the new MEMORYGON cluster only: 24 atomic claims, not 24 verified requirements. Other FANON.01 discovery pointers (JAUNDIS, DIFFERFRANCE, RETREAT, RASTER23D, FEARYAMID, ALLISEE, ZRF, SMURF, SHAWTAN, AEREATH, BooleanSTAR, ANNUM, BIOMIZZ/KINGCHARLES and remaining inventory) remain open for source/intent review; do not infer absence or completion. FANON.03 next: module grouping and dependency ownership, including deferred pointers. R03 22/22 candidate coverage unchanged. No existing source or ledger edits, no main/frozen-ref writes, no release waiver.
