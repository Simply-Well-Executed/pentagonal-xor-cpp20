<!-- SPDX-License-Identifier: 0BSD -->
# LOT19 independent qualification ledger R01
Status HOLD. Snapshot of retrieved evidence, not independent certification. Scope LOT16 and LOT17 reconstruction R01 only; LOT18 excluded pending implementation. Both original source bodies remain unrecovered. PR427 merged 9026f2e9568c56c157f8b1c51d956779630b8e4d; PR428 merged 3d8824331b1c6dd49daecb5d86ed71bf020e0a51. Merge is not qualification.
## Immutable source manifest
LOT16 head b29f98d6d3254085d6c586212eec668bbae33462
- shared/GLONASS_PIPELINE_LOT16.hpp fa4519067e565cfec622ca87060ed2a83ef28937
- tests/GLONASS_PIPELINE_LOT16_test.cpp c8e28a1217419cdba621614c4efac9c3edb16d89
- docs/GLONASS_PIPELINE_LOT16_RECONSTRUCTION.md 340c86d7bcaf91a0abf8baa957e34a66e0ed2747
LOT17 head 90d661945ff4b631fc639f5f62a42afff1b9ec77
- shared/GLONASS_PIPELINE_LOT17.hpp 969243d86bed86cdd68501711640d9d129b543ec
- tests/GLONASS_PIPELINE_LOT17_test.cpp b06c8427fde5666a1f82d80b1d6c4ecde3fb222c
- docs/GLONASS_PIPELINE_LOT17_RECONSTRUCTION.md 5224e66847f32d5ee1a9c16042b8e0ddf71a37c1
All six path/blob responses retrieved; raw tree, independently recomputed hashes, merged-tree parity and complete dependency/license closure unverified.
## Source-level evidence
LOT16 author-side fixture covers 36 cells, revision rejection, boundary addition, identity-preserving UNION/FUSE. Both tick operands within +/-1000000 imply sum within +/-2000000 before output bounds; no general Q62 claim. VE66A 6x6 is a new reconstruction choice. Slot self-binding and coordinate equality are structural, not authenticated; duplicate identities across cells and copyable grid remain outside global uniqueness guarantees. TWEAK returns before/after only; no durable publication.
LOT17 author-side oracle covers 16 phase/PC pairs, 32 terminal path comparisons, 64 tamper rejection cases, boundary and invalid input fixtures. Quarter turn preserves bounded XYZ; modulo-four phase and PC commute within this restricted model. Equal endpoints do not establish independent witnesses, absolute orientation, or pixel uniqueness. Transition records share a revision while geometry changes; do not treat derived states as distinct immutable source revisions without explicit projection custody. Independent reviewer and independent implementation oracle absent.
## Observed workflow snapshot
LOT16 head push + pull_request: 15 runs, 3 success, 8 failure, 4 unfinished. Success IDs 48480248413,48480248401,48480264866; failure IDs 48480248441,48480248455,48480248578,48480248595,48480295946,48480264820,48480264749,48480264850; unfinished IDs 48480248488,48480296015,48480296024,48480264714.
LOT17 head push + pull_request: 15 runs, 3 success, 3 failure, 9 unfinished. Success IDs 48480828036,48480828175,48480844711; failure IDs 48480828031,48480828088,48480828100; unfinished IDs 48480828009,48480828068,48480951352,48480951358,48480951304,48480844865,48480844772,48480844794,48480844738. Both combined status queries empty; not proof of success or no workflows.
LOT16 Checks 48480264850: source_guard 148925986890 failed; license 148925986910 failed; Windows portable core 148925987191 failed; reelnative 148925987220 failed; TRIFORCE 148925987244 failed. PR-PARITY 48480248488 unfinished.
LOT17 Checks 48480844794: source_guard 148927868811 succeeded; license 148927868823 failed; TRIFORCE 148927869105 failed; reelnative 148927869111 unfinished; Windows portable core 148927869992 succeeded (not evidence of LOT17 test execution). PR-PARITY 48480844865 unfinished; 48480828009 returned no jobs. Job conclusions are snapshot metadata; logs and exact failing diagnostics not inspected. No workflow manually dispatched or rerun. Existing automatic dispatch risk remains.
Root CMake at both original heads blob 28108c64aadb402a2e3f39d1d1a9b1cb55a1b943; LOT17 merge blob 6c199502a36e2c82d217c981f48d01ed46416db6. No explicit LOT16/17 references or GLOB found in retrieved root file; transitive registration not fully inspected. Specific MSVC compilation, CTest registration and actual per-test results NOT ESTABLISHED. Repository workflow failure is not proof of failure of an unregistered fixture.
## Required independent qualification
1. Pin candidate commit/tree and reconcile source/merged-tree hashes; retain all original failures and run/job IDs.
2. Resolve source exclusion, license and inherited workflow incompatibilities before qualification; inspect full logs without executing prohibited code.
3. Review transitive dependencies and exact attribution; independent reviewer signs scope, evidence and dissent.
4. Register both standalone tests in existing approved native MSVC C++20 CMake path; no new workflows or unapproved toolchain. Preserve exact compiler/version/flags, environment, source SHA and CTest inventory.
5. Execute native fixtures under approved protocol; retain per-test output, exit codes and binary hashes; distinguish compile-time assertions from runtime evidence.
6. Independent oracle and negative fixtures for LOT16 cell identity collisions, clock limits, revision custody and LOT17 phase/PC closure, path continuity, projection custody. COREAO, TRIFORCE HEAD/TAIL, SILVERHAND and THAIZARKEEPERS receipts must bind exact candidate; no inherited receipt substitution.
7. Reconcile LOT18 separately before full LOT19 closure. Release HOLD until independent review and all required native evidence pass. No main/frozen PR410/PR426/SILVERTHREAD changes authorized by ledger.
