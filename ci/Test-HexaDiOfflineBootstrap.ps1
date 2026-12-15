# SPDX-License-Identifier: 0BSD
# Windows negative fixtures only. No valid archive or executable is launched.
[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$EvidenceDirectory)
Set-StrictMode -Version Latest
$ErrorActionPreference='Stop'
if(-not $IsWindows){throw 'HEXADI_REGRESSION|HOLD|Windows_required'}
$root=[IO.Path]::GetFullPath($EvidenceDirectory)
if([IO.File]::Exists($root) -or [IO.Directory]::Exists($root)){
 throw 'HEXADI_REGRESSION|HOLD|fresh_evidence_required'
}
$guard=Join-Path $PSScriptRoot 'Assert-ExternalEvidencePath.ps1'
& $guard -RepositoryRoot ([IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))) -EvidencePath $root
[void][IO.Directory]::CreateDirectory($root)
$script=Join-Path $PSScriptRoot 'Install-HexaDiPowerShell.ps1'
$before=(Get-FileHash -LiteralPath $script -Algorithm SHA256).Hash
function Assert-Hold([string]$label,[string]$archive,[string]$dest,[string]$reason){
 $caught=$false
 try { & $script -ArchivePath $archive -DestinationDirectory $dest }
 catch {
  if($_.Exception.Message -cne ('HEXADI_BOOT|HOLD|'+$reason)){throw}
  $caught=$true
 }
 if(-not $caught){throw ('HEXADI_REGRESSION|HOLD|unexpected_success|'+$label)}
 Write-Host ('HEXADI_REGRESSION|PASS|'+$label)
}
$missing=Join-Path $root 'missing.zip'
$corrupt=Join-Path $root 'corrupt.zip'
[IO.File]::WriteAllBytes($corrupt,[byte[]]@(1,2,3,4))
$inputHash=(Get-FileHash -LiteralPath $corrupt -Algorithm SHA256).Hash
$dest=Join-Path $root 'unused'
Assert-Hold 'UNSTAGED' '' $dest 'offline_pinned_archive_not_staged'
Assert-Hold 'MISSING' $missing $dest 'offline_archive_missing'
Assert-Hold 'CORRUPT' $corrupt $dest 'offline_archive_sha256_mismatch'
if([IO.Directory]::Exists($dest) -or [IO.File]::Exists($dest)){
 throw 'HEXADI_REGRESSION|HOLD|negative_fixture_created_output'
}
$occupied=Join-Path $root 'occupied'
[void][IO.Directory]::CreateDirectory($occupied)
$marker=Join-Path $occupied 'preserve.txt'
[IO.File]::WriteAllText($marker,'KEEP')
Assert-Hold 'OCCUPIED' $corrupt $occupied 'output_not_fresh'
Assert-Hold 'UNC_REJECTED' '\\invalid.invalid\share\archive.zip' $dest 'local_drive_required'
if([IO.File]::ReadAllText($marker) -cne 'KEEP' -or
 (Get-FileHash -LiteralPath $corrupt -Algorithm SHA256).Hash -cne $inputHash -or
 (Get-FileHash -LiteralPath $script -Algorithm SHA256).Hash -cne $before){
 throw 'HEXADI_REGRESSION|HOLD|source_or_evidence_mutation'
}
Write-Host 'HEXADI_REGRESSION|NEGATIVE_FIXTURES=5|NO_VALID_ARCHIVE_EXECUTED|RELEASE=HOLD'
