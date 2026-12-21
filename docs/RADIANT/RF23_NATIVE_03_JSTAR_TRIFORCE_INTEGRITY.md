<!-- SPDX-License-Identifier: 0BSD -->
# RF.23 NATIVE.03 / JSTAR and TRIFORCE process integrity
RELEASE HOLD. Reviewed HEAD 6adf242915e17bbe6f0add0a12d405d34998a1af, PR453 open draft unmerged, repository update 2026-12-21T15:49:35+00:00. Parent 2627c27d2393ed2f5acf07e94616d703666fb55b reconciled by GitHub comparison: only NATIVE.02 added, 32 lines, zero deletions. Separate observed PR merge snapshot 54c01ca9362291de61ddf8f7a5c40d12efd50eaa.
## Current execution evidence
PR query scoped to reviewed source HEAD returned EXCITE run 50838487154 failure. Job 156904414666 failed step 3; downstream EXCITED job 156905717339 skipped. Actual log source_commit equals merge snapshot 54c01ca9362291de61ddf8f7a5c40d12efd50eaa, not branch HEAD. At 2026-12-21T15:51:15.6110809+00:00 JSTAR build_native reported SAMPLED=13, EXIT=0, INTEGRITY=SAMPLED_PASS, reported audit SHA256 c45cf560e0e4de59089ac6a0d38131c059bb76e569053b762ddadbf6465a8fd0. At 2026-12-21T15:51:39.8576931+00:00 build_toolong reported SAMPLED=101, EXIT=0, INTEGRITY=HOLD, reported audit SHA256 89138f6a4f2b4ed4bb9766fa9428bbb813a8cdf67ab8a73ac691837283850c78. Reported digests not independently rehashed.
| Missing descendant executable identity | Observed PIDs |
| --- | --- |
| rc.exe | 1608, 2828, 7360, 2136 |
| cl.exe | 8248 |
| Tracker.exe | 3728 |
| conhost.exe | 624, 588 |
| link.exe | 1524 |
| cmd.exe | 5920 |
| cmake.exe | 7352, 1888 |
12 missing paths, not 12 proven malicious processes. JSTAR exception at 2026-12-21T15:51:41.1261176+00:00; TRIFORCE exit 1 at 2026-12-21T15:51:41.1559111+00:00; EXCITE file_failures=0, subproject_failures=TRIFORCE at 2026-12-21T15:51:56.7421578+00:00; final exit 1 at 2026-12-21T15:51:58.2294122+00:00. Earlier NATIVE.01 build_native HOLD with three missing paths remains a separate run. Current build_native sampled pass is not complete trace qualification. Current build_toolong exit zero is not integrity pass. No CTest result inferred.
## Exact source contract readback
| Path | Provider blob |
| --- | --- |
| ci/Invoke-JstarProcessAudit.ps1 | cd69bfedea68cafc8e66ce708363f6f97019824d |
| ci/JstarObservationContract.ps1 | 86737b5120696411a1bff675edcdaa89afed6d1e |
| ci/Invoke-TriforcePipeline.ps1 | 523d32bb36b0784a10af8473a3b308301a7eed82 |
JSTAR starts canonical ProgramFiles CMake directly, single-worker build and disabled MSBuild node reuse; samples Win32_Process, derives same-snapshot ancestry with creation-time checks; attempts immediate and later Get-Process identity-checked live path enrichment. Observation key binds PID, UTC birth and name. Same-key reconciliation rejects conflicting parent/image/scope; missing birth/path on build scope HOLD. Root fallback is owned ProcessStartInfo only. Hashes and Authenticode probes after execution; critical tools require expected signer and installation root. Record cap 4096, nominal WaitForExit interval 50ms plus enumeration/probe cost, not guaranteed 50ms capture cadence. Host samples not equivalent to build descendants. Source contract explicitly disclaims complete kernel trace. TRIFORCE retains ordered 11 stages with HEAD/TAIL gates; JSTAR success required for nativeProvenancePassed; execute-native follows build-native and ctest-toolong follows build-toolong. No gate changes.
## Diagnosis and proposed evidence improvements
Missing paths are observed; exact cause for each process (exit race, access, provider omission, or another issue) not established. Polling can miss short-lived children or intermediate parents, and post-exit file hashes do not alone bind bytes mapped at process creation. Preserve current fail-closed disposition. Propose an independently reviewed native Windows process-start/stop evidence collector using documented OS tracing with authenticated image identity and creation-time/parent binding, started before controlled root launch, stopped after tree completion; reconcile event stream against sampled observations, detect missing events and lost buffers, preserve independent source/build/output custody. Explicitly qualify OS access, privileges, storage and offline policy; no collector implemented or executed. Require full process identity evidence, trusted signatures/digests and expected toolchain installation roots, no inferred paths from names or PID alone. Record evidence gaps rather than promote. Review timestamp tolerance, path alias/reparse handling, PID reuse, ancestry after parent exit, image replacement between observation and hashing, and resource/cleanup behavior. These are review obligations, not observed exploitation.
## Proposed regression acceptance (not executed)
| Case | Required result |
| --- | --- |
| Same PID and birth/name, independently verified path | retain evidence and provenance |
| Reused PID / mismatched birth / conflicting parent or image | never merge identities; contradiction HOLD where applicable |
| Short-lived child with complete independent start/image/stop receipt | qualify identity only after trusted reconciliation |
| Missing path or birth / missing root / unknown descendant | HOLD |
| Missing event, collector overflow, incomplete ancestry | HOLD |
| Known tool name without authenticated path | HOLD |
| Exit zero with missing integrity evidence | HOLD, no subsequent qualification promotion |
| Nonzero build exit with complete integrity evidence | build failure HOLD |
| Successful integrity and build with exact toolchain/source custody | scoped build admission only, require actual independent CTest receipts |
## Disposition
NATIVE.03 diagnosis and proposed acceptance candidate complete upon verified commit; actual process integrity remediation remains HOLD. No source/workflow mutation, reruns, tool installation or execution by this invocation. New documentation HEAD requires separate run association; current merge snapshot observations do not qualify it. NATIVE.04 next: individual LADDERDI/NONADI logs, then .05 registration, .06 approved native execution, .07 independent oracle/resource evidence, .08 consolidation. RADIANT candidates 22/24, accepted 0/24; original V01 review 14/20, accepted 0/20. Preserve original topology, SC01, authentication, frozen refs, 0BSD, STD-free MSVC-only C++20 core, CMake 3.30.0, PowerShell 7.7.0, 4096-byte pages, aggregate 4294967296-byte runtime cap, 34359738368-byte logical capacity. RELEASE HOLD.
