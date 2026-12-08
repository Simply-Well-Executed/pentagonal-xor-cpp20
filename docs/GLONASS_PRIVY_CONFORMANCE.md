# GLONASS PRIVY conformance
Status: candidate; native MSVC NOT_TESTED; physical equivalence UNKNOWN.

PRIVY uses exact ternary cardinality 3^n, n=1..18; each of three branches contains 3^(n-1). UNION_JACK exposes normalized 1:1:1 without exposing internal scale. C++ private members are not cryptographic privacy. NIL_QUAX is retired in this model; historical records remain. SKALLYWAG is the PRIVY name for the protected identity allocation, not a change to individual rights. Existing ZERO_TRUST and excursion APIs retain their previous names for compatibility; migration remains pending.

## Integration
NETWORK_PRIME_INTEGRITY.hpp contains PRIVY and GLONASS::PRIVY_PIPELINE. DRIVER returns ACK only for levels 1..16 with matching route, revision, sequence and externally supplied authorization, provenance, readiness. Invalid or restricted levels STOP; missing evidence HOLD. TONGUE additionally checks the existing METAL_TONGUE::BiPi signal exchange. ACK is a model admission result, not physical actuation or independent authentication. No replay protection or real driver wiring is claimed. SCIENCE_LAB::MODEL exposes exact cardinality and exploratory labels. No electrical activation, network imports, or physical quantum implementation.

## Research ladder
1. TRIAD: 3 logical cells
2. MOLECULAR: 9 logical cells
3. ATOMIC: 27 logical cells
4. NUCLEAR: 81 logical cells
5. NUCLEON: 243 logical cells
6. HADRONIC: 729 logical cells
7. BARYONIC: 2187 logical cells
8. PARTONIC: 6561 logical cells
9. CHROMODYNAMIC: 19683 logical cells
10. QUARKONIC: 59049 logical cells
11. LEPTONIC: 177147 logical cells
12. GENERATIONAL: 531441 logical cells
13. FERMIONIC: 1594323 logical cells
14. BOSONIC: 4782969 logical cells
15. QUANTUMFIELD: 14348907 logical cells
16. QUTRITSPACE: 43046721 logical cells
17. ARCWAVEFORMSDONOTSTANDNEARTHESEUNSAFE: 129140163 logical cells
18. RAWELECTRICALCURRENTDONOTTOUCH: 387420489 logical cells

Reference leads (not newly verified): Wikipedia Molecule, Atom, Atomic nucleus, Hadron, Parton (particle physics), Color charge, Quark, Lepton, Generation (particle physics), Fermion, Boson, Quantum field theory, Qutrit, Electric arc, Electric current. These are analogies, not a physical hierarchy. Qutrit tensor-product cardinality is the closest mathematical analogy; classical enumeration does not demonstrate quantum behavior. Equal probability requires an explicit uniform measure or equal-mass quantile partition. 18 is a project bound, not a limit of nature. Electrical safety needs independent engineering; names and software STOP do not establish isolation.

## Acceptance
Compile-time fixtures cover 18 arithmetic and admission cases, unknown authorization, shroud, mismatched revision, mismatched signal sequence, and invalid levels. Native execution, separate driver/pipeline/lab consumer integration, independent physical research, replay protection, and rights review remain HOLD. Existing experiment protocols unchanged; no hardware operation. No main merge.

## Consumer integration delta
NETWORK_PRIME_PRIVY.hpp now provides a separate opt-in adapter to the existing NETWORK_PRIME MPEG_LAB synthetic TX/RX and UNCOMPUTE operations. A noncopyable, caller-serialized session binds route/revision and advances its in-memory sequence checkpoint only on successful round-trip verification. Duplicate/stale sequences HOLD; invalid/restricted levels STOP before transformation. Fixtures are wired into the existing network_prime_integrity CTest source. No existing raw API is removed or gated globally. No persistent replay defense, authenticated payload binding, independent physical driver or lab integration, native execution, or installation/package support claimed. Prior acceptance statement is historical for the previous revision; these are new candidate fixtures, not a mutation of prior experimental evidence.

## SCIENCE_LAB consumer delta
`shared/physics_lab_privy.hpp` independently compares production cardinalities with a frozen 18-entry numerical reference, and uses existing FORMULIUM LADDERDI cross multiplication to verify each branch's 1/3 allocation (all three branch counts checked). Base-3 encoding/decoding checks the first, middle and last address for each level, rejects out-of-range addresses and invalid digits. Fixtures reject altered branch counts and cardinalities at every level. The existing physics_lab_formulium_integrity CTest source now invokes this fixture. Arithmetic verification is not physical validation, and the physical witness is always UNKNOWN. No full enumeration, statistical normality, electrical activation, packaging, or native execution claimed. This is a new candidate fixture revision; previous protocols and raw results remain unchanged.

## RETORQUE consumer delta
Imported exact shared/ERROR_RECOVERY.hpp blob ac693373817ebb557835000e31c6f76a53f591be from merged PR408 revision e98c4e005bf47dd37ef23f2117f01eb41703a3bf after checking the prior branch content is its unchanged prefix before KGB. NETWORK_PRIME_RETORQUE.hpp uses KGB::EXECUTOR trace replay for nine review phases, rejects reused witness IDs, preserves original synthetic failure record, and permits an explicit new synthetic transfer only after closure, matching route/revision/level and unchanged session checkpoint, strictly newer sequence, and fresh consumer admission. Restricted levels STOP. The existing network_prime_integrity CTest source invokes the fixture. FOLLY/GOLDENFOLD and REPOSE are conceptual recovery names; no operational release is authorized. Caller-supplied failure and witness fields are not authenticated, no durable custody, global replay defense, independent witness identity or physical recovery established. Rejected duplicate submissions are not retained by this wrapper; the KGB trace retains admitted submissions only. Existing raw consumer APIs remain callable and no mandatory global recovery gate is claimed. Native MSVC NOT_TESTED. No previous experiment protocol mutated; no main merge.

