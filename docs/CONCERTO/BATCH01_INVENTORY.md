# CONCERTO database inventory: work batch 01
SPDX-License-Identifier: 0BSD

Source baseline: PR #452 starting head bb651e964c5dbb830a7cce41255c0806cb166205.
Recursive GitHub tree response: 2709 entries, 2611 blobs, truncated=false. BATCH01_TREE_BLOBS.tsv records all returned blob paths, object identifiers and modes. BATCH01_CANDIDATES.tsv is overlapping filename-based triage: 609 unique blobs, including 264 under shared/native/include/src/JSTAR. No file content or native execution inferred from a name. Unmatched blobs remain unclassified, not excluded from coverage.

| Family | Candidate blobs | Source-directory candidates | Planned batch |
|---|---:|---:|---:|
| Temporal |35|21|02–07|
| ALLISEE |82|49|09,11,15|
| Serialization |17|11|08|
| Hierarchy |21|16|09|
| Routing |15|8|10|
| Transaction |56|24|11|
| PAGEFILE |95|41|12|
| Custody |112|49|13–14|
| Query |54|23|15|
| Consumer |71|45|16|
| Qualification |144|29|17–18|

Counts overlap; do not sum them as a coverage denominator.

## Source-level spot checks at exact baseline
- shared/ALLISEE.hpp d41ac0da7f3e66562e0683a6d8b73cb19dddbcfc: CLOCK face, snapshot/revision shortcut, BLOB_TYPER with missing/SQL_NULL/present distinction. Preserve identity and null semantics.
- shared/ALLISEE_ODBD.hpp 25c4e9494778bedd8941804a49fefe79c1e0bc56: session/epoch/sequence/snapshot/revision/object and output format. Temporal projection cannot replace request identity.
- shared/ALLISEE_LOT21_WAL.hpp 84b5e1d33d5417dca5ec7eb5d0df8c160979a1c2: 704-byte intent/result wire, explicit recovery statuses. Versioned sidecar only.
- shared/GLONASS_COOKING11_T_REEL_TIME.hpp a65f268cd60dc995466556877b03bd534ebc3fcb: BEGIN/STEP/SAVEPOINT/COMPENSATE/COMMIT/ABORT. Preserve transaction order separately from time.
- shared/FEARYMID_KADGEAR_WAL_V2.hpp aba1a184305e43b07d18cd02e67a319a5b886596: compact V2 history, MEMORYGON, native write disabled. No promotion.
- shared/PRINTEXAS_Q_DURABLE_MANIFEST.hpp 95e7c76b1635f5c1d10a1065caee2041805d8dea: native readback report; temporal sidecar must not replace document custody.
- shared/TIMETHARVING.hpp 5d99d364ab90bbe3b0657428ec1b1f54d13a1daa: key, protocol, clock source, clock, explicit presence; preserve existing stamp format.
- shared/YINYANG.hpp 1ec36ad6ec66bf145d17d49421219d17080be950: 288 slots, profiles/demand/capacity, rational allocation. No compulsory schedule.
- shared/ZODIARA_EVENT_QUERY.hpp c4044b90b29f35cf5f069b15aeb73556d970cc2a: historical/live mode, stale status. Separate event time, observation time and query scope.

## Acceptance and remaining gaps
Tree inventory recorded; semantic classification and schema/operation/domain matrix not complete. No numerical coverage percentage. China schedule remains unresolved. PR #451 inherited head d0483b3f7f6a5aadeb3f322644ab206b7669f172 and PR #448 reviewed head 70d6f1f2f026e4c89d99c8eba2fc17f3d3cf2ca5; merge dependency remains unresolved. No source branch changes. Batch 02 may proceed as proposed common contract; it must not claim total coverage. Native MSVC and CTest unverified. RELEASE HOLD.
