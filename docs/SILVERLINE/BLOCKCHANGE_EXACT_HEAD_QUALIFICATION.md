# PRECISION / SILVERHAND / COREAO exact-HEAD qualification
SPDX-License-Identifier: 0BSD

Source inventory verified at 9333a8b505bdd0436abe0f2d27c987781f5f7c3b.
Historical BLOCKCHANGE_QUALIFICATION.md remains a baseline, not current inventory.
Qualification must use the actual tested HEAD, not this baseline or a later commit.

## Inventory
CMake registration source: cmake/BLOCKCHANGE_qualification.cmake.
Six native translation units; 18 automatic executable fixtures; two passes
each (36 registered executions); one explicit disk fixture (build only).
Total executable targets: 19. Registration is not execution.

Automatic targets (each _pass01 and _pass02):
- CGMPX_test
- BITTPARING_test
- BITTPARING_BINDER_test
- BLOCKCHANGE_test
- BLOCKCHANGE_PAGEFILE_test
- BLOCKCHANGE_PAGEFILE_ALLOCATOR_test
- BLOCKCHANGE_PAGEFILE_WRITEBACK_test
- BLOCKCHANGE_PAGEFILE_QUARANTINE_test
- BLOCKCHANGE_PAGEFILE_MULTIPAGE_test
- BLOCKCHANGE_PAGEFILE_BATCH_SCAN_test
- BLOCKCHANGE_PAGEFILE_BOUNDARY_test
- BLOCKCHANGE_QJECTS_test
- BLOCKCHANGE_QJECTS_EVIDENCE_test
- BLOCKCHANGE_HIERARCHY_test
- BLOCKCHANGE_DIMEPIECE_RECEIPT_test
- BLOCKCHANGE_COREAO_test
- BLOCKCHANGE_THAIZARKEEPERS_RECEIPT_test
- BLOCKCHANGE_PAGEFILE_NATIVE_LINK_test

Manual target: BLOCKCHANGE_THAIZARKEEPERS_DISK_test. Two distinct fresh
operator-owned directories; preserve all generated files and exit codes.

## Evidence admission
Record full commit and tree, clean source status, build configuration,
MSVC compiler identity/version, Windows version, architecture, CMake and
CTest versions, flags, build logs and exact executable digests. Use native
MSVC C++20, offline, BUILD_TESTING=ON, SWE_STD_FREE_CORE_ONLY=OFF.
No remote fetch, alternate compiler or workflow introduced here.
Compare actual CTest inventory to registered names, capture both passes
and their exit statuses. No passing result may be inferred from absence,
registration, a successful build, or a receipt reference alone.
A different HEAD, configuration, executable digest or protocol requires
new evidence; retain earlier results as historical.

Status vocabulary: NOT_RUN, PASS, FAIL, INVALID, MISSING_EVIDENCE.
PASS requires observed execution and matching custody. FAIL requires an
observed failing run. INVALID means incompatible or malformed evidence.
MISSING_EVIDENCE means execution claim lacks required records.
All 36 automatic executions and both proposed manual runs: NOT_RUN
in this engineering session. No compilation results available.

## Remaining independent gates
Native disk roundtrip; real interrupted-write and power-loss tests;
namespace custody and source authentication; COREAO detached review;
cGMPx intended-use and compression requirements. A checksum, a logical
femtosecond coordinate, or a conserved ledger cannot satisfy these gates.
4 GiB fixed PAGEFILE; 4096-byte pages; 0BSD. RELEASE HOLD.
