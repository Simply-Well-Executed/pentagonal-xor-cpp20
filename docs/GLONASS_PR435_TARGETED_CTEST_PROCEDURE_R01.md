<!-- SPDX-License-Identifier: 0BSD -->
# PR435 targeted native CTest qualification procedure R01
STATUS: DOCUMENTED / NOT EXECUTED / RELEASE NOT QUALIFIED.
Evidence-only branch glonass-pr435-literacy-native-evidence-r01. Prior evidence commit fca5c780c2badfbb010d33a55ad922c0cc8456a4, ledger blob a1c510118bd7469f2aade53eb261a68b4c2fa276. Test source must be the frozen PR435 candidate a2d1edfab10b58e4b699543e425781043e227985, NOT the evidence branch tip. Tested PR merge c38cd633056fd61d5b2788a4fb6711825cfe7f34 is a distinct source identity. No workflow, CMake, source or gate changes authorized by this procedure.
## 00 Mandatory preflight (fail closed)
- Obtain explicit maintainer authorization for component-only diagnostic execution on approved native Windows x64 MSVC; record authorization receipt, operator, runner identity, UTC time, run/job/attempt or unique local session identity. If absent, STOP execution; record NOT QUALIFIED and route to maintainer.
- Verify the exact frozen source via approved local custody, clean tree, independently approved source manifest, no remote fetch or network execution. Use separate fresh build/evidence directories outside the source tree; no reuse of stale binaries. Record source manifest SHA256 before and after. Never substitute evidence branch or merge commit for frozen head.
- Verify approved toolchain identity and versions (repository pin policy: CMake/CTest 3.30.0, PowerShell 7.7.0; native MSVC only, exact approved compiler version independently supplied; historical observed MSVC 19.52.37029.0 is not approval). Record paths, hashes, versions and compiler ID; no Clang/GCC, prohibited languages, containers, downloads or new workflows.
- Record independent license, dependency, source/airgap, BAKED manifest, component inventory and component evidence approvals. Do not derive approval pins from the material under test or weaken existing gates. Existing root 0BSD mismatch and AIRGAP failures remain explicit blockers; diagnostic execution requires an independently authorized scope consistent with those gates, not an exemption invented here. If mandatory preflight cannot pass, do not execute this procedure.
- Root CMake blob 3e9385b5932ed2ff70dccd3da79ad468e648b166 lines 1701-1716 registers four executables twice; target WATCHGUARD dependency stays intact. Lines 1728-1750 aggregate PRECISION and component_admission. ci/Invoke-PRParity.ps1 blob 665b80d83f40986b49133d828a41df1c242d2e26 lines 117-135 aborts root CTest after failed full build. ci/Assert-ComponentAdmission.cmake blob f0ab7cd554890eadd5e5ecb317a6587dc64d84a9 lines 176-192 requires independent inventory/evidence pins. BAKED manifest is optional in root CMake but required by this proposed evidence protocol; absence is not proof of attestation.
## 01 Configure and build (commands for authorized operator, not executed)
Set $root to verified frozen local source, $build to fresh external build directory, $manifest to approved external BAKED manifest, $inventory and $evidence to independent approved SHA256 pins. Validate nonempty inputs and exact 64 lowercase hexadecimal digest syntax before use. Verify each command exit code immediately; any nonzero result prevents promotion and subsequent execution stages. Preserve raw stdout/stderr, exit code and UTC boundaries externally.
```powershell
cmake -S $root -B $build -A x64 -DBUILD_TESTING=ON -DSWE_STD_FREE_CORE_ONLY=OFF -DCMAKE_CXX_STANDARD=20 -DCMAKE_CXX_STANDARD_REQUIRED=ON -DCMAKE_CXX_EXTENSIONS=OFF "-DSWE_BAKED_MANIFEST=$manifest" "-DSWE_APPROVED_COMPONENT_INVENTORY_SHA256=$inventory" "-DSWE_APPROVED_COMPONENT_EVIDENCE_SHA256=$evidence"
cmake --build $build --config Release --parallel 1 --target component_admission
cmake --build $build --config Release --parallel 1 --target GLONASS_LITERACY_test GLONASS_LITERACY_TEXTILE_test
```
After configure and before build verify CMake compiler metadata identifies genuine MSVC, Windows x64, approved version, C++20 required, extensions OFF, Release /O2 and no /Od or other disallowed optimization flags. Verify the component_admission actual PASS and WATCHGUARD/BAKED build evidence; a target name alone is not evidence. Retain the complete build transcript. Hash both fresh Release executables with SHA256 before testing, bind exact paths and source identity; missing or ambiguous binary is a failed evidence prerequisite.
## 02 Exact inventory validation
Use anchored selection; discover JSON and require exactly four distinct names, no duplicates, extra or missing names. Verify each test command resolves to its corresponding fresh Release executable, not another binary or script. Verify no disabled tests or unexpected skip/fixture expansion; reject unsupported test properties that would alter the protocol.
```powershell
$pattern = '^GLONASS_LITERACY(_TEXTILE)?_test_pass0[12]$'
$expected = @('GLONASS_LITERACY_test_pass01','GLONASS_LITERACY_test_pass02','GLONASS_LITERACY_TEXTILE_test_pass01','GLONASS_LITERACY_TEXTILE_test_pass02')
$raw = & ctest --test-dir $build -C Release -R $pattern --show-only=json-v1
if ($LASTEXITCODE -ne 0) { throw 'INVENTORY_FAILED' }
$listing = ($raw -join [Environment]::NewLine) | ConvertFrom-Json
$names = @($listing.tests | ForEach-Object { $_.name })
if ($names.Count -ne 4 -or @($names | Sort-Object -Unique -CaseSensitive).Count -ne 4) { throw 'INVENTORY_COUNT_OR_DUPLICATE' }
foreach ($name in $expected) { if ($names -cnotcontains $name) { throw 'INVENTORY_NAME_MISMATCH' } }
```
Preserve raw JSON. The snippet checks names only; operator must additionally check command paths and test properties as above.
## 03 Four individual receipts
Run serially, one exact test per invocation, using the existing registrations. Preserve stdout/stderr, start/end UTC, exit code and separate JUnit XML for each test. $out is a fresh approved external evidence directory. A failed test is recorded as failure; further diagnostic runs only if policy and runner safety permit. Never overwrite the first receipt with a retry.
```powershell
foreach ($name in $expected) {
  $regex = '^' + [regex]::Escape($name) + '$'
  $xml = Join-Path $out ($name + '.xml')
  ctest --test-dir $build -C Release -R $regex --parallel 1 --output-on-failure --no-tests=error --output-junit $xml
  $exit = $LASTEXITCODE
  if ($exit -ne 0) { throw "CTEST_FAILED: $name exit=$exit" }
}
```
For each receipt require exactly one actual executed testcase with exact expected name, no failure/error/skipped status, positive execution evidence (not merely inventory), process exit zero, original log and JUnit SHA256, binary SHA256 before/after, compiler/configuration, source manifest, run/job/attempt or local session, UTC start/end and authorization reference. Reject missing, contradictory, stale or duplicate receipts. Verify source unchanged after all runs. Same binary for pass01/pass02 per suite: repeatability only, not independently compiled binary reproducibility. Compare all four unique receipts, and retain every failed or missing obligation.
## 04 Disposition and independent review
Expected names: GLONASS_LITERACY_test_pass01; GLONASS_LITERACY_test_pass02; GLONASS_LITERACY_TEXTILE_test_pass01; GLONASS_LITERACY_TEXTILE_test_pass02. Current actual receipts 0/4; prior native build observations 4/4 (two builds per executable on different source commits). No binary hashes available from historical runs. Only independent review of all required evidence can admit component runtime qualification. Preserve all root PR-PARITY, REELNATIVE, TRIFORCE, EXCITE, PRECISION, license and release gates. Component PASS never substitutes for aggregate PASS; no merge, release or automatic promotion. Missing authorization or unavailable runner means NOT EXECUTED, not PASS. No manual dispatch or rerun performed. This is a documented operator protocol with illustrative commands, not a validated automated runner.
