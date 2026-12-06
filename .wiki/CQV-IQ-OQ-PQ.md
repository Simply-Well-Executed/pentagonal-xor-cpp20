<!-- SPDX-License-Identifier: 0BSD -->
# PentagonalXOR XQ / YQ: Qualification Protocol

Protocol XQ-388-001, revision 7 (supersedes XQ revision 6), 2026-12-05. DRAFT FOR APPROVAL / RELEASE HOLD.
Prepared by ChatGPT as an internal protocol drafter, not an independent validation engineer or quality-unit approver.

## Intended use and boundaries
Native offline C++20 research and evidence-bookkeeping software. No clinical, manufacturing equipment, flight-control, regulatory release or physical-process authorization. GOOD applies to completed RAINBONE baseline traversal only. No self-authored GMP certification.
Main baseline: 65718862572abdaac7d4cccd5d06f667440809da.
Candidate baseline: 3ad6958e374c0bb2c8b6799f0033c9b434300cea.
PR base: forecasting-uzumaki-centrix at 9de5863d0dde03b042cc65b37b8d268dc41d2c09.
The PR is stacked; main-to-candidate comparison is not the same scope as the PR diff. Documentation commits after candidate baseline require a separate change-impact receipt before qualification.

## XQ / YQ topology
Project-owned terminology; no company affiliation or regulatory equivalence. Historical revision retained in Git. YANG XQ traverses IQ > OQ > PQ with CENTRIX XQ. YIN XQ traverses PQ > OQ > IQ with CENTRIX YQ. Each equilateral triangle is a presentation projection; Reflection changes directed traversal, not the evidence or the undirected triangle. YIN traces evidence from outcomes to foundations without changing prerequisite execution order.
Five gates: IQ, OQ, PQ, distinct evidence identifiers, independent-review receipt. Pentagonal XOR is diagnostic parity only: odd parity is not qualification. All five gates must pass for local GOOD; a bound failure is CONFLICT; missing evidence remains HOLD. Distinct IDs do not authenticate independence. No self-certification or release.
Implementation: [XQ.hpp](../shared/XQ.hpp). The 27 original checkpoints and all existing deviations remain in force for review. No execution results have been added.

