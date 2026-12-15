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
 $beforeCount=$items.Count
 try {
# Execute the native qualification in fresh external custody. Never accept
# an existing receipt or promote a source-only migration.
$heptaOut=Join-Path $out 'hepta-native'
$heptaSource=Join-Path $root 'heptadi/HEPTADI_NATIVE.hpp'
$heptaBefore=Hash $heptaSource
& (Join-Path $root 'ci/Invoke-HeptaDiNativeQualification.ps1') -RepositoryRoot $root -EvidenceDirectory $heptaOut
$heptaReceipt=Join-Path $heptaOut 'heptadi-native.tsv'
$heptaBinary=Join-Path $heptaOut 'build/Release/heptadi_native_test.exe'
if(-not [IO.File]::Exists($heptaReceipt) -or -not [IO.File]::Exists($heptaBinary) -or (Hash $heptaSource) -cne $heptaBefore){
 throw 'HEPTADI|HOLD|fresh_receipt_or_source_custody_missing'
}
$heptaRows=@([IO.File]::ReadAllLines($heptaReceipt))
if($heptaRows.Count -ne 12 -or $heptaRows[0] -cne ('schema'+[char]9+'HEPTADI-NATIVE-001') -or
 $heptaRows[2] -cne ('binary_sha256'+[char]9+(Hash $heptaBinary)) -or
 $heptaRows[3] -cne ('ctest_sha256'+[char]9+(Hash (Join-Path $heptaOut 'ctest.log'))) -or
 $heptaRows[4] -cne ('result'+[char]9+'PASS') -or
 $heptaRows[5] -cne ('release'+[char]9+'HOLD')){
 throw 'HEPTADI|HOLD|receipt_mismatch'
}
$heptaFiles=@('heptadi/HEPTADI_NATIVE.hpp','heptadi/HeptaDiLua3L.lua','heptadi/CMakeLists.txt','tests/HEPTADI_NATIVE_test.cpp','ci/Invoke-HeptaDiNativeQualification.ps1','ci/Assert-ExternalEvidencePath.ps1')
for($i=0;$i -lt $heptaFiles.Count;$i++){
 if($heptaRows[6+$i] -cne ($heptaFiles[$i]+[char]9+(Hash (Join-Path $root $heptaFiles[$i])))){
  throw 'HEPTADI|HOLD|receipt_source_mismatch'
 }
}
Record 'HeptaDi' 'PASS' 'MSVC_CPP20_CMAKE_3.30.0' $heptaBefore (Hash $heptaBinary) ('native_CTest_receipt_sha256='+(Hash $heptaReceipt))
 }catch{
  Write-Host 'LADDERDI|HeptaDi|HOLD|lane_exception'
  # Retain the exception separately; do not change the HOLD receipt contract.
  Write-Host ('LADDERDI|HeptaDi|DIAGNOSTIC|'+$_.Exception.GetType().FullName+'|'+($_.Exception.Message -replace '[\r\n]',' '))
  if($items.Count -eq $beforeCount){Record 'HeptaDi' 'HOLD' 'LANE_EXCEPTION' 'NONE' 'NONE' 'see_native_diagnostics'}else{throw}
 }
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
  # Retain the exception separately; do not change the HOLD receipt contract.
  Write-Host ('LADDERDI|NonaDi|DIAGNOSTIC|'+$_.Exception.GetType().FullName+'|'+($_.Exception.Message -replace '[\r\n]',' '))
  if($items.Count -eq $beforeCount){Record 'NonaDi' 'HOLD' 'LANE_EXCEPTION' 'NONE' 'NONE' 'see_native_diagnostics'}else{throw}
 }
}
if($Lane -ceq 'All' -or $Lane -ceq 'EnneaDi'){
 $beforeCount=$items.Count
 try {
# Execute the native qualification in fresh external custody. Never accept
# an existing receipt or promote a source-only migration.
$enneaOut=Join-Path $out 'ennea-native'
$enneaSource=Join-Path $root 'enneadi/ENNEADI_NATIVE.hpp'
$enneaBefore=Hash $enneaSource
& (Join-Path $root 'ci/Invoke-EnneaDiNativeQualification.ps1') -RepositoryRoot $root -EvidenceDirectory $enneaOut
$enneaReceipt=Join-Path $enneaOut 'enneadi-native.tsv'
$enneaBinary=Join-Path $enneaOut 'build/Release/enneadi_native_test.exe'
if(-not [IO.File]::Exists($enneaReceipt) -or -not [IO.File]::Exists($enneaBinary) -or (Hash $enneaSource) -cne $enneaBefore){
 throw 'ENNEADI|HOLD|fresh_receipt_or_source_custody_missing'
}
$enneaRows=@([IO.File]::ReadAllLines($enneaReceipt))
if($enneaRows.Count -ne 12 -or $enneaRows[0] -cne ('schema'+[char]9+'ENNEADI-NATIVE-001') -or
 $enneaRows[2] -cne ('binary_sha256'+[char]9+(Hash $enneaBinary)) -or
 $enneaRows[3] -cne ('ctest_sha256'+[char]9+(Hash (Join-Path $enneaOut 'ctest.log'))) -or
 $enneaRows[4] -cne ('result'+[char]9+'PASS') -or
 $enneaRows[5] -cne ('release'+[char]9+'HOLD')){
 throw 'ENNEADI|HOLD|receipt_mismatch'
}
$enneaFiles=@('enneadi/ENNEADI_NATIVE.hpp','enneadi/EnneaDi.rs','enneadi/CMakeLists.txt','tests/ENNEADI_NATIVE_test.cpp','ci/Invoke-EnneaDiNativeQualification.ps1','ci/Assert-ExternalEvidencePath.ps1')
for($i=0;$i -lt $enneaFiles.Count;$i++){
 if($enneaRows[6+$i] -cne ($enneaFiles[$i]+[char]9+(Hash (Join-Path $root $enneaFiles[$i])))){
  throw 'ENNEADI|HOLD|receipt_source_mismatch'
 }
}
Record 'EnneaDi' 'PASS' 'MSVC_CPP20_CMAKE_3.30.0' $enneaBefore (Hash $enneaBinary) ('native_CTest_receipt_sha256='+(Hash $enneaReceipt))
 }catch{
  Write-Host 'LADDERDI|EnneaDi|HOLD|lane_exception'
  # Retain the exception separately; do not change the HOLD receipt contract.
  Write-Host ('LADDERDI|EnneaDi|DIAGNOSTIC|'+$_.Exception.GetType().FullName+'|'+($_.Exception.Message -replace '[\r\n]',' '))
  if($items.Count -eq $beforeCount){Record 'EnneaDi' 'HOLD' 'LANE_EXCEPTION' 'NONE' 'NONE' 'see_native_diagnostics'}else{throw}
 }
}
if($Lane -ceq 'All' -or $Lane -ceq 'DecaDi'){
 $beforeCount=$items.Count
 try {
# Execute the native qualification in fresh external custody. Never accept
# an existing receipt or promote a source-only migration.
$decaOut=Join-Path $out 'deca-native'
$decaSource=Join-Path $root 'decadi/DECADI_NATIVE.hpp'
$decaBefore=Hash $decaSource
& (Join-Path $root 'ci/Invoke-DecaDiNativeQualification.ps1') -RepositoryRoot $root -EvidenceDirectory $decaOut
$decaReceipt=Join-Path $decaOut 'decadi-native.tsv'
$decaBinary=Join-Path $decaOut 'build/Release/decadi_native_test.exe'
if(-not [IO.File]::Exists($decaReceipt) -or -not [IO.File]::Exists($decaBinary) -or (Hash $decaSource) -cne $decaBefore){
 throw 'DECADI|HOLD|fresh_receipt_or_source_custody_missing'
}
$decaRows=@([IO.File]::ReadAllLines($decaReceipt))
if($decaRows.Count -ne 12 -or $decaRows[0] -cne ('schema'+[char]9+'DECADI-NATIVE-001') -or
 $decaRows[2] -cne ('binary_sha256'+[char]9+(Hash $decaBinary)) -or
 $decaRows[3] -cne ('ctest_sha256'+[char]9+(Hash (Join-Path $decaOut 'ctest.log'))) -or
 $decaRows[4] -cne ('result'+[char]9+'PASS') -or
 $decaRows[5] -cne ('release'+[char]9+'HOLD')){
 throw 'DECADI|HOLD|receipt_mismatch'
}
$decaFiles=@('decadi/DECADI_NATIVE.hpp','decadi/DecaDi.go','decadi/CMakeLists.txt','tests/DECADI_NATIVE_test.cpp','ci/Invoke-DecaDiNativeQualification.ps1','ci/Assert-ExternalEvidencePath.ps1')
for($i=0;$i -lt $decaFiles.Count;$i++){
 if($decaRows[6+$i] -cne ($decaFiles[$i]+[char]9+(Hash (Join-Path $root $decaFiles[$i])))){
  throw 'DECADI|HOLD|receipt_source_mismatch'
 }
}
Record 'DecaDi' 'PASS' 'MSVC_CPP20_CMAKE_3.30.0' $decaBefore (Hash $decaBinary) ('native_CTest_receipt_sha256='+(Hash $decaReceipt))
 }catch{
  Write-Host 'LADDERDI|DecaDi|HOLD|lane_exception'
  # Retain the exception separately; do not change the HOLD receipt contract.
  Write-Host ('LADDERDI|DecaDi|DIAGNOSTIC|'+$_.Exception.GetType().FullName+'|'+($_.Exception.Message -replace '[\r\n]',' '))
  if($items.Count -eq $beforeCount){Record 'DecaDi' 'HOLD' 'LANE_EXCEPTION' 'NONE' 'NONE' 'see_native_diagnostics'}else{throw}
 }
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
  # Retain the exception separately; do not change the HOLD receipt contract.
  Write-Host ('LADDERDI|UnDecaDi|DIAGNOSTIC|'+$_.Exception.GetType().FullName+'|'+($_.Exception.Message -replace '[\r\n]',' '))
  if($items.Count -eq $beforeCount){Record 'UnDecaDi' 'HOLD' 'LANE_EXCEPTION' 'NONE' 'NONE' 'see_native_diagnostics'}else{throw}
 }
}
if($Lane -ceq 'All' -or $Lane -ceq 'DoDecaDi'){
 $beforeCount=$items.Count
 try {
# Execute the native qualification in fresh external custody. Never accept
# an existing receipt or promote a source-only migration.
$dodecaOut=Join-Path $out 'dodeca-native'
$dodecaSource=Join-Path $root 'dodecadi/DODECADI_NATIVE.hpp'
$dodecaBefore=Hash $dodecaSource
& (Join-Path $root 'ci/Invoke-DoDecaDiNativeQualification.ps1') -RepositoryRoot $root -EvidenceDirectory $dodecaOut
$dodecaReceipt=Join-Path $dodecaOut 'dodecadi-native.tsv'
$dodecaBinary=Join-Path $dodecaOut 'build/Release/dodecadi_native_test.exe'
if(-not [IO.File]::Exists($dodecaReceipt) -or -not [IO.File]::Exists($dodecaBinary) -or (Hash $dodecaSource) -cne $dodecaBefore){
 throw 'DODECADI|HOLD|fresh_receipt_or_source_custody_missing'
}
$dodecaRows=@([IO.File]::ReadAllLines($dodecaReceipt))
if($dodecaRows.Count -ne 12 -or $dodecaRows[0] -cne ('schema'+[char]9+'DODECADI-NATIVE-001') -or
 $dodecaRows[2] -cne ('binary_sha256'+[char]9+(Hash $dodecaBinary)) -or
 $dodecaRows[3] -cne ('ctest_sha256'+[char]9+(Hash (Join-Path $dodecaOut 'ctest.log'))) -or
 $dodecaRows[4] -cne ('result'+[char]9+'PASS') -or
 $dodecaRows[5] -cne ('release'+[char]9+'HOLD')){
 throw 'DODECADI|HOLD|receipt_mismatch'
}
$dodecaFiles=@('dodecadi/DODECADI_NATIVE.hpp','dodecadi/DoDecaDi.pl','dodecadi/CMakeLists.txt','tests/DODECADI_NATIVE_test.cpp','ci/Invoke-DoDecaDiNativeQualification.ps1','ci/Assert-ExternalEvidencePath.ps1')
for($i=0;$i -lt $dodecaFiles.Count;$i++){
 if($dodecaRows[6+$i] -cne ($dodecaFiles[$i]+[char]9+(Hash (Join-Path $root $dodecaFiles[$i])))){
  throw 'DODECADI|HOLD|receipt_source_mismatch'
 }
}
Record 'DoDecaDi' 'PASS' 'MSVC_CPP20_CMAKE_3.30.0' $dodecaBefore (Hash $dodecaBinary) ('native_CTest_receipt_sha256='+(Hash $dodecaReceipt))
 }catch{
  Write-Host 'LADDERDI|DoDecaDi|HOLD|lane_exception'
  # Retain the exception separately; do not change the HOLD receipt contract.
  Write-Host ('LADDERDI|DoDecaDi|DIAGNOSTIC|'+$_.Exception.GetType().FullName+'|'+($_.Exception.Message -replace '[\r\n]',' '))
  if($items.Count -eq $beforeCount){Record 'DoDecaDi' 'HOLD' 'LANE_EXCEPTION' 'NONE' 'NONE' 'see_native_diagnostics'}else{throw}
 }
}
if($Lane -ceq 'All' -or $Lane -ceq 'TriDecaDi'){
 $beforeCount=$items.Count
 try {
# Execute the native qualification in fresh external custody. Never accept
# an existing receipt or promote a source-only migration.
$tridecaOut=Join-Path $out 'trideca-native'
$tridecaSource=Join-Path $root 'tridecadi/TRIDECADI_NATIVE.hpp'
$tridecaBefore=Hash $tridecaSource
& (Join-Path $root 'ci/Invoke-TriDecaDiNativeQualification.ps1') -RepositoryRoot $root -EvidenceDirectory $tridecaOut
$tridecaReceipt=Join-Path $tridecaOut 'tridecadi-native.tsv'
$tridecaBinary=Join-Path $tridecaOut 'build/Release/tridecadi_native_test.exe'
if(-not [IO.File]::Exists($tridecaReceipt) -or -not [IO.File]::Exists($tridecaBinary) -or (Hash $tridecaSource) -cne $tridecaBefore){
 throw 'TRIDECADI|HOLD|fresh_receipt_or_source_custody_missing'
}
$tridecaRows=@([IO.File]::ReadAllLines($tridecaReceipt))
if($tridecaRows.Count -ne 12 -or $tridecaRows[0] -cne ('schema'+[char]9+'TRIDECADI-NATIVE-001') -or
 $tridecaRows[2] -cne ('binary_sha256'+[char]9+(Hash $tridecaBinary)) -or
 $tridecaRows[3] -cne ('ctest_sha256'+[char]9+(Hash (Join-Path $tridecaOut 'ctest.log'))) -or
 $tridecaRows[4] -cne ('result'+[char]9+'PASS') -or
 $tridecaRows[5] -cne ('release'+[char]9+'HOLD')){
 throw 'TRIDECADI|HOLD|receipt_mismatch'
}
$tridecaFiles=@('tridecadi/TRIDECADI_NATIVE.hpp','tridecadi/TriDecaDi.ml','tridecadi/CMakeLists.txt','tests/TRIDECADI_NATIVE_test.cpp','ci/Invoke-TriDecaDiNativeQualification.ps1','ci/Assert-ExternalEvidencePath.ps1')
for($i=0;$i -lt $tridecaFiles.Count;$i++){
 if($tridecaRows[6+$i] -cne ($tridecaFiles[$i]+[char]9+(Hash (Join-Path $root $tridecaFiles[$i])))){
  throw 'TRIDECADI|HOLD|receipt_source_mismatch'
 }
}
Record 'TriDecaDi' 'PASS' 'MSVC_CPP20_CMAKE_3.30.0' $tridecaBefore (Hash $tridecaBinary) ('native_CTest_receipt_sha256='+(Hash $tridecaReceipt))
 }catch{
  Write-Host 'LADDERDI|TriDecaDi|HOLD|lane_exception'
  # Retain the exception separately; do not change the HOLD receipt contract.
  Write-Host ('LADDERDI|TriDecaDi|DIAGNOSTIC|'+$_.Exception.GetType().FullName+'|'+($_.Exception.Message -replace '[\r\n]',' '))
  if($items.Count -eq $beforeCount){Record 'TriDecaDi' 'HOLD' 'LANE_EXCEPTION' 'NONE' 'NONE' 'see_native_diagnostics'}else{throw}
 }
}
if($Lane -ceq 'All' -or $Lane -ceq 'OctaDi'){
 $beforeCount=$items.Count
 try {
# Execute the native qualification in fresh external custody. Never accept
# an existing receipt or promote a source-only migration.
$octaOut=Join-Path $out 'octa-native'
$octaSource=Join-Path $root 'octadi/G_SHARP.hpp'
$octaBefore=Hash $octaSource
& (Join-Path $root 'ci/Invoke-OctaDiNativeQualification.ps1') -RepositoryRoot $root -EvidenceDirectory $octaOut
$octaReceipt=Join-Path $octaOut 'octadi-native.tsv'
$octaBinary=Join-Path $octaOut 'build/Release/octadi_native_test.exe'
if(-not [IO.File]::Exists($octaReceipt) -or -not [IO.File]::Exists($octaBinary) -or (Hash $octaSource) -cne $octaBefore){
 throw 'OCTADI|HOLD|fresh_receipt_or_source_custody_missing'
}
$octaRows=@([IO.File]::ReadAllLines($octaReceipt))
if($octaRows.Count -ne 11 -or $octaRows[0] -cne ('schema'+[char]9+'OCTADI-NATIVE-001') -or
 $octaRows[2] -cne ('binary_sha256'+[char]9+(Hash $octaBinary)) -or
 $octaRows[3] -cne ('ctest_sha256'+[char]9+(Hash (Join-Path $octaOut 'ctest.log'))) -or
 $octaRows[4] -cne ('result'+[char]9+'PASS') -or
 $octaRows[5] -cne ('release'+[char]9+'HOLD')){
 throw 'OCTADI|HOLD|receipt_mismatch'
}
$octaFiles=@('octadi/G_SHARP.hpp','octadi/CMakeLists.txt','tests/OCTADI_NATIVE_test.cpp','ci/Invoke-OctaDiNativeQualification.ps1','ci/Assert-ExternalEvidencePath.ps1')
for($i=0;$i -lt $octaFiles.Count;$i++){
 if($octaRows[6+$i] -cne ($octaFiles[$i]+[char]9+(Hash (Join-Path $root $octaFiles[$i])))){
  throw 'OCTADI|HOLD|receipt_source_mismatch'
 }
}
Record 'OctaDi' 'PASS' 'MSVC_CPP20_CMAKE_3.30.0' $octaBefore (Hash $octaBinary) ('native_CTest_receipt_sha256='+(Hash $octaReceipt))
 }catch{
  Write-Host 'LADDERDI|OctaDi|HOLD|lane_exception'
  # Retain the exception separately; do not change the HOLD receipt contract.
  Write-Host ('LADDERDI|OctaDi|DIAGNOSTIC|'+$_.Exception.GetType().FullName+'|'+($_.Exception.Message -replace '[\r\n]',' '))
  if($items.Count -eq $beforeCount){Record 'OctaDi' 'HOLD' 'LANE_EXCEPTION' 'NONE' 'NONE' 'see_native_diagnostics'}else{throw}
 }
}
if($Lane -ceq 'All' -or $Lane -ceq 'HenDecaDi'){
 $beforeCount=$items.Count
 try {
  $henOut=Join-Path $out 'hen-native'
  $henSource=Join-Path $root 'hendecadi/HENDECADI_NATIVE.hpp'
  $henBefore=Hash $henSource
  & (Join-Path $root 'ci/Invoke-HenDecaDiNativeQualification.ps1') -RepositoryRoot $root -EvidenceDirectory $henOut
  $henReceipt=Join-Path $henOut 'hendecadi-native.tsv'
  $henRows=@([IO.File]::ReadAllLines($henReceipt))
  if($henRows.Count -ne 23 -or $henRows[0] -cne ('schema'+[char]9+'HENDECADI-NATIVE-001') -or
    $henRows[2] -cne ('result'+[char]9+'PASS') -or $henRows[3] -cne ('release'+[char]9+'HOLD')){
   throw 'HENDECADI|HOLD|receipt_shape_mismatch'
  }
  $henTests=[ordered]@{
   HENDECADI_NATIVE='hendecadi_native_test'
   DEKATONGUE_TSV='dekatongue_tsv_test'
   DEKATONGUE_CUSTODY='dekatongue_custody_test'
   DEKATONGUE_WINDOWS='dekatongue_windows_test'
  }
  $pos=4
  foreach($name in $henTests.Keys){
   $binary=Join-Path $henOut ('build/Release/'+$henTests[$name]+'.exe')
   $log=Join-Path $henOut ($name+'.log')
   if($henRows[$pos] -cne ($name+[char]9+(Hash $binary)+[char]9+(Hash $log))){
    throw 'HENDECADI|HOLD|test_receipt_mismatch'
   }
   $pos++
  }
  foreach($rel in @('filesystem/complete/dekatongue.tsv','filesystem/interrupted/dekatongue.pending')){
   if($henRows[$pos] -cne ($rel+[char]9+(Hash (Join-Path $henOut $rel)))){throw 'HENDECADI|HOLD|filesystem_receipt_mismatch'}
   $pos++
  }
  $henFiles=@('hendecadi/HENDECADI_NATIVE.hpp','hendecadi/HenDecaDi.R','hendecadi/DEKATONGUE_TSV.hpp','hendecadi/DEKATONGUE_CUSTODY.hpp','hendecadi/DEKATONGUE_WINDOWS.hpp','include/JSTAR_Independent_SHA256.hpp','hendecadi/CMakeLists.txt','tests/HENDECADI_NATIVE_test.cpp','tests/DEKATONGUE_TSV_test.cpp','tests/DEKATONGUE_CUSTODY_test.cpp','tests/DEKATONGUE_WINDOWS_test.cpp','ci/Invoke-HenDecaDiNativeQualification.ps1','ci/Assert-ExternalEvidencePath.ps1')
  foreach($rel in $henFiles){
   if($henRows[$pos] -cne ($rel+[char]9+(Hash (Join-Path $root $rel)))){throw 'HENDECADI|HOLD|source_receipt_mismatch'}
   $pos++
  }
  if($pos -ne $henRows.Count -or (Hash $henSource) -cne $henBefore){throw 'HENDECADI|HOLD|source_changed'}
  Record 'HenDecaDi' 'PASS' 'MSVC_CPP20_CMAKE_3.30.0' $henBefore (Hash (Join-Path $henOut 'build/Release/hendecadi_native_test.exe')) ('four_native_CTest_receipt_sha256='+(Hash $henReceipt))
 }catch{
  Write-Host 'LADDERDI|HenDecaDi|HOLD|lane_exception'
  # Retain the exception separately; do not change the HOLD receipt contract.
  Write-Host ('LADDERDI|HenDecaDi|DIAGNOSTIC|'+$_.Exception.GetType().FullName+'|'+($_.Exception.Message -replace '[\r\n]',' '))
  if($items.Count -eq $beforeCount){Record 'HenDecaDi' 'HOLD' 'LANE_EXCEPTION' 'NONE' 'NONE' 'see_native_diagnostics'}else{throw}
 }
}
$expectedCount=if($Lane -ceq 'All'){9}else{1}
if($items.Count -ne ($expectedCount+1)){throw 'LADDERDI|HOLD|lane_count_mismatch'}
$receipt=Join-Path $out 'ladderdi-qualification.tsv'
[IO.File]::WriteAllLines($receipt,$items,$utf8)
Write-Host ('LADDERDI|SUMMARY|PASS='+($items.Count-1-$failure)+'|HOLD='+$failure+
 '|RECEIPT_SHA256='+(Hash $receipt)+'|NO_AUTO_MERGE|RELEASE=HOLD')
if($failure -gt 0){throw 'LADDERDI|HOLD|not_all_lanes_qualified'}
