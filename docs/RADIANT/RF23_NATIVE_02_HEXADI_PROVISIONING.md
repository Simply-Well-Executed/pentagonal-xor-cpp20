<!-- SPDX-License-Identifier: 0BSD -->
# RF.23 NATIVE.02 / HEXADI offline provisioning diagnosis
RELEASE HOLD. Reviewed HEAD 2627c27d2393ed2f5acf07e94616d703666fb55b, PR453 open draft unmerged. Repository update 2026-12-21T15:47:14+00:00. Predecessor 8b52cfbf549e7d63c64f6cd9bb13b926d277da3b reconciled: one additive NATIVE.01 evidence document, 38 lines, zero deletions. [NATIVE.01](RF23_NATIVE_01_WORKFLOW_EVIDENCE.md) blob 2b82d3de1e52ab68aad6ad48f22a914dc27928f6.
## Current failure receipt
Push query scoped to reviewed HEAD returns HEXADI run 50838016329 failure; job 156902378123, step 3 failure, steps 4 and 5 skipped, custody step successful. At 2026-12-21T15:47:29.8424262+00:00 log identifies ci/Install-HexaDiPowerShell.ps1:15 under source directory prefix 2627c27. At 2026-12-21T15:47:29.8427733+00:00 observed HEXADI_BOOT|HOLD|offline_pinned_archive_not_staged; exit 1 at 2026-12-21T15:47:30.0825409+00:00. Log invokes installer with DestinationDirectory only. This independently refreshes the failure at a new documentation HEAD, without transferring prior run results. Full checkout/tree identity still not independently authenticated. Historical run 50837342127 remains separately recorded.
## Source contract readback
| Path | GitHub-reported blob |
| --- | --- |
| ci/Install-HexaDiPowerShell.ps1 | 2435acf889b64ef4132ee9703f991dbb53f11236 |
| ci/Invoke-HexaDiQualification.ps1 | 40d068caacf5f719ce92418d883b189a2a6578fe |
Installer accepts explicit ArchivePath or defaults to HEXADI_PINNED_ARCHIVE. Inherited version 7.7.0 and SHA256 7c74e03b20a75b59715847439d046a6214b1863ee79b187872980f139bb4a05f are frozen, not newly authenticated. Blank archive input fails before hash or version checks. Existing input checks cover Windows, normalized fixed local drive paths, existing reparse points, missing archive, fresh destination, input digest, copy without overwrite, staged digest, extracted pwsh.exe and exact observed process version. Qualification additionally requires Windows x64 and actual version 7.7.0, fresh external evidence directory, nine canonical PentaDi reference records, source hashes, embedded CSharp/PowerShell comparison, negative OR masking canary, 255 laps, ledger readback and source stability. This existing historical lane is not MSVC C++20 qualification or permission to introduce new languages. No execution of scripts or embedded code performed here.
## Proposed compliant provisioning boundary
1. Obtain and independently authenticate official release identity, architecture, archive digest and license/attribution through an explicitly approved acquisition/custody process outside offline qualification. No archive or verified publisher receipt available to this audit; do not assert pin exists or is correct. If pin cannot be authenticated, preserve it and escalate discrepancy; never silently repin.
2. Authorized custodian stages exact verified archive on a fixed local Windows drive in controlled non-reparse directory with restricted write access. Record source identity, full SHA256, size, publisher evidence, custody transfer and UTC timestamp. No secret/path fabrication; no automatic download.
3. In an approved native environment supply explicit ArchivePath or HEXADI_PINNED_ARCHIVE to unchanged installer, with fresh destination. Verify actual input and staged digest and version receipt. Retain original failure logs. No online fallback, fake archive, checksum substitution or bypass.
4. Execute existing qualification only under separately approved lane policy; capture exact source/runner identity, output, exit code, 255-witness ledger and negative canary. Keep PentaDi and RADIANT MSVC/CTest evidence independent. Hosted runner source zipball acquisition is network activity; it does not establish full offline execution compliance. Do not edit workflows to inject a network path or weaken policy.
## Proposed acceptance matrix (not executed)
| Input condition | Required result |
| --- | --- |
| Blank archive | offline_pinned_archive_not_staged; no output |
| Nonfixed/UNC or existing reparse path | reject; no admission |
| Absent archive | offline_archive_missing |
| Existing destination | output_not_fresh; preserve existing bytes |
| Incorrect input digest | offline_archive_sha256_mismatch; no destination creation |
| Staged bytes differ | staged_archive_sha256_mismatch; no extraction |
| Missing executable / wrong actual version | HOLD; preserve failed staging evidence |
| Verified archive and exact version | bootstrap PASS only, not release |
| Wrong architecture / version in qualification | pinned_PowerShell_7_7_0_Windows_x64_required |
| Valid admitted lane, independent oracle and canary | require actual 255 receipts and exact exit status |
Review path normalization versus raw absolute-path requirement, reparse/TOCTOU and source/destination race protection, archive entry safety, extracted binary provenance and partial staging cleanup under exclusive custody. These are review obligations, not demonstrated exploits or proven implementation failures. No source or workflow edits authorized by diagnosis alone.
## Disposition
NATIVE.02 diagnosis and remediation specification candidate complete upon verified commit; provisioning and execution remain HOLD. No approved archive, authorized staging host or independently verified publisher receipt obtained. No reruns, installation, pin change, workflow change or source mutation. NATIVE.03 next: inspect JSTAR process audit and TRIFORCE current exact-run evidence; preserve fail-closed integrity. NATIVE.04 individual LADDERDI logs, .05 CMake/CTest inventory, .06 approved native execution, .07 independent oracle/resource evidence, .08 consolidation. RADIANT candidates 22/24, accepted 0/24; V01 initial review 14/20, accepted 0/20. Preserve original topology, SC01, authentication, frozen refs, 0BSD, STD-free MSVC-only C++20 core, CMake 3.30.0, PowerShell 7.7.0, 4096-byte pages, aggregate 4294967296-byte runtime cap, 34359738368-byte logical capacity. RELEASE HOLD.
