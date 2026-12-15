# SPDX-License-Identifier: 0BSD
[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$RepositoryRoot,
      [Parameter(Mandatory=$true)][string]$EvidenceDirectory)
Set-StrictMode -Version Latest
$ErrorActionPreference='Stop'
if(-not $IsWindows){throw 'TRIDECADI|HOLD|Windows_required'}
$root=[IO.Path]::GetFullPath($RepositoryRoot)
$out=[IO.Path]::GetFullPath($EvidenceDirectory)
& (Join-Path $root 'ci/Assert-ExternalEvidencePath.ps1') -RepositoryRoot $root -EvidencePath $out
if([IO.File]::Exists($out) -or [IO.Directory]::Exists($out)){throw 'TRIDECADI|HOLD|fresh_evidence_required'}
$cmake=Join-Path $env:ProgramFiles 'CMake/bin/cmake.exe'
$ctest=Join-Path $env:ProgramFiles 'CMake/bin/ctest.exe'
foreach($tool in @($cmake,$ctest)){
 if(-not [IO.File]::Exists($tool)){throw 'TRIDECADI|HOLD|pinned_tool_missing'}
 $version=@(& $tool --version)
 if($LASTEXITCODE -ne 0 -or $version.Count -lt 1 -or $version[0] -cnotmatch '^(cmake|ctest) version 3\.30\.0$'){
  throw 'TRIDECADI|HOLD|pinned_tool_version_required'
 }
}
$files=@('tridecadi/TRIDECADI_NATIVE.hpp','tridecadi/TriDecaDi.ml','tridecadi/CMakeLists.txt','tests/TRIDECADI_NATIVE_test.cpp','ci/Invoke-TriDecaDiNativeQualification.ps1','ci/Assert-ExternalEvidencePath.ps1')
function Snapshot {
 foreach($file in $files){
  $hash=(Get-FileHash -LiteralPath (Join-Path $root $file) -Algorithm SHA256).Hash.ToLowerInvariant()
  $file+[char]9+$hash
 }
}
$before=@(Snapshot)
[void][IO.Directory]::CreateDirectory($out)
$build=Join-Path $out 'build'
function Run-Native([string]$label,[string]$tool,[string[]]$arguments){
 $log=Join-Path $out ($label+'.log')
 $lines=@(& $tool @arguments 2>&1)
 $code=$LASTEXITCODE
 [IO.File]::WriteAllLines($log,[string[]]$lines,[Text.UTF8Encoding]::new($false))
 if($code -ne 0){throw ('TRIDECADI|HOLD|'+$label+'|exit='+$code)}
}
Run-Native 'configure' $cmake @('-S',(Join-Path $root 'tridecadi'),'-B',$build,'-A','x64','-DFETCHCONTENT_FULLY_DISCONNECTED=ON')
Run-Native 'build' $cmake @('--build',$build,'--config','Release','--parallel','1','--target','tridecadi_native_test')
$binary=Join-Path $build 'Release/tridecadi_native_test.exe'
if(-not [IO.File]::Exists($binary)){throw 'TRIDECADI|HOLD|binary_missing'}
$binaryHash=(Get-FileHash -LiteralPath $binary -Algorithm SHA256).Hash.ToLowerInvariant()
Run-Native 'ctest' $ctest @('--test-dir',$build,'-C','Release','-R','^TRIDECADI_NATIVE$','--no-tests=error','--output-on-failure')
if((Get-FileHash -LiteralPath $binary -Algorithm SHA256).Hash.ToLowerInvariant() -cne $binaryHash){throw 'TRIDECADI|HOLD|binary_changed'}
$after=@(Snapshot)
if(($before -join [char]10) -cne ($after -join [char]10)){throw 'TRIDECADI|HOLD|source_changed'}
$receipt=Join-Path $out 'tridecadi-native.tsv'
$rows=@('schema'+[char]9+'TRIDECADI-NATIVE-001','source_claim'+[char]9+[string]$env:GITHUB_SHA,'binary_sha256'+[char]9+$binaryHash,'ctest_sha256'+[char]9+(Get-FileHash -LiteralPath (Join-Path $out 'ctest.log') -Algorithm SHA256).Hash.ToLowerInvariant(),'result'+[char]9+'PASS','release'+[char]9+'HOLD')+$before
[IO.File]::WriteAllLines($receipt,[string[]]$rows,[Text.UTF8Encoding]::new($false))
Write-Host ('TRIDECADI|NATIVE_CTEST_PASS|RECEIPT_SHA256='+(Get-FileHash -LiteralPath $receipt -Algorithm SHA256).Hash.ToLowerInvariant()+'|RELEASE=HOLD')
