# Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824
# 
# Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.
# 
# THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
# SPDX-License-Identifier: 0BSD
# Author-only artifact. Run locally only with explicit authorization.
# Collects evidence, never grants acceptance, never downloads or invokes Git/network.
param(
 [Parameter(Mandatory)][string]$RepositoryRoot,
 [Parameter(Mandatory)][string]$EvidenceDirectory,
 [Parameter(Mandatory)][ValidatePattern('^[0-9a-fA-F]{40}$')][string]$SourceCommit,
 [Parameter(Mandatory)][ValidateSet('R01','R02','R03','R04','R05','R06_EM','R06_ACOUSTICS','R06_BOUNDARY','R06_HYDRO','R06_INTEGRATION','R07')][string]$Lab,
 [Parameter(Mandatory)][switch]$OfflineConfirmed
)
$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $false
if (!$IsWindows -or $PSVersionTable.PSVersion.ToString() -ne '7.7.0' -or !$OfflineConfirmed) {
 throw 'HOLD: Windows, PowerShell 7.7.0 and operator offline confirmation required.'
}
$root = (Resolve-Path -LiteralPath $RepositoryRoot).Path
$source = Join-Path $root ('labs/BIOFIZZ/FLEC_' + $Lab)
if (!(Test-Path -LiteralPath (Join-Path $source 'CMakeLists.txt'))) { throw 'HOLD: lab not found.' }
if (Test-Path -LiteralPath $EvidenceDirectory) { throw 'HOLD: evidence directory must be new.' }
$evidence = (New-Item -ItemType Directory -Path $EvidenceDirectory).FullName
$build = Join-Path $evidence 'build'
$manifest = Join-Path $evidence 'source-manifest.tsv'
$receipt = Join-Path $evidence 'receipt.txt'
function Stamp { [DateTimeOffset]::UtcNow.ToString('o') }
function Record([string]$line) { Add-Content -LiteralPath $receipt -Value $line -Encoding utf8 }
function Invoke-Logged([string]$exe,[string[]]$argv,[string]$name) {
 $log = Join-Path $evidence ($name + '.txt')
 Record ('start|' + $name + '|' + (Stamp))
 & $exe @argv 2>&1 | Out-File -LiteralPath $log -Encoding utf8
 $code = $LASTEXITCODE
 Record ('exit|' + $name + '|' + $code + '|' + (Stamp))
 if ($code -ne 0) { throw ('HOLD: command failed: ' + $name) }
}
Record ('start_utc|' + (Stamp))
Record ('source_commit_operator_claim|' + $SourceCommit)
Record ('lab|' + $Lab)
Record 'offline_operator_claim|true'
Record 'release|HOLD'
Record 'acceptance|NONE'
try {
 $cmake = (Get-Command cmake.exe -CommandType Application).Source
 $ctest = (Get-Command ctest.exe -CommandType Application).Source
 $dumpbin = (Get-Command dumpbin.exe -CommandType Application).Source
 Invoke-Logged $cmake @('--version') 'cmake-version'
 Invoke-Logged $ctest @('--version') 'ctest-version'
 if ((Get-Content -LiteralPath (Join-Path $evidence 'cmake-version.txt') -TotalCount 1) -ne 'cmake version 3.30.0' -or
     (Get-Content -LiteralPath (Join-Path $evidence 'ctest-version.txt') -TotalCount 1) -ne 'ctest version 3.30.0') {
  throw 'HOLD: pinned CMake/CTest required.'
 }
 $inputs = @(Get-ChildItem -LiteralPath (Join-Path $root 'shared') -File -Filter 'BIOFIZZ_FLEC_*.hpp')
 $inputs += @(Get-ChildItem -LiteralPath $source -File)
 $inputs | Sort-Object FullName | ForEach-Object {
  $hash = (Get-FileHash -LiteralPath $_.FullName -Algorithm SHA256).Hash
  $relative = [IO.Path]::GetRelativePath($root,$_.FullName)
  $hash + [char]9 + $relative
 } | Set-Content -LiteralPath $manifest -Encoding utf8
 Invoke-Logged $cmake @('-S',$source,'-B',$build,'-G','Visual Studio 17 2022','-A','x64') 'configure'
 Invoke-Logged $cmake @('--build',$build,'--config','Release','--verbose') 'build'
 $bins = @(Get-ChildItem -LiteralPath (Join-Path $build 'Release') -File -Filter '*.exe' | Sort-Object Name)
 if ($bins.Count -eq 0) { throw 'HOLD: no qualification binaries.' }
 foreach ($bin in $bins) {
  Record ('binary_sha256|' + $bin.Name + '|' + (Get-FileHash -LiteralPath $bin.FullName -Algorithm SHA256).Hash)
  Invoke-Logged $dumpbin @('/headers',$bin.FullName) ($bin.BaseName + '-headers')
  Invoke-Logged $dumpbin @('/imports',$bin.FullName) ($bin.BaseName + '-imports')
  Invoke-Logged $dumpbin @('/dependents',$bin.FullName) ($bin.BaseName + '-dependents')
 }
 Invoke-Logged $ctest @('--test-dir',$build,'-C','Release','--output-on-failure','--no-tests=error') 'ctest'
 Record 'command_collection|COMPLETED'
 Record 'binary_dependency_review|PENDING'
 Record 'independent_oracle_review|PENDING'
 Record 'case_level_counts|NOT_ESTABLISHED_BY_CTEST'
} catch {
 Record ('command_collection|HOLD|' + $_.Exception.Message)
 throw
} finally {
 Record ('end_utc|' + (Stamp))
 Record 'release|HOLD'
 Get-ChildItem -LiteralPath $evidence -File | Sort-Object Name | ForEach-Object {
  (Get-FileHash -LiteralPath $_.FullName -Algorithm SHA256).Hash + [char]9 + $_.Name
 } | Set-Content -LiteralPath (Join-Path $evidence 'evidence-sha256.tsv') -Encoding utf8
}
