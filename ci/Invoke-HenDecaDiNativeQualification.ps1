# SPDX-License-Identifier: 0BSD
[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$RepositoryRoot,
      [Parameter(Mandatory=$true)][string]$EvidenceDirectory)
Set-StrictMode -Version Latest
$ErrorActionPreference='Stop'
if(-not $IsWindows){throw 'HENDECADI|HOLD|Windows_required'}
$root=[IO.Path]::GetFullPath($RepositoryRoot)
$out=[IO.Path]::GetFullPath($EvidenceDirectory)
& (Join-Path $root 'ci/Assert-ExternalEvidencePath.ps1') -RepositoryRoot $root -EvidencePath $out
if([IO.File]::Exists($out) -or [IO.Directory]::Exists($out)){throw 'HENDECADI|HOLD|fresh_evidence_required'}
if($out -cnotmatch '^[A-Za-z]:\\' -or ([IO.DriveInfo]::new([IO.Path]::GetPathRoot($out))).DriveType -ne [IO.DriveType]::Fixed){
 throw 'HENDECADI|HOLD|fixed_local_evidence_required'
}
$cmake=Join-Path $env:ProgramFiles 'CMake/bin/cmake.exe'
$ctest=Join-Path $env:ProgramFiles 'CMake/bin/ctest.exe'
foreach($tool in @($cmake,$ctest)){
 if(-not [IO.File]::Exists($tool)){throw 'HENDECADI|HOLD|pinned_tool_missing'}
 $version=@(& $tool --version)
 if($LASTEXITCODE -ne 0 -or $version.Count -lt 1 -or $version[0] -cnotmatch '^(cmake|ctest) version 3\.30\.0$'){
  throw 'HENDECADI|HOLD|pinned_tool_version_required'
 }
}
function Hash([string]$p){(Get-FileHash -LiteralPath $p -Algorithm SHA256).Hash.ToLowerInvariant()}
$files=@('hendecadi/HENDECADI_NATIVE.hpp','hendecadi/HenDecaDi.R','hendecadi/DEKATONGUE_TSV.hpp','hendecadi/DEKATONGUE_CUSTODY.hpp','hendecadi/DEKATONGUE_WINDOWS.hpp','include/JSTAR_Independent_SHA256.hpp','hendecadi/CMakeLists.txt','tests/HENDECADI_NATIVE_test.cpp','tests/DEKATONGUE_TSV_test.cpp','tests/DEKATONGUE_CUSTODY_test.cpp','tests/DEKATONGUE_WINDOWS_test.cpp','ci/Invoke-HenDecaDiNativeQualification.ps1','ci/Assert-ExternalEvidencePath.ps1')
function Snapshot {foreach($file in $files){$file+[char]9+(Hash (Join-Path $root $file))}}
$before=@(Snapshot)
[void][IO.Directory]::CreateDirectory($out)
$fs=Join-Path $out 'filesystem'
& (Join-Path $root 'ci/Assert-ExternalEvidencePath.ps1') -RepositoryRoot $root -EvidencePath $fs
[void][IO.Directory]::CreateDirectory($fs)
$build=Join-Path $out 'build'
$utf8=[Text.UTF8Encoding]::new($false)
function Run-Native([string]$label,[string]$tool,[string[]]$arguments){
 $lines=@(& $tool @arguments 2>&1)
 $code=$LASTEXITCODE
 [IO.File]::WriteAllLines((Join-Path $out ($label+'.log')),[string[]]$lines,$utf8)
 if($code -ne 0){throw ('HENDECADI|HOLD|'+$label+'|exit='+$code)}
}
Run-Native 'configure' $cmake @('-S',(Join-Path $root 'hendecadi'),'-B',$build,'-A','x64','-DFETCHCONTENT_FULLY_DISCONNECTED=ON',('-DDEKATONGUE_FILESYSTEM_EVIDENCE='+$fs))
Run-Native 'build' $cmake @('--build',$build,'--config','Release','--parallel','1')
$tests=[ordered]@{
 HENDECADI_NATIVE='hendecadi_native_test'
 DEKATONGUE_TSV='dekatongue_tsv_test'
 DEKATONGUE_CUSTODY='dekatongue_custody_test'
 DEKATONGUE_WINDOWS='dekatongue_windows_test'
}
$rows=@('schema'+[char]9+'HENDECADI-NATIVE-001','source_claim'+[char]9+[string]$env:GITHUB_SHA,'result'+[char]9+'PASS','release'+[char]9+'HOLD')
foreach($name in $tests.Keys){
 $binary=Join-Path $build ('Release/'+$tests[$name]+'.exe')
 if(-not [IO.File]::Exists($binary)){throw 'HENDECADI|HOLD|binary_missing'}
 $digest=Hash $binary
 Run-Native $name $ctest @('--test-dir',$build,'-C','Release','-R',('^'+$name+'$'),'--no-tests=error','--output-on-failure')
 if((Hash $binary) -cne $digest){throw 'HENDECADI|HOLD|binary_changed'}
 $rows+=($name+[char]9+$digest+[char]9+(Hash (Join-Path $out ($name+'.log'))))
}
foreach($rel in @('filesystem/complete/dekatongue.tsv','filesystem/interrupted/dekatongue.pending')){
 $rows+=($rel+[char]9+(Hash (Join-Path $out $rel)))
}
$after=@(Snapshot)
if(($before -join [char]10) -cne ($after -join [char]10)){throw 'HENDECADI|HOLD|source_changed'}
$receipt=Join-Path $out 'hendecadi-native.tsv'
[IO.File]::WriteAllLines($receipt,[string[]]($rows+$before),$utf8)
Write-Host ('HENDECADI|FOUR_NATIVE_CTEST_PASS|RECEIPT_SHA256='+(Hash $receipt)+'|RELEASE=HOLD')
