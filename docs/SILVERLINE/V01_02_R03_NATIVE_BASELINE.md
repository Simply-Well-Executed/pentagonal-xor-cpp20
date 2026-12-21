<!-- SPDX-License-Identifier: 0BSD -->
# V01.02 / R03 native baseline preparation
RELEASE HOLD. Reviewed PR453 head 5f07ffc2500465a4f6b5b45819f3f27ab0571d28, base 9c992c09325ddab8a4c0e1d5bc79857b27cc10c5, PR update 2026-12-21T00:24:44+00:00. Merge snapshot reported 9a84e5ee2dcfecd43c802af9562b5b096c8e27d0. V01.01 blob 92b5edbacaa5f51be0eafc21d65b138b4a2da518; validation queue dce64a49135fc8bd6cc7e5379099dadd82886bb1; R03 closeout 6408d07d0416b290d0b8e92300a4c77a969e27a9. V01.01 acceptance remains HOLD; this lot is evidence preparation, not admitted native execution.
## Exact source registry
CMakeLists.txt blob ce84153271a3179ffe7dfed580151329fef70691 lines 1968-1981: MSVC AND WIN32 AND BUILD_TESTING; C++20 required, extensions off, /W4 /permissive-, WATCHGUARD dependency; two CTest registrations of same executable, label not_release_qualification. Lines 1983-2021 PRECISION collects ordinary nonexcluded targets, adds component_admission, runs CTest with --no-tests=error. Archive-only and disabled BUILD_TESTING paths HOLD. Test registry tests/GLONASS_UNICORN_B06_test.cpp blob 8cb9bd3f2283b93d01ff7df173436b6aa5ba6b79: all return diagnostics 1..59 found. These identify potential failure branches, not 59 independent test executions. The last three parallel model regressions 56..58 call NERD_BENCH_PAIRED::regression, ZRF_INTERPOLATION::regression and SMURF::regression; actual native entrypoint receipts still needed. Registry and CMake blobs unchanged from R03 audit.
## Refreshed provider evidence
| Run / job | Observed scope | Disposition |
|---|---|---|
| 50700664844 / 156448526098 | DIAERY native /O2 XHTML concurrence, FUSION, finite and unbound NASCAR; raw logs PASS including 64/128/256 unbound steps | Scoped PASS; not B06 or BIOFIZZ XHTML proof |
| 50700659506 / 156448509044 | HEXADI raw log repeats offline_pinned_archive_not_staged | HOLD; no version or digest bypass |
| 50700659493 | LADDERDI UnDecaDi job 156448509204 success, eight other jobs failure | HOLD overall; not new BIOFIZZ MASM parity |
| 50700664887 | EXCITE in progress at retrieval | UNKNOWN final |
| 50700664878 / 50700659516 | PR-PARITY pending | UNKNOWN |
| 50700664903 / 50700664881 | QUADDI queued / Checks pending | UNKNOWN |
| 50700659565 / 50700659482 | BRITISHISH FAIR / NULL OPTIMIZER successful | Scoped metadata only |
| 50700659531 | COREAO in progress | UNKNOWN final |
No named B06 CTest pass or full PRECISION receipt retrieved in inspected logs. This is not proof that no run exists. Historical JSTAR process-integrity HOLD and frozen custody discrepancy remain outstanding. No workflow triggered in this review.
## Local qualification procedure (not executed)
After V01.01 admission, use independently authenticated local Windows MSVC developer environment, CMake 3.30.0 and matching CTest, PowerShell 7.7.0 where scripts require it. Verify clean exact source HEAD/tree, compiler identity, tool binary hashes, local provenance and fresh external build/evidence path without reparse aliases. No downloads, alternate compilers, foreign runtimes or policy exceptions. From approved developer shell with caller-selected absolute source and external build directories:
```powershell
cmake -S $source -B $build -DBUILD_TESTING=ON -DSWE_STD_FREE_CORE_ONLY=OFF
cmake --build $build --config Release --target GLONASS_UNICORN_B06_test
ctest --test-dir $build -C Release -N -R "^GLONASS_UNICORN_B06_test_pass0[12]$"
ctest --test-dir $build -C Release -R "^GLONASS_UNICORN_B06_test_pass0[12]$" --output-on-failure --no-tests=error
cmake --build $build --config Release --target PRECISION
```
Before configuration explicitly select an existing supported and qualified local multi-config MSVC generator/toolset via the approved environment; the command relies on that selection. CMake 3.30.0 compatibility with any installed Visual Studio version must be checked, not assumed. Do not change pins to make the command work. Check each exit code immediately; stop on failure; require exactly two listed names and both observed PASS, full PRECISION log and source/binary SHA256, UTC timestamp +00:00, compiler/toolchain identity and resource receipts. Retain original logs and explicit not-run entries. B06 repetition is repeatability, not independent oracle. Final exact head rerun required at V01.20. No claim of measured memory cap or native parallel speed.
## Handoff
V01.02 preparation addressed, acceptance OPEN/HOLD. V01.03 FOUNDATION abstract reservation design may be drafted under queue sequencing, but activation/native admission remains blocked by V01.01. Preserve all 20 lots, 22/22 R03 candidate coverage, 8/8 FANON discovery coverage, FICTION and BIOFIZZ source-only ports. 0BSD, STD-free core, offline MSVC C++20, 4096-byte pages, aggregate 4 GiB runtime and 32 GiB logical design. No executable source, workflow, main/frozen refs or gates modified. Native execution not performed. RELEASE HOLD.