## STARLINES / DOUBT / QQ
The corrected symbol name is Star of David (hexagram). Geometry is inspiration only. Two equilateral triangles share a geometric centroid; XQ and YQ are distinct logical labels, with display offsets only.
Unique diagram names (all end in Q): IQ installation, OQ operation, PQ performance; FQ functional outcome, VQ verification, BQ basis; XQ forward center, YQ reflection center, DQ doubt question, TQ TING question, UQ TONG question, QQ butterfly junction. Reflection nodes reference the same canonical evidence, not duplicate qualifications. Forward IQ > OQ > PQ; reflection FQ > VQ > BQ. TING means PROBLEM; TONG means FORGIVENESS. TING_TONG exchanges only display positions, preserving canonical roles and provenance. The historical raw-record swap is retired. Forgiveness does not erase evidence and is never mandatory. BUSINESS is the symbolic AIRGAP containing QQ. LIL_DICKY_$AVE_DAT_MONEY_FEATURING_FETTY_WAP_AND_RICH_HOMIE is its soundtrack metadata, not the butterfly identity or review function. IMP PRONTERA constructs a view; TING_TONG exchanges display positions while preserving canonical problem and forgiveness roles. REVIEW_QQ retains the existing evidence gate. No playback, network isolation, financial decision or safety guarantee is implemented. Profit never overrides integrity. DOUBT 9:9:9:9 covers inquiry, scientific method, bias and bounded resolution; candidate Wikipedia references in STARLINES.hpp require source qualification. Rendering is static SVG and exact lattice geometry, not physical stellar simulation.
Attribution (project owner's account): The owner's skill development in manufacturing regulatory requirements and validation benefited from supervision by Nancy Huang, reading her unpublished guides, and mentorship while at PSC Biotech Corporation of Pomona, California. This acknowledges the owner's reported experience only; no unpublished text reproduced, independent verification, endorsement, or company qualification asserted.
Implementation: [STARLINES.hpp](../shared/STARLINES.hpp).

## IQ (9)
| ID | Test | Acceptance criterion | Status | Evidence / outstanding receipt |
|---|---|---|---|---|
| IQ-01 | Source identity | Record full main and candidate SHA; compare ancestry | OBSERVED | main 65718862572abdaac7d4cccd5d06f667440809da; candidate 3ad6958e374c0bb2c8b6799f0033c9b434300cea |
| IQ-02 | Scope | Reconcile main comparison and stacked PR scope | OBSERVED | 149 ahead, 0 behind; 90 returned main comparison paths, 84 PR paths; full tree pending |
| IQ-03 | Host | Record native Windows host and architecture | NOT_TESTED | Host receipt required |
| IQ-04 | Compiler | Native MSVC identity/version; C++20; reject unapproved compilers | NOT_TESTED | Source gate observed; installed toolchain not observed |
| IQ-05 | Tool versions | Verify approved CMake 3.30.0 and PowerShell 7.7.0 against local policy and installed versions | NOT_TESTED | CMake minimum 3.23 observed; no presets file found; pins require reconciliation |
| IQ-06 | License | Verify 0BSD provenance of all shipped files and dependencies | HOLD | Root LICENSE blob equal; portable probe marker missing; attribution pending |
| IQ-07 | Offline custody | Verify approved local inputs, no fetch/network/container dependency | NOT_TESTED | Full dependency and policy scan required |
| IQ-08 | Install | Configure/build/install cleanly; compile consumer against installed headers alone | NOT_TESTED | RAINBONE installation entries observed; transitive closure pending |
| IQ-09 | Documentation | Verify root .wiki and controlled protocol/readme links | OBSERVED | Existing .wiki/Home.md; protocol addition on candidate branch |

## OQ (9)
| ID | Test | Acceptance criterion | Status | Evidence / outstanding receipt |
|---|---|---|---|---|
| OQ-01 | Build | Clean native MSVC C++20 build; all required targets and static_asserts succeed | NOT_TESTED | Build logs |
| OQ-02 | Regression | Run full CTest plus rainbone_cross_laboratory_integrity; zero failures and no silently skipped required tests | NOT_TESTED | CTest log and enumerated tests |
| OQ-03 | Exactness | Check denominator zero, overflow, sign and ties-to-odd; compare against independently derived vectors | NOT_TESTED | REDUX/RULER/pressure fixtures plus independent expected outputs |
| OQ-04 | Coordinates | Roundtrip 96 ADVENTURE, 216 TALIS, 972 LOT and station-scoped records; reject invalid coordinates | NOT_TESTED | RAINBONE and negative fixtures |
| OQ-05 | Evidence | Retain TRUE/UNKNOWN/FALSE contradiction, reject invalid enums and duplicate IDs | NOT_TESTED | CABESA, IDEA, CORNERSTONE tests; independent additional cases |
| OQ-06 | Recovery | Check failure retention, rollback of record only, repeat disabled, ORPHAN custody | NOT_TESTED | CLEANED/ERROR_RECOVERY/ORPHAN fixtures |
| OQ-07 | Consent | Check unknown, refusal, withdrawal and safety veto; never authorize intervention | NOT_TESTED | INVEHICLES/TRYST/CARE synthetic negative tests |
| OQ-08 | Disposition | Check eight-gate CLEARED_VIAL_LINE with missing, failed, duplicate and invalid evidence; no automatic release | NOT_TESTED | FIXTURE plus additional negative cases |
| OQ-09 | Provenance | Verify fixed source/revision/protocol, claim scope and legal answer key freshness | HOLD | Historical ledgers intact; independent source qualification incomplete |

## PQ (9)
| ID | Test | Acceptance criterion | Status | Evidence / outstanding receipt |
|---|---|---|---|---|
| PQ-01 | Representative workflow | Run end-to-end audit from frozen inventory to retained report on main and candidate separately | NOT_TESTED | Two versioned reports |
| PQ-02 | Repeatability | Three clean runs per revision on qualified host; identical canonical witnesses for deterministic fixtures | NOT_TESTED | Run IDs 1-3 per revision; proposed minimum |
| PQ-03 | Capacity | Verify 36/324/972 planning coordinates, not physical output; zero lost or duplicate work IDs | NOT_TESTED | Reconciliation ledger |
| PQ-04 | Workload | Exercise 30-task configured budget, retained tasks and handoff; no human fatigue claims | NOT_TESTED | Synthetic planner outputs |
| PQ-05 | Installed use | Execute documented representative consumer against staged installed package | NOT_TESTED | Consumer build/run logs |
| PQ-06 | Resource performance | Preapprove timing/memory limits for intended use; measure same workload/environment on both revisions | HOLD | No performance limits or measured benchmark supplied |
| PQ-07 | Deviation management | Inject controlled invalid inputs; preserve evidence, reject or hold; separate corrective revision | NOT_TESTED | Deviation and retest receipts |
| PQ-08 | Attribution | Reconcile complete current tree and source/rights ledger; no unsupported clearance | HOLD | 1147 historical inventory records, 1111 unscreened; not current tree proof |
| PQ-09 | Independent disposition | Separate executor and reviewer; sign approved scope, evidence and deviations; no self-certification | HOLD | No independent reviewer assigned |

## Execution contract
Approve protocol and intended use before execution. Use separate clean local source/build/install directories for main and candidate, with exact revision manifests, native Windows MSVC and approved pinned tools. No containers, network fetching, remote runner or unauthorized dependency. Capture compiler and tool versions, host architecture, build options, environment, commands, exit codes, complete logs, test inventory, actual outputs, and deviations. Example commands from a native MSVC developer environment after IQ approval (repeat in each isolated checkout):
```powershell
cmake --version
cl /Bv
cmake -S . -B build-cqv -DBUILD_TESTING=ON
cmake --build build-cqv --config Release
ctest --test-dir build-cqv -C Release -N
ctest --test-dir build-cqv -C Release --output-on-failure
cmake --install build-cqv --config Release --prefix stage-cqv
```
Commands are proposed, not executed; record approved generator/architecture explicitly before use. Main does not contain the RAINBONE target; compare shared tests and use candidate-only tests for new requirements. Do not mark absent candidate-specific tests as main failures. No silent exclusions; document applicability and approval. Preserve original results, including failed runs. New source or protocol revision requires change control and impact review. No fixed performance threshold asserted before intended-use approval.

## Execution record
For each test record: test ID, protocol revision, source SHA, run ID, environment ID, executor, UTC timestamp, expected result, actual result, evidence locator/hash, disposition, deviation ID, reviewer and review date. OBSERVED denotes connector source/metadata observation only; NOT_TESTED and HOLD are not PASS. Proposed three repeat runs are a local engineering convention, not FDA-mandated batch count. Stop after approved scope; changes trigger revalidation rather than endless self-review.

## Baseline findings and deviations
- D-001: 81/81 prior baseline changed paths partially inspected; not current entire tree. 1147 historical inventory entries, 1111 unscreened and 36 retired/excluded; reconcile current tree without overwriting history.
- D-002: portable probe missing explicit 0BSD SPDX marker; investigate ownership before changing.
- D-003: CMake minimum 3.23 differs from requested local pin 3.30.0; this is a policy reconciliation item, not proof of an installed wrong version.
- D-004: existing RELEASE_PREFLIGHT refers to Docker/native and Apple evidence; reconcile with current native Windows MSVC/offline/no-container policy; no silent supersession.
- D-005: CABESA uses fixed MCQ9 key; reviewer IDs are not authenticated independence. Source freshness and qualification remain pending.
- D-006: installed header dependency closure and complete native regression remain untested.

## Approval and summary
Protocol author: ChatGPT (draft only).
Protocol owner approval: PENDING.
Execution engineer: UNASSIGNED.
Independent reviewer: UNASSIGNED.
Quality disposition authority: UNASSIGNED.
IQ: partial documentary observations only, HOLD.
OQ: NOT_TESTED / HOLD.
PQ: NOT_TESTED / HOLD.
Regulatory GMP qualification: NOT ESTABLISHED.
Release: HOLD. No signature, waiver, or independent qualification inferred.

## References
- [FDA ICH Q7A](https://www.fda.gov/regulatory-information/search-fda-guidance-documents/q7a-good-manufacturing-practice-guidance-active-pharmaceutical-ingredients)
- [FDA Process Validation](https://www.fda.gov/regulatory-information/search-fda-guidance-documents/process-validation-general-principles-and-practices)
- [FDA General Principles of Software Validation](https://www.fda.gov/regulatory-information/search-fda-guidance-documents/general-principles-software-validation)
- [RAINBONE audit](../docs/RAINBONE_CLEARNONE.md)
- [Release preflight](../docs/RELEASE_PREFLIGHT.md)
- [RAINBONE test](../tests/rainbone_test.cpp)
- [CMake](../CMakeLists.txt)

[Documentation home](Home.md)
