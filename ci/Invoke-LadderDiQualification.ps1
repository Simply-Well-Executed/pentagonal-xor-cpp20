# SPDX-License-Identifier: 0BSD
# LADDERDI-002: fail-closed foreign dispatch retirement; native migration pending.
# No installs, remote includes, dependency downloads, RPC, or auto-merges.
# Unavailable/policy-invalid lanes are HOLD, never fabricated PASS.
[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$RepositoryRoot,
      [Parameter(Mandatory=$true)][string]$EvidenceDirectory,
      [ValidateSet('All','HeptaDi','OctaDi','NonaDi','EnneaDi','DecaDi','UnDecaDi','HenDecaDi','DoDecaDi','TriDecaDi')][string]$Lane='All')
Set-StrictMode -Version Latest
$ErrorActionPreference='Stop'
$root=[IO.Path]::GetFullPath($RepositoryRoot)
$out=[IO.Path]::GetFullPath($EvidenceDirectory)
$utf8=[Text.UTF8Encoding]::new($false,$true)
if(-not [IO.Directory]::Exists($root) -or [IO.Directory]::Exists($out) -or
   $out -ceq $root -or $out.StartsWith($root+[IO.Path]::DirectorySeparatorChar,[StringComparison]::OrdinalIgnoreCase)){
 throw 'LADDERDI|HOLD|source_missing_or_output_not_fresh_external'
}
[void][IO.Directory]::CreateDirectory($out)
$items=[Collections.Generic.List[string]]::new()
$items.Add('lane'+[char]9+'status'+[char]9+'toolchain_version'+[char]9+
 'source_sha256'+[char]9+'binary_sha256_or_missing'+[char]9+'note')
