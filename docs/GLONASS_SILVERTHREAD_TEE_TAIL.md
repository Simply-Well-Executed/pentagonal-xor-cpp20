# GLONASS SILVERTHREAD / TEE_TAIL
SPDX-License-Identifier: 0BSD

Status: EXPLORATORY candidate; RELEASE HOLD; native MSVC NOT_TESTED.
Base source: aab2ac7fc67ec5301392e1ae5d887e92171b5d2b.
SILVERTHREAD_02.hpp supplies the precedent of recomputing witnesses from source data.

Source reference: user-supplied Linux Forensic Artifacts infographic credited
to Dan Nanni (study-notes.org), discussed 2026-12-10. No image or verbatim
catalog reproduced; source rights not independently verified.

Scope: authorized defensive forensic evidence, not a grant of trust.
Artifact families: system/kernel, authentication/user activity, network,
storage, application and persistence. Distribution-specific availability
must be established before collection. Missing artifacts are not proof of
absence of an event. Sensitive logs and credentials require access controls,
minimization and retention policy. No collection from this environment.

Model: fixed-size records with source, lineage, custody, generation,
sequence, offset, length, transition and exact payload bytes. TEE duplicates
a source stream; TAIL observes new records. A copy is not a new observation
of the underlying event. Distinct custody IDs are labels, not proof of
independent administration. VERIFIED means only matching bounded supplied
records with declared freshness; it does not certify authenticity, complete
capture, independent corroboration or trustworthy persons. CORROBORATED
and UNVERIFIED are reserved states in this initial reference.

Rotation transition and contiguous coordinates are checked against supplied
records; unseen truncation or omitted source events cannot be detected by
this model alone. START is restricted to sequence/offset zero for the fixture.
Production requires file identity, rotation manifests, cursor/checkpoint
custody, externally anchored digests, independently controlled storage,
durable acknowledgment and reconciliation of missing or duplicated events.
Freshness is a caller claim, not measured time. No hardware TEE claim.
No live tail, tee, shell, network, cryptographic or disk backend supplied.

Compile-time fixtures: same custody, distinct custody labels, stale,
changed bytes, offset gap, sequence gap, invalid rotation, oversize.
Native qualification and integration with REEL_TIME, MEMORYGON,
FUDGEMEAL, THAIZARKEEPERS and DEKTANA remain pending. Attribution ledger
admission and build gate review remain pending. No merge authorization.
