# Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824
# 
# Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.
# 
# THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
# SPDX-License-Identifier: 0BSD
# R40 additive successor to frozen R39. User authorizes ALONZ validations only.
# Authoring candidate only. Does not establish host isolation, authority or 4 GiB admission.
# Run on a separately approved offline native Windows host only.
[CmdletBinding()]
param(
 [Parameter(Mandatory)][string]$SnapshotRoot,
 [Parameter(Mandatory)][string]$EvidenceDirectory,
 [Parameter(Mandatory)][string]$AdmissionEvidence,
 [Parameter(Mandatory)][string]$ApprovedManifest,
 [Parameter(Mandatory)][string]$CMakeExe,
 [Parameter(Mandatory)][string]$CTestExe,
 [Parameter(Mandatory)][string]$ClExe,
 [Parameter(Mandatory)][string]$NMakeExe
)
Set-StrictMode -Version 2.0
$ErrorActionPreference='Stop'
$PSNativeCommandUseErrorActionPreference=$false
if(-not $IsWindows -or $PSVersionTable.PSVersion.ToString() -cne '7.7.0'){
 throw 'HOLD: approved native Windows and PowerShell 7.7.0 required'
}
$root=[IO.Path]::GetFullPath($SnapshotRoot).TrimEnd([char]92,[char]47)
$out=[IO.Path]::GetFullPath($EvidenceDirectory).TrimEnd([char]92,[char]47)
if(-not [IO.Directory]::Exists($root) -or (Test-Path -LiteralPath $out) -or
 $out.Equals($root,[StringComparison]::OrdinalIgnoreCase) -or
 $out.StartsWith($root+[IO.Path]::DirectorySeparatorChar,[StringComparison]::OrdinalIgnoreCase) -or
 $root.StartsWith($out+[IO.Path]::DirectorySeparatorChar,[StringComparison]::OrdinalIgnoreCase)){
 throw 'HOLD: require fresh external evidence directory'
}
# Reviewer must independently inspect reparse/alias paths, local tools and complete
# source/transitive dependency manifest, enforce the aggregate memory ceiling,
# disable network access, and authorize the run. Input files do not prove this.
$admission=[IO.Path]::GetFullPath($AdmissionEvidence)
$manifest=[IO.Path]::GetFullPath($ApprovedManifest)
foreach($f in @($admission,$manifest)){
 if(-not [IO.File]::Exists($f) -or (Get-Item -LiteralPath $f).Length -eq 0){throw 'HOLD: external preflight evidence missing'}
 if($f.StartsWith($root+[IO.Path]::DirectorySeparatorChar,[StringComparison]::OrdinalIgnoreCase)){throw 'HOLD: preflight evidence must be external'}
}
$tools=[ordered]@{cmake=[IO.Path]::GetFullPath($CMakeExe);ctest=[IO.Path]::GetFullPath($CTestExe);cl=[IO.Path]::GetFullPath($ClExe);nmake=[IO.Path]::GetFullPath($NMakeExe)}
foreach($name in $tools.Keys){
 if(-not [IO.File]::Exists($tools[$name]) -or [IO.Path]::GetFileName($tools[$name]) -ine ($name+'.exe')){
  throw "HOLD: invalid approved tool path $name"
 }
}
$expected=[ordered]@{
 'labs/MILLETSTONED/CRADLE_CHECKPOINT_R38.md'='05fd3f8a0dfd5e4194e5b56f360299b2fa4a8044'
 'labs/MILLETSTONED/CRADLE_CHECKPOINT_R31.md'='d7dba7edba80342825f2354e7cf80e20a394111d'
 'labs/MILLETSTONED/CRADLE_RESILIENCY_TERNARY_R31.cpp'='6516cddfd10612af180ebf9747ebef2c0e022bfc'
 'shared/DONBASS_MAXIMUM_RESILIENCY_R30.hpp'='a2c5a23f8f97944fa8777c7d8ff2de405637e69d'
 'shared/DONBASS_COREAO_R25.hpp'='7725d5d6901e639335d6fa02f338bce7a3551436'
 'labs/MILLETSTONED/CRADLE_CHARTER_V01.md'='c2c451997ff2cdd97dea9fb9ec7e226c1b715b7b'
 'labs/MILLETSTONED/CRADLE_RESEARCH_INDEX_R09.md'='0c35cf24c6bbd5740ba5103fcbfa7b24138d3b6f'
 'labs/MILLETSTONED/CRADLE_IMPLEMENTATION_INDEX_R09.md'='f885da22fedf5706c90556754ec2fcced32ff019'
 'labs/MILLETSTONED/CRADLE_SOURCE_AUDIT_R02.md'='e3ce704270fe6372d91bdc90e725e7f5ce3f55b6'
 'shared/sociology/CRADLE_PUBLIC_RESEARCH_R10.hpp'='57a9132f18846e2db4b3d20585f91bab6abfc0cf'
 'shared/sociology/CRADLE_DATUM_HAZARD_R11.hpp'='7e18e9eaff4b478de27751811ca0179d3d319db5'
 'shared/sociology/CRADLE_DATUM_CUSTODY_R12.hpp'='ad587285f9d6c8803f04bb392f6dc038b7547960'
 'labs/MILLETSTONED/CRADLE_GARDEN_R12.xhtml'='1737765a052134201e6fcac2785904da65bea6eb'
 'labs/MILLETSTONED/CRADLE_PUBLIC_RESEARCH_R10.cpp'='81d1967213060a08331ac5a9fa76cf9d42f30932'
 'labs/MILLETSTONED/CRADLE_DATUM_HAZARD_R11.cpp'='5d3c5928d0a957854bd9376d98559c6ff44dd932'
 'labs/MILLETSTONED/CRADLE_DATUM_CUSTODY_R12.cpp'='c9ca5a99230456bfe649dd74d7273b5040f04cfc'
 'labs/MILLETSTONED/CRADLE_COREAO_R25.cpp'='ea240ab00288c7e4f2edc9a9195df4bf720aed23'
 'labs/MILLETSTONED/CRADLE_MAXIMUM_RESILIENCY_R30.cpp'='462c140c5898218ede355b9553233a0242ca9ab7'
 'labs/MILLETSTONED/CMakeLists.txt'='2c803ae4758767f25a0d2575852ee52a2893e695'
 'shared/DONBASS_CROWN_FOLD_R24.hpp'='a7e784c53008a8c359947c55b4509c558539f735'
 'shared/DONBASS_JUNGIAN_CROWN_R23.hpp'='d9913b08c06394e0aa3386db1c0d146c0e14f62d'
 'shared/INFINITI_RATIONAL.hpp'='ead50a84c9a5d5fdd7b264cbca36709cc20d0d10'
 'shared/JUNGIAN_ROOF.hpp'='98127835c50415dde23419c100b8437dae5c117d'
 'shared/DONBASS_REASONABLE_VISTA_R22.hpp'='851e04b2c5c4590bb8c1c672154673d28468c093'
 'shared/DONBASS_ZCLINE_REASONABLE_R20.hpp'='fc3ff7aa18b2240e4d39eb102798b91e54e37c45'
 'shared/DONBASS_ZCLINE_BRIDGE_R19.hpp'='ef9c6c6d2d116fbc979b2c3741b972b58a6a146d'
 'shared/DONBASS_SLIPSLIDINGLONGA_SPHERE_R18.hpp'='91e994b6ddcd44cb9a35f0c304f29ce3b4b68ae3'
 'shared/DONBASS_SLIPLIDINGLONGA_R15.hpp'='b4aa2e944db653cc6b17d0b25c8e38ab0b4bf939'
 'shared/DONBASS_SLIPSLIDINGFLAWLESSLONGA_R14.hpp'='2b1f0a498ed11c56bd4e569341f626b816f3bce7'
 'shared/DONBASS_BUF33.hpp'='13d8968da713687c3515a999f8bc90ccc725b3bf'
 'shared/FLAWLESS.hpp'='8cf7f25275d28dd52372a9b608c5251898ad4417'
 'shared/slipslidingtoolong.hpp'='3efe878c0a76823290a8852e27f34241f54700bf'
}
$targets=@(
 'milletstoned_cradle_public_research_r10',
 'milletstoned_cradle_datum_hazard_r11',
 'milletstoned_cradle_datum_custody_r12',
 'milletstoned_cradle_coreao_r25',
 'milletstoned_cradle_maximum_resiliency_r30',
 'milletstoned_cradle_resiliency_ternary_r31'
)
function Get-BlobIdentity([string]$File){
 $info=Get-Item -LiteralPath $File
 if($info.PSIsContainer -or $info.Length -gt 1048576){throw 'HOLD: frozen file size/type'}
 $bytes=[IO.File]::ReadAllBytes($File)
 $prefix=[Text.Encoding]::ASCII.GetBytes(('blob '+$bytes.Length)+[char]0)
 $digest=[Security.Cryptography.IncrementalHash]::CreateHash([Security.Cryptography.HashAlgorithmName]::SHA1)
 try{$digest.AppendData($prefix);$digest.AppendData($bytes);return [Convert]::ToHexString($digest.GetHashAndReset()).ToLowerInvariant()}
 finally{$digest.Dispose()}
}
function Assert-Frozen {
 foreach($rel in $expected.Keys){
  if((Get-BlobIdentity (Join-Path $root $rel)) -cne $expected[$rel]){throw "HOLD: frozen blob mismatch $rel"}
 }
}
[void][IO.Directory]::CreateDirectory($out)
$rows=[Collections.Generic.List[string]]::new()
function Record([string]$Line){
 $rows.Add([DateTimeOffset]::UtcNow.ToString('yyyy-MM-ddTHH:mm:ss.fffzzz')+' '+$Line)
 [IO.File]::AppendAllText((Join-Path $out 'events.log'),$rows[$rows.Count-1]+[Environment]::NewLine)
}
function Run-Step([string]$Label,[string]$Exe,[string[]]$Arguments){
 $log=Join-Path $out ($Label+'.log')
 Record ("begin "+$Label+" executable="+$Exe+" arguments="+($Arguments -join ' | '))
 & $Exe @Arguments *> $log
 $code=$LASTEXITCODE
 Record ("end "+$Label+" exit="+$code)
 if($code -ne 0){throw "HOLD: $Label failed ($code)"}
}
$build=Join-Path $out 'build'
$preflightHashes=@{}
$toolHashes=@{}
try{
 Record 'release=HOLD; scope=6_frozen_native_fixtures; source_anchor=5c62b89d0d917e0058ebdb9ff6212a3b9937a130'
 Record 'authorization_scope=ALONZ_VALIDATIONS_ONLY; production_release=HOLD'
 Record ('runner_sha256='+(Get-FileHash -LiteralPath $PSCommandPath -Algorithm SHA256).Hash)
 Record 'external authorization/isolation/admission evidence supplied; independent validation not performed by this script'
 foreach($f in @($admission,$manifest)){$preflightHashes[$f]=(Get-FileHash -LiteralPath $f -Algorithm SHA256).Hash;Record ("external "+$f+" SHA256="+$preflightHashes[$f])}
 Copy-Item -LiteralPath $admission -Destination (Join-Path $out 'admission-input.txt')
 Copy-Item -LiteralPath $manifest -Destination (Join-Path $out 'approved-source-manifest.txt')
 foreach($name in $tools.Keys){$toolHashes[$name]=(Get-FileHash -LiteralPath $tools[$name] -Algorithm SHA256).Hash;Record ("tool "+$name+" "+$tools[$name]+" SHA256="+$toolHashes[$name])}
 Assert-Frozen
 foreach($rel in $expected.Keys){Record ("frozen "+$rel+" blob="+$expected[$rel])}
 Run-Step 'cmake-version' $tools.cmake @('--version')
 Run-Step 'ctest-version' $tools.ctest @('--version')
 if((Get-Content -LiteralPath (Join-Path $out 'cmake-version.log') -TotalCount 1) -cne 'cmake version 3.30.0' -or
    (Get-Content -LiteralPath (Join-Path $out 'ctest-version.log') -TotalCount 1) -cne 'ctest version 3.30.0'){throw 'HOLD: exact CMake and CTest 3.30.0 required'}
 # Compiler vendor/version is additionally recorded by configure and must be independently reviewed.
 Run-Step 'configure' $tools.cmake @('-S',(Join-Path $root 'labs/MILLETSTONED'),'-B',$build,'-G','NMake Makefiles',('-DCMAKE_CXX_COMPILER:FILEPATH='+$tools.cl),('-DCMAKE_MAKE_PROGRAM:FILEPATH='+$tools.nmake),'-DCMAKE_BUILD_TYPE:STRING=Release')
 $cache=Get-Content -LiteralPath (Join-Path $build 'CMakeCache.txt')
 foreach($item in @(@{key='CMAKE_CXX_COMPILER';path=$tools.cl},@{key='CMAKE_MAKE_PROGRAM';path=$tools.nmake})){
  $match=@($cache | Where-Object {$_ -match ('^'+$item.key+':[^=]+=(.+)$')})
  if($match.Count -ne 1){throw 'HOLD: missing configured tool identity'}
  $configured=($match[0] -split '=',2)[1]
  if(-not [IO.Path]::GetFullPath($configured).Equals($item.path,[StringComparison]::OrdinalIgnoreCase)){throw 'HOLD: configured tool mismatch'}
 }
 Run-Step 'build' $tools.cmake (@('--build',$build,'--parallel','1','--target')+$targets)
 $pattern='^('+($targets -join '|')+')$'
 Run-Step 'enumerate' $tools.ctest @('--test-dir',$build,'-N','-R',$pattern)
 $found=@(Get-Content -LiteralPath (Join-Path $out 'enumerate.log') | ForEach-Object {if($_ -match '^\s*Test\s*#\d+:\s*(\S+)\s*$'){$Matches[1]}})
 if($found.Count -ne $targets.Count -or (($found|Sort-Object) -join '|') -cne (($targets|Sort-Object) -join '|')){throw 'HOLD: exactly six expected tests required'}
 foreach($t in $targets){
  $exe=Join-Path $build ($t+'.exe')
  if(-not [IO.File]::Exists($exe)){throw "HOLD: binary missing $t"}
  $before=(Get-FileHash -LiteralPath $exe -Algorithm SHA256).Hash
  Record ("binary "+$t+" SHA256="+$before)
  $junit=Join-Path $out ($t+'.junit.xml')
  Run-Step $t $tools.ctest @('--test-dir',$build,'-j','1','--output-on-failure','--no-tests=error','--output-junit',$junit,'-R',('^'+$t+'$'))
  if((Get-FileHash -LiteralPath $exe -Algorithm SHA256).Hash -cne $before){throw 'HOLD: binary changed during fixture'}
  $settings=[Xml.XmlReaderSettings]::new()
  $settings.DtdProcessing=[Xml.DtdProcessing]::Prohibit
  $settings.XmlResolver=$null
  $reader=[Xml.XmlReader]::Create($junit,$settings)
  try{$report=[Xml.XmlDocument]::new();$report.XmlResolver=$null;$report.Load($reader)}finally{$reader.Dispose()}
  $cases=$report.SelectNodes('//testcase')
  if($cases.Count -ne 1 -or $cases[0].GetAttribute('name') -cne $t -or
     $cases[0].GetAttribute('status') -cne 'run' -or
     $cases[0].SelectNodes('failure|error|skipped').Count -ne 0){throw 'HOLD: CTest XML case mismatch'}
  Record ("junit "+$t+" SHA256="+(Get-FileHash -LiteralPath $junit -Algorithm SHA256).Hash)
  Record ("scoped_fixture_exit_zero="+$t)
 }
 Assert-Frozen
 foreach($f in @($admission,$manifest)){if((Get-FileHash -LiteralPath $f -Algorithm SHA256).Hash -cne $preflightHashes[$f]){throw 'HOLD: preflight input changed'}}
 foreach($name in $tools.Keys){if((Get-FileHash -LiteralPath $tools[$name] -Algorithm SHA256).Hash -cne $toolHashes[$name]){throw 'HOLD: tool changed'}}
 Record 'result=SIX_SCOPED_EXIT_ZERO; independent verification, full snapshot manifest, memory, isolation and acceptance remain HOLD'
}catch{Record ('result=HOLD; '+$_.Exception.Message);throw}
finally{
 Record 'end_of_attempt; no release promotion; absent execution records are NOT_TESTED'
}