$failure=0
function Record([string]$lane,[string]$status,[string]$version,[string]$source,[string]$binary,[string]$note){
 $script:items.Add(@($lane,$status,$version,$source,$binary,$note)-join ([char]9))
 Write-Host ('LADDERDI|'+$lane+'|'+$status+'|VERSION='+$version+'|'+$note+'|RELEASE=HOLD')
 if($status -cne 'PASS'){$script:failure++}
}
function Hash([string]$path){return (Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash.ToLowerInvariant()}
function Run([string]$lane,[string]$tool,[string[]]$arguments){
 $stdout=Join-Path $out ($lane+'.stdout.txt')
 $stderr=Join-Path $out ($lane+'.stderr.txt')
 # Arguments are passed as an array directly; no shell or expression evaluation.
 $output=@(& $tool @arguments 2>&1)
 $status=$LASTEXITCODE
 [IO.File]::WriteAllText($stdout,([string]::Join([string][char]10,$output)+[char]10),$utf8)
 [IO.File]::WriteAllText($stderr,('exit='+$status+[char]10),$utf8)
 return [pscustomobject]@{Exit=$status;Text=([string]::Join([string][char]10,$output))}
}
function Find([string]$environment,[string]$executable){
 $hint=[Environment]::GetEnvironmentVariable($environment)
 if(-not [string]::IsNullOrWhiteSpace($hint)){
  $full=[IO.Path]::GetFullPath($hint)
  if([IO.File]::Exists($full)){return $full}
  return $null
 }
 $candidates=@(Get-Command $executable -CommandType Application -ErrorAction SilentlyContinue)
 if($candidates.Count -eq 0){return $null}
 # Pin the single first resolved executable, never concatenate PATH matches.
 return [string]$candidates[0].Source
}
$definitions=[ordered]@{
 HeptaDi='heptadi/HeptaDiLua3L.lua'
 EnneaDi='enneadi/EnneaDi.rs'
 DecaDi='decadi/DecaDi.go'
 UnDecaDi='undecadi/UnDecaDi.asm'
 DoDecaDi='dodecadi/DoDecaDi.pl'
 TriDecaDi='tridecadi/TriDecaDi.ml'
 NonaDi='nonadi/Invoke-NonaDiSelfExclude.ps1'
 OctaDi='octadi/G_SHARP.hpp'
}
if($Lane -ceq 'All' -or $Lane -ceq 'HeptaDi'){
 # No executable lookup, invocation, download or foreign compiler fallback.
 $legacy=Join-Path $root 'heptadi/HeptaDiLua3L.lua'
 $digest=if([IO.File]::Exists($legacy)){Hash $legacy}else{'HISTORICAL_SOURCE_NOT_IN_ACTIVE_TREE'}
 Record 'HeptaDi' 'HOLD' 'NATIVE_CPP20_MIGRATION_REQUIRED' $digest 'NOT_EXECUTED' 'foreign_dispatch_disabled_native_source_and_CTest_receipts_required'
}
if($Lane -ceq 'All' -or $Lane -ceq 'NonaDi'){
 $beforeCount=$items.Count
 try {
$non=Join-Path $root $definitions.NonaDi
$nonOut=Join-Path $out 'nona-evidence'
$nonRun=Run 'nona-self-exclude' (Get-Command pwsh).Source @('-NoLogo','-NoProfile','-NonInteractive','-File',$non,'-RepositoryRoot',$root,'-EvidenceDirectory',$nonOut)
Record 'NonaDi' $(if($nonRun.Exit -eq 0){'PASS'}else{'HOLD'}) 'SELF_EXCLUDE' (Hash $non) 'NOT_EXECUTED' ('active_node_candidate_exit='+$nonRun.Exit)
 }catch{
  Write-Host 'LADDERDI|NonaDi|HOLD|lane_exception'
  if($items.Count -eq $beforeCount){Record 'NonaDi' 'HOLD' 'LANE_EXCEPTION' 'NONE' 'NONE' 'see_native_diagnostics'}else{throw}
 }
}
if($Lane -ceq 'All' -or $Lane -ceq 'EnneaDi'){
 # No executable lookup, invocation, download or foreign compiler fallback.
 $legacy=Join-Path $root 'enneadi/EnneaDi.rs'
 $digest=if([IO.File]::Exists($legacy)){Hash $legacy}else{'HISTORICAL_SOURCE_NOT_IN_ACTIVE_TREE'}
 Record 'EnneaDi' 'HOLD' 'NATIVE_CPP20_MIGRATION_REQUIRED' $digest 'NOT_EXECUTED' 'foreign_dispatch_disabled_native_source_and_CTest_receipts_required'
}
if($Lane -ceq 'All' -or $Lane -ceq 'DecaDi'){
 # No executable lookup, invocation, download or foreign compiler fallback.
 $legacy=Join-Path $root 'decadi/DecaDi.go'
 $digest=if([IO.File]::Exists($legacy)){Hash $legacy}else{'HISTORICAL_SOURCE_NOT_IN_ACTIVE_TREE'}
 Record 'DecaDi' 'HOLD' 'NATIVE_CPP20_MIGRATION_REQUIRED' $digest 'NOT_EXECUTED' 'foreign_dispatch_disabled_native_source_and_CTest_receipts_required'
}
if($Lane -ceq 'All' -or $Lane -ceq 'UnDecaDi'){
 $beforeCount=$items.Count
 try {
$asm=Join-Path $root $definitions.UnDecaDi
$cpp=Join-Path $root 'undecadi/UnDecaDiTest.cpp'
$masm=Find 'UNDECADI_ML64_EXE' 'ml64.exe'
$cl=Find 'UNDECADI_CL_EXE' 'cl.exe'
if($null -eq $masm -or $null -eq $cl){
 # Reuse the proven native PentaDi Visual Studio environment initialization.
 $vswhere=Join-Path ([Environment]::GetFolderPath('ProgramFilesX86')) 'Microsoft Visual Studio/Installer/vswhere.exe'
 if([IO.File]::Exists($vswhere)){
  $installations=@(& $vswhere -latest -products '*' -requires 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64' -property installationPath)
  if($installations.Count -eq 1 -and -not [string]::IsNullOrWhiteSpace($installations[0])){
   $init=Join-Path $installations[0] 'Common7/Tools/Launch-VsDevShell.ps1'
   if([IO.File]::Exists($init)){
    & $init -Arch amd64 -HostArch amd64 -SkipAutomaticLocation
    $masm=Find 'UNDECADI_ML64_EXE' 'ml64.exe'
    $cl=Find 'UNDECADI_CL_EXE' 'cl.exe'
   }
  }
 }
}
if($null -eq $masm -or $null -eq $cl -or -not [IO.File]::Exists($cpp)){
 Record 'UnDecaDi' 'HOLD' 'MSVC_MASM_NOT_PROVISIONED' (Hash $asm) 'NONE' 'must_compile_MASM_x64_and_ISO_CXX20_O2'
}else{
 $obj=Join-Path $out 'undeca.obj'
 $exe=Join-Path $out 'undeca.exe'
 $a=Run 'undeca-asm' $masm @('/nologo','/c',('/Fo'+$obj),$asm)
 if($a.Exit -eq 0 -and [IO.File]::Exists($obj)){
  $b=Run 'undeca-link' $cl @('/nologo','/O2','/std:c++20',$cpp,$obj,('/Fe:'+ $exe))
  if($b.Exit -eq 0 -and [IO.File]::Exists($exe)){
   $q=Run 'undeca-test' $exe @()
   Record 'UnDecaDi' $(if($q.Exit -eq 0){'PASS'}else{'HOLD'}) 'MSVC_MASM_LOCALLY_PROVISIONED' (Hash $asm) (Hash $exe) ('native_exit='+$q.Exit)
  }else{Record 'UnDecaDi' 'HOLD' 'MSVC_MASM' (Hash $asm) 'NONE' 'CXX20_O2_link_failed'}
 }else{Record 'UnDecaDi' 'HOLD' 'MSVC_MASM' (Hash $asm) 'NONE' 'ml64_compile_failed'}
}
 }catch{
  Write-Host 'LADDERDI|UnDecaDi|HOLD|lane_exception'
  if($items.Count -eq $beforeCount){Record 'UnDecaDi' 'HOLD' 'LANE_EXCEPTION' 'NONE' 'NONE' 'see_native_diagnostics'}else{throw}
 }
}
if($Lane -ceq 'All' -or $Lane -ceq 'DoDecaDi'){
 # No executable lookup, invocation, download or foreign compiler fallback.
 $legacy=Join-Path $root 'dodecadi/DoDecaDi.pl'
 $digest=if([IO.File]::Exists($legacy)){Hash $legacy}else{'HISTORICAL_SOURCE_NOT_IN_ACTIVE_TREE'}
 Record 'DoDecaDi' 'HOLD' 'NATIVE_CPP20_MIGRATION_REQUIRED' $digest 'NOT_EXECUTED' 'foreign_dispatch_disabled_native_source_and_CTest_receipts_required'
}
if($Lane -ceq 'All' -or $Lane -ceq 'TriDecaDi'){
 # No executable lookup, invocation, download or foreign compiler fallback.
 $legacy=Join-Path $root 'tridecadi/TriDecaDi.ml'
 $digest=if([IO.File]::Exists($legacy)){Hash $legacy}else{'HISTORICAL_SOURCE_NOT_IN_ACTIVE_TREE'}
 Record 'TriDecaDi' 'HOLD' 'NATIVE_CPP20_MIGRATION_REQUIRED' $digest 'NOT_EXECUTED' 'foreign_dispatch_disabled_native_source_and_CTest_receipts_required'
}
if($Lane -ceq 'All' -or $Lane -ceq 'OctaDi'){
 $beforeCount=$items.Count
 try {
# Native CTest receipts must be obtained separately; do not promote retirement.
Record 'OctaDi' 'HOLD' 'NATIVE_CPP20' (Hash (Join-Path $root 'octadi/G_SHARP.hpp')) 'NOT_BUNDLED' 'native_CTest_evidence_required'
 }catch{
  Write-Host 'LADDERDI|OctaDi|HOLD|lane_exception'
  if($items.Count -eq $beforeCount){Record 'OctaDi' 'HOLD' 'LANE_EXCEPTION' 'NONE' 'NONE' 'see_native_diagnostics'}else{throw}
 }
}
if($Lane -ceq 'All' -or $Lane -ceq 'HenDecaDi'){
 # No executable lookup, invocation, download or foreign compiler fallback.
 $legacy=Join-Path $root 'hendecadi/HenDecaDi.R'
 $digest=if([IO.File]::Exists($legacy)){Hash $legacy}else{'HISTORICAL_SOURCE_NOT_IN_ACTIVE_TREE'}
 Record 'HenDecaDi' 'HOLD' 'NATIVE_CPP20_MIGRATION_REQUIRED' $digest 'NOT_EXECUTED' 'foreign_dispatch_disabled_native_source_and_CTest_receipts_required'
}
$expectedCount=if($Lane -ceq 'All'){9}else{1}
if($items.Count -ne ($expectedCount+1)){throw 'LADDERDI|HOLD|lane_count_mismatch'}
$receipt=Join-Path $out 'ladderdi-qualification.tsv'
[IO.File]::WriteAllLines($receipt,$items,$utf8)
Write-Host ('LADDERDI|SUMMARY|PASS='+($items.Count-1-$failure)+'|HOLD='+$failure+
 '|RECEIPT_SHA256='+(Hash $receipt)+'|NO_AUTO_MERGE|RELEASE=HOLD')
if($failure -gt 0){throw 'LADDERDI|HOLD|not_all_lanes_qualified'}
