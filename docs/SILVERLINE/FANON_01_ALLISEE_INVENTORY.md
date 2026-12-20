<!-- SPDX-License-Identifier: 0BSD -->
# FANON.01 / ALLISEE discovery inventory
RELEASE HOLD. Reviewed PR453 head 8302dce5fbbe0411ed2b7403b70def3d12462c68, base 9c992c09325ddab8a4c0e1d5bc79857b27cc10c5. R03 candidate closeout blob 6408d07d0416b290d0b8e92300a4c77a969e27a9 remains unchanged. FANON is a proposed exploratory classification, not a DOGMA amendment or automatic CANON promotion. This is an additive inventory, not a new release gate waiver.
## Scope and provenance
GitHub changed-file inventory returned 116 paths, including ANNUM, BIOMIZZ, KINGCHARLES, HAODA/UNiCORN, MEMORYGON, ZED, LAW_POWER, STAGGERED_RADIAN_CASCADE and SILVERLINE records. Selected source files below were read at the exact reviewed head; filenames alone are discovery pointers, not implementation proof. Conversation-origin claims are distinguished from source-derived findings. Entire repository, earlier PRs, and historical conversations have not been exhaustively searched.
## New user directive: memory custody and staggered storage
User proposed one direct I/O binding thread per logical 4 GiB bank, including main if main binds; delegate the sole FOUNDATION binding to a memory manager rather than main. With two banks, two direct binding workers may be admitted. Preserve main-loop progress through manager failure. Consider paging, swapping, disk latency and fragmented rotational media; use tidy but staggered Tetris-like partitions and reverse nested seal traversal. Preserve this as a proposed application-level policy, not an operating-system or hardware fact.
- Logical bank count is not a hardware limit on thread count or concurrent memory access. Resident memory access does not inherently require swap or disk I/O. Page translation is not synonymous with page faults. SSD latency, bandwidth, queue depth, endurance and write amplification remain variables.
- A worker thread crash may terminate the entire process or corrupt shared state. Thread separation supports scheduling isolation only; fault containment needs explicitly scoped errors, or a separate process and IPC with independent recovery. All participating processes and buffers must be counted within the agreed application aggregate 4 GiB envelope; define OS overhead accounting separately and explicitly.
- Proposed one binding owner per bank is distinct from reader leases. Main should issue bounded requests, use immutable snapshots, avoid unbounded waits and retain last verified state; no claim of uninterrupted progress during process/system failure.
- For hypothetical 4200 RPM HDD (interpretation of user phrase 4200K RPM), one revolution = 60/4200 s = 1/70 s; mean rotational latency under uniform arrival = 1/140 s, before seek and transfer. Exact device and RPM unverified. Do not infer physical sector placement from logical addresses or bit contents. All-one data is valid; occupancy is separate metadata.
## Source-grounded gap ledger
| ID | Source namespace/path | Observed implementation | FANON or unresolved acceptance |
|---|---|---|---|
| F01 | MEMORYGON_ORIGIN ae2b33a9fd5b0123efc791d2b6237a35741e8c8d | 4 GiB bank, 4096-byte page, up to 8 banks | Exclusive binding thread policy not present |
| F02 | MEMORYGON_GLITZYTING 79ef9e3458c9ce5fbcedbf77e4d1b5aeea5b097b | Sparse per-bank vaults, external serialization | No bank-thread identity enforcement or parallel ownership protocol |
| F03 | MEMORYGON_TUCKEDINJEWEL 15f232b27e5f9e75d243c36bca6e7e4bb532c1ce | Private backing, checked tokens, multiple reader leases | Distinguish exclusive binding owner from reader identities |
| F04 | MEMORYGON_UNIFIED 0ab5e16b6bb37fd7069e8ff987935c5eae76d15c | One owner, one staging object, accounting snapshot | Dedicated manager, queue backpressure, fault containment, global reservation |
| F05 | MEMORYGON_PENTAGONSTAR 6790725e1223d91d5ad63624834419ee969c452e | Five names, bit/KiB coordinates, 64 GiB exploration opt-in | No sixteen-bank directory; sector/subbank/row geometry unspecified |
| F06 | UNICORN::PARTITION_XY 2ab9585757e03feb05c775cc092b14b48a8a1429 | Two private spatial FIFO lanes, serialized group barrier | Tetris allocator, explicit stagger map and independent scheduling absent |
| F07 | UNICORN::BUMPMAPPING_JOURNAL 0a591fc4e5565ea8a2dcc860f9a265dc28f4d31f | Canonical 160-byte events; verified prefix; modeled recovery | Native durable manager restart and nested seal/recovery integration |
| F08 | LAW_POWER::CASCADE e5c68638d56ba1a0c849934734a63366d7385314 | Exact rational cross-pair cascade; symbolic TAN | Not a storage placement algorithm; no implicit reuse |
| F09 | docs/CONCERTO/ANNUM.md c121d8700d992f8e150217cc4c28895e263145d0 | UTC calendar anniversary gate, direct consumer admission | Root provenance, chained forecast admission and actuarial consumer audit |
| F10 | docs/SILVERLINE/BIGLOT_B06_QUALIFICATION_R03.md aadb2f971092ee1bb709f4eeba7ab6ff260f0581 | Older qualification gaps and five logical lanes | Flight pool migration, exact resource/traffic receipts, guard capacity |
## Conversation-origin discovery pointers
PENTAGONSTAR geometry and five-face secondary lifecycle; BITBROTHER generalized operators; KILOBYTESISTER independent lifecycle; ZRF generalized coefficients; SMURF eight-role execution; JAUNDIS and DIFFERFRANCE dimensional definitions; RETREAT typography; RASTER23D; FEARYAMID sixth CLOCK face; ALLISEE database/presentation relationship; SHAWTAN geometry; AEREATH physically grounded constraints; BooleanSTAR multi-face reconciliation. These require original source/intent retrieval and claim-level disposition; absence from this PR changed-file list does not establish absence from repository.
Additional discovery pointers from changed-file inventory: BIOMIZZ and KINGCHARLES valuation/simulation, GLONASS_ZED geometry/block999, PANCAKE_T3, QUARTERBACK, PREBREKKI, RASTER_PIPELINE, TX_RING, SLIDING_TINGZING, HLINE, USCODE_TOPOLOGY. Contents not individually audited here; no inferred implementation or legal/scientific validity.
## Proposed binding policy table
| Face | Logical banks | Maximum direct owner bindings under proposed rule | Main |
|---|---:|---:|---|
| FOUNDATION | 1 | 1 | coordinator, no bank binding |
| FOREFATHER | 2 | 2 | coordinator, no bank binding by default |
| LOVENEVERENDS | 4 | 4 | coordinator |
| DONTSTOPFEELING | 8 | 8 | coordinator |
| BEGINAGAINAGAIN | 16 | 16 theoretical only | coordinator |
No requirement to launch maximum workers. Actual available processors, resident budget, storage queues and workload determine admission. Preserve 32 GiB current logical ceiling and 4 GiB aggregate runtime ceiling; 64 GiB remains exploratory.
## New discovery work
FANON.01 inventory addressed at initial scoped review level. FANON.02 atomic claims: bind/release generation, bounded queue, main-loop deadline, owner failure and restart, resident/soft-fault/hard-fault paths, HDD seek/rotation/transfer vs SSD measurements, independent occupancy bitmap, reversible nested address/SEAL hierarchy, reverse traversal without changing data identity. FANON.03 group into modules; .04 contradiction/dependency analysis; .05 exact mathematics; .06 independent history/source reconciliation; .07 dispositions; .08 validation queue. No new code or test execution in FANON.01. Canonical R03 remains 22/22 candidate coverage only; native qualification open. No main, frozen branch, workflow or prior ledger changes.
