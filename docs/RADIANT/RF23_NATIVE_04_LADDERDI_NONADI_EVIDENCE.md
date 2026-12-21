<!-- SPDX-License-Identifier: 0BSD -->
# RF.23 NATIVE.04 / LADDERDI and NONADI evidence reconciliation
RELEASE HOLD. Reviewed source HEAD b011a842a71d015e8d8f4c06bc7871a1698a5799, PR453 open draft unmerged, repository update 2026-12-21T15:56:39+00:00. Parent 6adf242915e17bbe6f0add0a12d405d34998a1af reconciled: only NATIVE.03 added, 38 lines, zero deletions. Push workflow run 50839887237 completed failure. All nine job logs retrieved in bounded batches; each contains exact SOURCE_SHA matching reviewed HEAD. This is log-reported identity, not independent tree authentication.
## Nine-rung observed receipts
| Rung | Job ID | UTC primary observation | Native disposition | Reported receipt SHA256 |
| --- | --- | --- | --- | --- |
| HeptaDi | 156908948364 | 2026-12-21T15:56:55.3823027+00:00 | pinned_tool_version_required | 8d8d07ea772175b71f5859230727ac49521be6314913c29bb782a33650eee898 |
| OctaDi | 156908948511 | 2026-12-21T15:56:52.3248024+00:00 | pinned_tool_version_required | 2209da5748ed456596547c4fd4b61d67028471985262fcaabd5de62ae3bfe922 |
| NonaDi | 156908947840 | 2026-12-21T15:56:53.4437368+00:00 | SELF_EXCLUDE active_node_candidate_exit=1 | 92530d3b8fcdb7f3f7fa9ffee3b8e03fdde96f188744aa0d1c549f223fe15a21 |
| EnneaDi | 156908948522 | 2026-12-21T15:56:52.4360283+00:00 | pinned_tool_version_required | c19adbd6f227deceb5bd0214b24d15880dac5aa66d8b4515d06e0344517c84c0 |
| DecaDi | 156908948484 | 2026-12-21T15:56:55.2245442+00:00 | pinned_tool_version_required | 19dbfc974b31f434f8e592bacdf1885d7816e9f1b2a541eb7188cf148b706d17 |
| UnDecaDi | 156908948435 | 2026-12-21T15:57:02.6411972+00:00 | MSVC_MASM_LOCALLY_PROVISIONED native_exit=0 PASS | 6ee566fd28a02654c29637fbb8ccdd4dee7c0958c0acf84c59d30b9cebf68d88 |
| HenDecaDi | 156908948745 | 2026-12-21T15:56:55.3938304+00:00 | pinned_tool_version_required | 20b6ac6064e4aa4db489bd4cd2c4c6506101951d6b26385f9f7c0229fc10447d |
| DoDecaDi | 156908948602 | 2026-12-21T15:56:54.5863242+00:00 | pinned_tool_version_required | b9514c7cac6a5d91b782e313933c9f22ae8dabb379e3c91f4c718439087c25b7 |
| TriDecaDi | 156908948443 | 2026-12-21T15:56:51.2672126+00:00 | pinned_tool_version_required | f6772b727056bdeaccf5080faf4613b20baba2fdef91f9c9e61a9fa86fba97e8 |
Totals: seven pin-admission failures, one scanner nonzero result, one scoped success. All nine EXCITED_BUILD and EXCITED_VERIFY stages succeeded; eight native and EXCITE stages failed and eight ATTEST stages failed. UnDecaDi attestation all four stages success, RELEASE HOLD. No independent rehash of reported receipts, no inference of full C++20 or RADIANT CTest qualification from scoped successes.
## Source contract reconciliation
| Path | GitHub-reported blob |
| --- | --- |
| ci/Invoke-LadderDiQualification.ps1 | df3f0284f506f845281fe902dbc978003b1a1946 |
| nonadi/Invoke-NonaDiSelfExclude.ps1 | cdde0213b1f35a845329ffbaf31f67f6053e342f |
| ci/Invoke-HeptaDiNativeQualification.ps1 | 0d0a417ed50f727a47a70b5890b20c19c14dc43a |
| ci/Invoke-OctaDiNativeQualification.ps1 | 3c3115f03a7b5446d7430c865cd0e5eef23b4f1a |
| ci/Invoke-EnneaDiNativeQualification.ps1 | af94cd1c31921b45e62678bc5f7d48036231366c |
| ci/Invoke-DecaDiNativeQualification.ps1 | 4a652b97800833d5040f45f60685e9564a4ca9c2 |
| ci/Invoke-HenDecaDiNativeQualification.ps1 | d3b5e4becbeb69840d0715097abf5aa31a7d1c25 |
| ci/Invoke-DoDecaDiNativeQualification.ps1 | 529749f8b85a67ee6e252eac1a34fc900f48d1ce |
| ci/Invoke-TriDecaDiNativeQualification.ps1 | f30bc4f92dbb34aa546f8b46172bd202e04fbb31 |
All seven pin guards resolve ProgramFiles/CMake/bin/cmake.exe and ctest.exe, require existing binaries, successful version probe and exact first-line version 3.30.0. Current logs report pinned_tool_version_required, not pinned_tool_missing; exact installed versions and which tool failed are not established. Do not claim compiler errors. UnDecaDi uses locally discovered ml64/cl and native test directly, separate from seven CMake/CTest guards. Its success is scoped to existing historical lane, not new approval of assembly or full toolchain pin compliance. NONADI scanner recursively inventories active Node/npm candidate paths and named workflow actions, excluding existing Archive/Retired namespace; scanner never starts Node. Wrapper captures scanner output and records nonzero exit; current retrieved log excerpts do not identify actual candidate paths or count, or rule out another scanner exception. Retrieve original nona-node-self-exclusion.tsv and scanner stdout if accessible, otherwise run approved read-only inventory at exact HEAD and retain full evidence. Historical candidate paths are not silently promoted to current facts. No moving files to evade scanner, exemptions, execution of prohibited languages, or deleting historical records.
## Proposed remediation and acceptance
Stage independently authenticated CMake and CTest 3.30.0 in approved offline native Windows environment, verify both actual version strings, binary hashes, provenance and MSVC identity before execution. No online installs, repinning or weakening guards. Preserve foreign-language reference custody; migration to native C++20 requires separately reviewed active dependency/dispatch removal and regression equivalence. NONADI candidate-by-candidate review must distinguish active dependency, historical reference, scanner false positive and unresolved path; retain provenance and require explicit review before any move or policy change. Preserve fail-closed receipts. Negative tests: missing tool, wrong version, failed version command, active Node source/action candidate, corrupted receipt, stale source, and successful EXCITED build with failed native rung must all remain HOLD. Successful seven-lane admission requires actual native CTest and receipt checks; UnDecaDi requires independent identity and output review. No tests authored as executable code or run by this invocation.
## Disposition
NATIVE.04 diagnosis complete upon verified commit; actual remediation and NONADI path-level evidence remain HOLD. NATIVE.05 next: exact CMake/CTest registration inventory. RADIANT candidates 22/24, accepted 0/24, V01 initial review 14/20 accepted 0/20; SILVERHAND 61/61 provider source reads. No source, workflow, frozen reference or gate mutation. New documentation HEAD requires separate execution evidence. Preserve original topology, SC01, authentication, 0BSD, STD-free MSVC-only C++20 core, CMake 3.30.0, PowerShell 7.7.0, 4096-byte pages, aggregate 4294967296-byte runtime cap, logical capacity 34359738368 bytes. RELEASE HOLD.
