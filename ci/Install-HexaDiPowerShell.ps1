# SPDX-License-Identifier: 0BSD
# Offline admission of the existing frozen PowerShell archive pin.
# The pin is inherited from the previous bootstrap, not newly authenticated.
[CmdletBinding()]
param(
 [Parameter(Mandatory=$true)][string]$DestinationDirectory,
 [string]$ArchivePath=$env:HEXADI_PINNED_ARCHIVE
)
Set-StrictMode -Version Latest
$ErrorActionPreference='Stop'
if(-not $IsWindows){throw 'HEXADI_BOOT|HOLD|Windows_required'}
$expectedVersion='7.7.0'
$expectedDigest='7c74e03b20a75b59715847439d046a6214b1863ee79b187872980f139bb4a05f'
if([string]::IsNullOrWhiteSpace($ArchivePath)){
 throw 'HEXADI_BOOT|HOLD|offline_pinned_archive_not_staged'
}
$source=[IO.Path]::GetFullPath($ArchivePath)
$dest=[IO.Path]::GetFullPath($DestinationDirectory)
# Only absolute local drive paths; no UNC or device paths.
foreach($path in @($source,$dest)){
 if($path -cnotmatch '^[A-Za-z]:[\\/]'){throw 'HEXADI_BOOT|HOLD|local_drive_required'}
 $drive=[IO.DriveInfo]::new([IO.Path]::GetPathRoot($path))
 if($drive.DriveType -ne [IO.DriveType]::Fixed){throw 'HEXADI_BOOT|HOLD|fixed_local_drive_required'}
 $cursor=$path
 while(-not [string]::IsNullOrEmpty($cursor)){
  if([IO.File]::Exists($cursor) -or [IO.Directory]::Exists($cursor)){
   if(([IO.File]::GetAttributes($cursor) -band [IO.FileAttributes]::ReparsePoint) -ne 0){
    throw 'HEXADI_BOOT|HOLD|reparse_path_forbidden'
   }
  }
  $parent=[IO.Path]::GetDirectoryName($cursor)
  if($parent -ceq $cursor){break}
  $cursor=$parent
 }
}
if(-not [IO.File]::Exists($source)){throw 'HEXADI_BOOT|HOLD|offline_archive_missing'}
if([IO.Directory]::Exists($dest) -or [IO.File]::Exists($dest)){throw 'HEXADI_BOOT|HOLD|output_not_fresh'}
# Reject corrupt inputs before creating any output. Copy without overwrite,
# then verify the staged bytes independently before extraction.
$inputHash=(Get-FileHash -LiteralPath $source -Algorithm SHA256).Hash.ToLowerInvariant()
if($inputHash -cne $expectedDigest){throw 'HEXADI_BOOT|HOLD|offline_archive_sha256_mismatch'}
[void][IO.Directory]::CreateDirectory($dest)
$zip=Join-Path $dest 'official-powershell.zip'
[IO.File]::Copy($source,$zip,$false)
$actual=(Get-FileHash -LiteralPath $zip -Algorithm SHA256).Hash.ToLowerInvariant()
if($actual -cne $expectedDigest){throw 'HEXADI_BOOT|HOLD|staged_archive_sha256_mismatch'}
$install=Join-Path $dest 'extracted'
Expand-Archive -LiteralPath $zip -DestinationPath $install
$exe=Join-Path $install 'pwsh.exe'
if(-not [IO.File]::Exists($exe)){throw 'HEXADI_BOOT|HOLD|pwsh_missing'}
[string[]]$observed=@(& $exe -NoLogo -NoProfile -NonInteractive -Command '$PSVersionTable.PSVersion.ToString()')
if($LASTEXITCODE -ne 0 -or $observed.Count -ne 1 -or $observed[0] -cne $expectedVersion){
 throw 'HEXADI_BOOT|HOLD|actual_powershell_version_mismatch'
}
Write-Host ('HEXADI_BOOT|PASS|TAG=v'+$expectedVersion+
 '|OFFICIAL_RELEASE_SHA256='+$actual+'|PROCESS_VERSION='+$observed[0]+
 '|CUSTODY=OFFLINE_PINNED|FROZEN=YES|RELEASE=HOLD')