## GOLDFOLD network fault matrix delta
New candidate protocol GOLDFOLD-NETWORK/1 in shared/NETWORK_PRIME_GOLDFOLD.hpp: 81 phase/fault combinations plus one composite, inspired by upstream tests/goldenfold_recovery_test.cpp blob be233d41e8d841067cc45578ec41db9e1555ff05 on main. Uses existing RETORQUE case and PRIVY consumer; preserves a nonzero prior checkpoint, rejects defective witness, retains corrupt receipt, requires fresh authorization and newer sequence, rejects repeat recovery. Batches at most five, 17 windows; runtime PROOFING is fail-fast, not a complete outcome ledger. First and final windows have static assertions; all 82 cases wired into existing network_prime_integrity CTest. Native MSVC NOT_TESTED. No actual fault injection into live network, authenticated witnesses, persistent replay protection, operational release or physical recovery. Prior protocol unchanged. Upstream standalone test not imported; new fixtures distinct.

## PRECISION reporting delta
GOLDFOLD-NETWORK/1 fixture source remains frozen at blob 6e2bca0acac0fbf1d2085f6f4236c3a371156eb8. New reporting protocol PRECISION-LEDGER/1 in shared/NETWORK_PRIME_PRECISION.hpp records PASS, FAIL, NOT_EXECUTED for all 82 cases, in 17 windows of up to five. The existing network_prime_test now invokes the full non-fail-fast runner once reached. The ledger rejects duplicate writes, invalid indices and invalid outcomes; qualification requires 82 PASS, zero FAIL and zero pending. Synthetic ledger fixtures are not actual outcomes. The in-memory ledger is not persisted or exported; earlier failures in network_prime_test can prevent the runner from being reached. The existing CMake PRECISION target builds ordinary targets and runs CTest; no second aggregate gate added. Native MSVC NOT_TESTED, operational REPOSE HOLD. No main merge.

## BLOCKCHAIN throne delta
Optional BLOCKCHAIN/1 export/replay contract beneath PRECISION, in shared/NETWORK_PRIME_BLOCKCHAIN.hpp. Five fixture outcomes per block, 17 blocks, canonical fixed 59-byte serialization with domain/version and previous digest, externally supplied SHA-256 provider and independently trusted tip required. No mining, wallet, funds, external networking, consensus or payment dependencies. The core continues without this adapter. Replay reconstructs an empty ledger only after complete chain and tip verification; failed and pending results remain explicit. Run ID must be bound externally to exact source revision, protocol and environment; no authenticated run registry yet. Outcome bytes are plaintext private custody material, not public selective-disclosure proofs; publishing bare hashes of low-entropy outcomes may leak information. No external anchoring until qualified commitments, privacy review, authorization and separate adapter exist. Provider, durable storage and native tests remain unqualified. No claim of Bitcoin compatibility or distributed blockchain consensus. No change to frozen GOLDFOLD fixtures.

## ATOMIC occurrence binding delta (step 1 only)
`shared/NETWORK_PRIME_ATOMIC.hpp` reuses `swe::atomic_bond_custody::ID` (issuer, stream, sequence) and binds each executed PRECISION outcome to fixture index + 1 in a caller-supplied run stream. PASS and FAIL are both retained; NOT_EXECUTED has no occurrence. CAPTURE is a derived snapshot of the supplied ledger, not a second execution or a new outcome authority. Scope carries nonzero protocol, revision and environment handles; external registration and exact source/environment resolution remain unverified. The native network test captures the actual runner ledger using explicitly synthetic handles and checks all 82 bindings before qualification. Frozen GOLDFOLD and PRECISION ledger source unchanged. Conflict/reuse rejection across snapshots, BLOCKCHAIN commitment binding, durable publication and native execution are deliberately deferred to separate steps. No global uniqueness, authentication or ALONZ admission claimed. Native MSVC NOT_TESTED.

## ATOMIC conflicting identity reuse delta (step 2 only)
`shared/NETWORK_PRIME_ATOMIC_CONFLICT.hpp` reuses canonical ATOMIC ID equality and admission vocabulary. A bounded noncopyable caller-serialized custody container admits valid new records, recognizes exact replays without appending, rejects changes to outcome/protocol/revision/environment for an existing identity, and rejects changed run scope even for previously unseen fixture sequences in the same issuer/stream. Malformed identity bindings HOLD; capacity exhaustion FULL; replay/conflict checks precede capacity checks. Original records remain unchanged. The network test exercises exact replay and opposite-outcome conflicts for all 82 actual runner records once reached, plus synthetic scope, malformed binding and capacity fixtures. Step 1 source and frozen experimental fixtures unchanged. Rejected submissions are not stored by this adapter; durable rejection logging, external registry/authentication, cross-container uniqueness, BLOCKCHAIN binding, native execution and durable publication remain pending. Native MSVC NOT_TESTED; no main merge.
