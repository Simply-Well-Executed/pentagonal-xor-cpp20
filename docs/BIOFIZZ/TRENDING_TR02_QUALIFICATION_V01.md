<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# BIOFIZZ TRENDING TR.02 | SILVERTHREAD qualification candidate V01

RELEASE HOLD. Frozen target 6385bef90bf8e6a3fc45e0c22412ee24de4d6c51; tree 775b9fdb3f99eb8a601a35cfe64d741b1e34f41a; PR #458. Six headers, six C++ fixtures and six standalone CMake projects, 46972 bytes, 18/18 tree and fetched blob identities reconciled in authoring. Source lock blob 614664067825b7d9a4774d23e9c448fe2930982f. Selected source closure only; not a full repository or toolchain closure. Prior source unchanged.

Collector ci/Invoke-TrendingTR02QualificationV01.ps1 stages selected exact bytes into a fresh disjoint evidence directory. Git blob and size checks before and after, SHA-256 manifests, native AMD64 Windows developer shell, PowerShell 7.7.0, CMake/CTest 3.30.0. Requires external approved tool ledger (Role,Path,SHA256; pwsh, cmake, ctest, cl, nmake, link, rc, mt, dumpbin), SDK manifest and actual admission evidence with independently approved SHA-256. External review must cover collector identity, protected paths, offline host, actual aggregate 4 GiB/4096-byte policy, SDK/compiler subprocess/DLL closure. Hashes alone do not validate approval semantics; collector neither provisions a job nor enforces isolation. No guessed compiler pin. No network, package install, Git commands or workflows authored.

Six suites serially: R05 XX-FOLD, R06 EGYPTIAN HAIRCUT, R07 USAFACTS CROWN, R08 TRENDING, R09 XXX, R10 BIOFIZZ XX. Frozen /W4 /WX /GS /permissive- /constexpr:steps4000000 and C++20 settings unchanged. Separate NMake builds; configured tool paths, MSVC ID, AMD64 PE header, object symbols/directives and PE imports/dependents/loadconfig/headers (including stack metadata); exact single CTest selection, JUnit no failure/error/skip, executable hash stability. First failure stops subsequent suites. Object/PE logs require independent review: stack reserve is not measured peak or aggregate memory, import inspection not proof of policy compliance.

Example from separately verified collector checkout, with approved actual paths/digests and fresh evidence directory outside both custody roots:
```powershell
pwsh -NoProfile -File .\ci\Invoke-TrendingTR02QualificationV01.ps1 -AuthorizeNative64 -SnapshotRoot $snapshot -EvidenceDirectory $evidence -ApprovedToolLedger $tools -ApprovedToolLedgerSHA256 $toolsHash -SdkManifest $sdk -SdkManifestSHA256 $sdkHash -AdmissionEvidence $admission -AdmissionEvidenceSHA256 $admissionHash
```
Return receipt.json, test-results.csv, evidence-manifest.csv and raw evidence for independent reconciliation. Six exit-zero tests yield OBSERVED_SIX_TESTS_REVIEW_REQUIRED, never acceptance. Preflight failure before output creation has no receipt. No actual PowerShell parsing/execution, native compile/link/CTest, dependency audit, stack measurement, aggregate admission or independent PENCE in authoring. TR.02 collector authored, acceptance blocked. TR.03 can be developed independently without promoting TR.02; TR.04 remains blocked. 0/4 accepted; global 81 and FLO.01–06 unchanged. LOT41 priority retained.
