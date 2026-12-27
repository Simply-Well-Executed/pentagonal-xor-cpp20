<#
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
#>
# SPDX-License-Identifier: 0BSD
[CmdletBinding()]
param(
 [Parameter(Mandatory)][switch]$AuthorizeNative64,
 [Parameter(Mandatory)][string]$SnapshotRoot,
 [Parameter(Mandatory)][string]$EvidenceDirectory,
 [Parameter(Mandatory)][string]$ApprovedToolLedger,
 [Parameter(Mandatory)][string]$ApprovedToolLedgerSHA256,
 [Parameter(Mandatory)][string]$SdkManifest,
 [Parameter(Mandatory)][string]$SdkManifestSHA256,
 [Parameter(Mandatory)][string]$AdmissionEvidence,
 [Parameter(Mandatory)][string]$AdmissionEvidenceSHA256
)
Set-StrictMode -Version 2.0
$ErrorActionPreference='Stop'
$PSNativeCommandUseErrorActionPreference=$false
if(!$AuthorizeNative64 -or !$IsWindows -or $PSVersionTable.PSVersion.ToString() -cne '7.7.0' -or
 [Runtime.InteropServices.RuntimeInformation]::ProcessArchitecture.ToString() -cne 'X64' -or
 ![BitConverter]::IsLittleEndian -or $env:VSCMD_ARG_TGT_ARCH -notin @('x64','amd64') -or
 $env:VSCMD_ARG_HOST_ARCH -notin @('x64','amd64')){throw 'HOLD: native AMD64 developer shell only'}
foreach($n in @('CL','_CL_','LINK','_LINK_','CXX','CXXFLAGS','CMAKE_TOOLCHAIN_FILE','CMAKE_GENERATOR','CMAKE_GENERATOR_PLATFORM','CMAKE_GENERATOR_TOOLSET','CMAKE_PREFIX_PATH','CMAKE_BUILD_PARALLEL_LEVEL','CTEST_PARALLEL_LEVEL','CMAKE_PROJECT_INCLUDE','CMAKE_PROJECT_INCLUDE_BEFORE')){
 if([Environment]::GetEnvironmentVariable($n)){throw "HOLD: environment override $n"}
}
function Full([string]$p){return [IO.Path]::GetFullPath($p).TrimEnd([char]92,[char]47)}
function Within([string]$p,[string]$r){return $p.Equals($r,[StringComparison]::OrdinalIgnoreCase) -or $p.StartsWith($r+[IO.Path]::DirectorySeparatorChar,[StringComparison]::OrdinalIgnoreCase)}
function Plain([string]$p){
 $i=Get-Item -LiteralPath $p -Force
 if($i.PSIsContainer -or ($i.Attributes -band [IO.FileAttributes]::ReparsePoint)){throw "HOLD: nonplain file $p"}
 return $i
}
function Check-Ancestry([string]$p){
 $d=$p
 while($d){
  if(Test-Path -LiteralPath $d){
   if((Get-Item -LiteralPath $d -Force).Attributes -band [IO.FileAttributes]::ReparsePoint){throw "HOLD: reparse $d"}
  }
  $next=[IO.Path]::GetDirectoryName($d)
  if(!$next -or $next -eq $d){break};$d=$next
 }
}
function Hash([string]$p){$null=Plain $p;return (Get-FileHash -LiteralPath $p -Algorithm SHA256).Hash}
function Blob([string]$p,[long]$bytes){
 $i=Plain $p
 if($i.Length -ne $bytes -or $bytes -gt 1MB){throw "HOLD: source size $p"}
 $data=[IO.File]::ReadAllBytes($p)
 if($data.Length -ne $bytes){throw 'HOLD: source read size'}
 $prefix=[Text.Encoding]::ASCII.GetBytes(('blob '+$bytes.ToString([Globalization.CultureInfo]::InvariantCulture))+[char]0)
 return [Convert]::ToHexString([Security.Cryptography.SHA1]::HashData([byte[]]($prefix+$data))).ToLowerInvariant()
}
$sourceCommit='6385bef90bf8e6a3fc45e0c22412ee24de4d6c51'
$sourceTree='775b9fdb3f99eb8a601a35cfe64d741b1e34f41a'
$root=Full $SnapshotRoot;$out=Full $EvidenceDirectory
if($root.Length -lt 4 -or $out.Length -lt 4 -or !(Test-Path -LiteralPath $root -PathType Container) -or (Test-Path -LiteralPath $out) -or (Within $out $root) -or (Within $root $out)){throw 'HOLD: fresh disjoint evidence path'}
Check-Ancestry $root;Check-Ancestry $out
$lock=Full (Join-Path $PSScriptRoot '../docs/BIOFIZZ/TRENDING_TR02_SOURCE_LOCK_V01.tsv')
if((Blob $lock (Plain $lock).Length) -cne '614664067825b7d9a4774d23e9c448fe2930982f'){throw 'HOLD: lock identity'}
$rows=@(Import-Csv -LiteralPath $lock -Delimiter ([char]9))
if($rows.Count -ne 18){throw 'HOLD: lock count'}
$seen=[Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase)
[long]$sum=0
foreach($e in $rows){
 if($e.Path -notmatch '^(ci|shared|tests)/[A-Za-z0-9_./]+$' -or $e.Path -match '(^|/)\.\.?(/|$)' -or
 $e.GitBlob -cnotmatch '^[0-9a-f]{40}$' -or $e.Bytes -notmatch '^[1-9][0-9]*$' -or !$seen.Add($e.Path)){throw 'HOLD: lock schema'}
 $p=Join-Path $root $e.Path;Check-Ancestry $p
 if((Blob $p ([long]$e.Bytes)) -cne $e.GitBlob){throw "HOLD: source pin $($e.Path)"}
 $sum+=[long]$e.Bytes
}
if($sum -ne 46972){throw 'HOLD: source byte sum'}
$inputs=@(
 @{Path=(Full $ApprovedToolLedger);Digest=$ApprovedToolLedgerSHA256;Leaf='approved-tools.csv'},
 @{Path=(Full $SdkManifest);Digest=$SdkManifestSHA256;Leaf='sdk-manifest.raw'},
 @{Path=(Full $AdmissionEvidence);Digest=$AdmissionEvidenceSHA256;Leaf='admission.raw'}
)
foreach($i in $inputs){
 Check-Ancestry $i.Path
 if((Within $i.Path $root) -or (Within $i.Path $out) -or $i.Digest -notmatch '^[0-9a-fA-F]{64}$' -or
 (Plain $i.Path).Length -le 0 -or (Hash $i.Path) -ine $i.Digest){throw "HOLD: approval input $($i.Leaf)"}
}
$roles=@('pwsh','cmake','ctest','cl','nmake','link','rc','mt','dumpbin')
$tools=@{}
foreach($e in (Import-Csv -LiteralPath $inputs[0].Path)){
 if($e.Role -cnotin $roles -or $tools.ContainsKey($e.Role) -or ![IO.Path]::IsPathFullyQualified($e.Path) -or $e.SHA256 -notmatch '^[0-9a-fA-F]{64}$'){throw 'HOLD: tool ledger'}
 $path=Full $e.Path;Check-Ancestry $path
 if((Within $path $root) -or (Within $path $out) -or [IO.Path]::GetFileName($path) -ine ($e.Role+'.exe') -or (Hash $path) -ine $e.SHA256){throw "HOLD: tool $($e.Role)"}
 $tools[$e.Role]=[pscustomobject]@{Path=$path;SHA256=$e.SHA256.ToUpperInvariant()}
}
if($tools.Count -ne $roles.Count -or !$tools['pwsh'].Path.Equals((Get-Process -Id $PID).Path,[StringComparison]::OrdinalIgnoreCase)){throw 'HOLD: tool closure'}
# External review must verify offline isolation, actual aggregate 4 GiB admission,
# 4096-byte page policy, tool/SDK closure and path custody. Hashes are not approval.
[void][IO.Directory]::CreateDirectory($out)
$stage=Join-Path $out 'source';[void][IO.Directory]::CreateDirectory($stage)
$events=Join-Path $out 'events.log'
function Record([string]$line){Add-Content -LiteralPath $events -Value ([DateTimeOffset]::UtcNow.ToString('o')+' '+$line) -Encoding utf8}
function Assert-Inputs{
 foreach($i in $inputs){if((Hash $i.Path) -ine $i.Digest){throw 'HOLD: changed external evidence'}}
 foreach($r in $roles){if((Hash $tools[$r].Path) -cne $tools[$r].SHA256){throw "HOLD: changed tool $r"}}
 if((Blob $lock (Plain $lock).Length) -cne '614664067825b7d9a4774d23e9c448fe2930982f'){throw 'HOLD: changed lock'}
}
function Assert-Stage{
 $actual=@(Get-ChildItem -LiteralPath $stage -File -Force -Recurse)
 if($actual.Count -ne 18){throw 'HOLD: staged source count'}
 foreach($e in $rows){
  $src=Join-Path $root $e.Path;$dst=Join-Path $stage $e.Path
  Check-Ancestry $src;Check-Ancestry $dst
  if((Blob $src ([long]$e.Bytes)) -cne $e.GitBlob -or (Blob $dst ([long]$e.Bytes)) -cne $e.GitBlob){throw 'HOLD: source drift'}
 }
}
function Run-Step([string]$label,[string]$role,[string[]]$argv){
 $log=Join-Path $out ($label+'.log')
 if(Test-Path -LiteralPath $log){throw 'HOLD: duplicate log'}
 Record ($label+' BEGIN '+(ConvertTo-Json -InputObject (@($tools[$role].Path)+$argv) -Depth 9 -WarningAction Stop -Compress))
 & $tools[$role].Path @argv *> $log
 $code=$LASTEXITCODE
 Record ($label+' EXIT='+$code)
 if($code -ne 0){throw "HOLD: $label exit $code"}
 return $log
}
function Check-Cache([string]$b,[string]$key,[string]$want){
 $hits=@(Get-Content -LiteralPath (Join-Path $b 'CMakeCache.txt') | Where-Object {$_ -match ('^'+$key+':[^=]+=')})
 if($hits.Count -ne 1){throw "HOLD: cache $key"}
 $actual=Full (($hits[0] -split '=',2)[1])
 if(!$actual.Equals($want,[StringComparison]::OrdinalIgnoreCase)){throw "HOLD: cache tool $key"}
}
function Assert-PE([string]$p){
 $f=[IO.File]::OpenRead($p);$b=[IO.BinaryReader]::new($f)
 try{
  if($f.Length -lt 64 -or $b.ReadUInt16() -ne 0x5a4d){throw 'HOLD: missing PE'}
  $f.Position=60;$off=$b.ReadInt32()
  if($off -lt 64 -or $off -gt $f.Length-6){throw 'HOLD: PE bounds'}
  $f.Position=$off
  if($b.ReadUInt32() -ne 0x4550 -or $b.ReadUInt16() -ne 0x8664){throw 'HOLD: not AMD64 PE'}
 }finally{$b.Dispose();$f.Dispose()}
}
$suites=@(
 @{Dir='biofizz_soldat_xxfold_r05';Exe='soldat_xxfold_r05';Test='SOLDAT_xxfold_r05'},
 @{Dir='biofizz_soldat_egyptian_haircut_r06';Exe='soldat_egyptian_haircut_r06';Test='SOLDAT_egyptian_haircut_r06'},
 @{Dir='biofizz_soldat_crown_usafacts_r07';Exe='soldat_crown_usafacts_r07';Test='SOLDAT_crown_usafacts_r07'},
 @{Dir='biofizz_soldat_trending_r08';Exe='soldat_trending_r08';Test='SOLDAT_trending_r08'},
 @{Dir='biofizz_soldat_xxx_r09';Exe='soldat_xxx_r09';Test='SOLDAT_xxx_r09'},
 @{Dir='biofizz_trending_xx_r10';Exe='biofizz_trending_xx_r10';Test='BIOFIZZ_trending_xx_r10'}
)
$results=[Collections.Generic.List[object]]::new()
$status='HOLD_INCOMPLETE';$failure=''
try{
 Record ("SourceCommit=$sourceCommit SourceTree=$sourceTree Release=HOLD RunnerSHA256="+(Hash $PSCommandPath))
 foreach($i in $inputs){
  $dst=Join-Path $out $i.Leaf;Copy-Item -LiteralPath $i.Path -Destination $dst
  if((Hash $dst) -ine $i.Digest){throw 'HOLD: approval copy'}
 }
 Copy-Item -LiteralPath $lock -Destination (Join-Path $out 'source-lock.tsv')
 if((Blob (Join-Path $out 'source-lock.tsv') (Plain $lock).Length) -cne '614664067825b7d9a4774d23e9c448fe2930982f'){throw 'HOLD: lock copy'}
 $manifest=foreach($e in $rows){
  $dst=Join-Path $stage $e.Path;[void][IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($dst))
  Copy-Item -LiteralPath (Join-Path $root $e.Path) -Destination $dst
  if((Blob $dst ([long]$e.Bytes)) -cne $e.GitBlob){throw 'HOLD: staged blob'}
  [pscustomobject]@{Path=$e.Path;GitBlob=$e.GitBlob;Bytes=$e.Bytes;SHA256=(Hash $dst)}
 }
 $manifest | Export-Csv -LiteralPath (Join-Path $out 'source-manifest.csv') -NoTypeInformation
 $tools.GetEnumerator() | ForEach-Object {[pscustomobject]@{Role=$_.Key;Path=$_.Value.Path;SHA256=$_.Value.SHA256}} | Export-Csv -LiteralPath (Join-Path $out 'toolchain.csv') -NoTypeInformation
 foreach($r in @('cmake','ctest')){
  $log=Run-Step ($r+'-version') $r @('--version')
  if((Get-Content -LiteralPath $log -TotalCount 1) -cne ($r+' version 3.30.0')){throw 'HOLD: version'}
 }
 foreach($s in $suites){
  Assert-Inputs;Assert-Stage
  $tag=$s.Exe;$b=Join-Path $out ('build-'+$tag)
  $null=Run-Step ($tag+'-configure') 'cmake' @('-S',(Join-Path $stage ('ci/'+$s.Dir)),'-B',$b,'-G','NMake Makefiles',
   ('-DCMAKE_CXX_COMPILER:FILEPATH='+$tools['cl'].Path),('-DCMAKE_MAKE_PROGRAM:FILEPATH='+$tools['nmake'].Path),
   ('-DCMAKE_LINKER:FILEPATH='+$tools['link'].Path),('-DCMAKE_RC_COMPILER:FILEPATH='+$tools['rc'].Path),
   ('-DCMAKE_MT:FILEPATH='+$tools['mt'].Path),'-DCMAKE_BUILD_TYPE:STRING=Release','-DCMAKE_FIND_USE_PACKAGE_REGISTRY:BOOL=FALSE')
  Check-Cache $b 'CMAKE_CXX_COMPILER' $tools['cl'].Path
  Check-Cache $b 'CMAKE_MAKE_PROGRAM' $tools['nmake'].Path
  Check-Cache $b 'CMAKE_LINKER' $tools['link'].Path
  Check-Cache $b 'CMAKE_RC_COMPILER' $tools['rc'].Path
  Check-Cache $b 'CMAKE_MT' $tools['mt'].Path
  $compiler=@(Get-ChildItem -LiteralPath (Join-Path $b 'CMakeFiles') -Filter CMakeCXXCompiler.cmake -File -Recurse)
  if($compiler.Count -ne 1 -or (Get-Content -LiteralPath $compiler[0].FullName -Raw) -notmatch 'set\(CMAKE_CXX_COMPILER_ID "MSVC"\)'){throw 'HOLD: compiler record'}
  $null=Run-Step ($tag+'-build') 'cmake' @('--build',$b,'--parallel','1','--target',$tag,'--verbose')
  $exe=Join-Path $b ($tag+'.exe');Assert-PE $exe;$digest=Hash $exe
  $objects=@(Get-ChildItem -LiteralPath (Join-Path $b ('CMakeFiles/'+$tag+'.dir')) -File -Recurse -Filter '*.obj')
  if($objects.Count -ne 1){throw 'HOLD: unexpected object count'}
  $null=Run-Step ($tag+'-object') 'dumpbin' @('/headers','/symbols','/directives',$objects[0].FullName)
  $null=Run-Step ($tag+'-pe') 'dumpbin' @('/headers','/imports','/dependents','/loadconfig',$exe)
  $pattern='^'+[regex]::Escape($s.Test)+'$'
  $list=Run-Step ($tag+'-enumerate') 'ctest' @('--test-dir',$b,'--show-only=json-v1','-R',$pattern)
  $tests=@((Get-Content -LiteralPath $list -Raw | ConvertFrom-Json).tests)
  if($tests.Count -ne 1 -or $tests[0].name -cne $s.Test -or @($tests[0].command).Count -ne 1){throw 'HOLD: test selection'}
  $selectedExe=Full $tests[0].command[0]
  if(!$selectedExe.Equals((Full $exe),[StringComparison]::OrdinalIgnoreCase)){throw 'HOLD: test executable'}
  $xmlPath=Join-Path $out ($tag+'.junit.xml')
  $null=Run-Step ($tag+'-ctest') 'ctest' @('--test-dir',$b,'-j','1','--no-tests=error','--output-on-failure','--output-junit',$xmlPath,'-R',$pattern)
  $settings=[Xml.XmlReaderSettings]::new();$settings.DtdProcessing=[Xml.DtdProcessing]::Prohibit;$settings.XmlResolver=$null
  $reader=[Xml.XmlReader]::Create($xmlPath,$settings)
  try{$xml=[Xml.XmlDocument]::new();$xml.XmlResolver=$null;$xml.Load($reader)}finally{$reader.Dispose()}
  $cases=$xml.SelectNodes('//testcase')
  if($cases.Count -ne 1 -or $cases[0].GetAttribute('name') -cne $s.Test -or $cases[0].GetAttribute('status') -cne 'run' -or
   $cases[0].SelectNodes('failure|error|skipped').Count -ne 0 -or (Hash $exe) -cne $digest){throw 'HOLD: JUnit or executable identity'}
  Assert-Inputs;Assert-Stage
  $results.Add([pscustomobject]@{Test=$s.Test;State='OBSERVED_EXIT_ZERO';ExeSHA256=$digest;ObjectSHA256=(Hash $objects[0].FullName)})
 }
 if($results.Count -eq 6){$status='OBSERVED_SIX_TESTS_REVIEW_REQUIRED'}
}catch{$failure=$_.Exception.Message;Record $failure}
finally{
 $results | Export-Csv -LiteralPath (Join-Path $out 'test-results.csv') -NoTypeInformation
 [ordered]@{Protocol='TRENDING-TR02-V01';SourceCommit=$sourceCommit;SourceTree=$sourceTree;State=$status;Observed=$results.Count;Failure=$failure;Release='HOLD';NativeAccepted=$false;AggregateAdmissionVerified=$false;IndependentPENCE=$false;Utc=[DateTimeOffset]::UtcNow.ToString('o')} |
  ConvertTo-Json -Depth 9 -WarningAction Stop | Set-Content -LiteralPath (Join-Path $out 'receipt.json') -Encoding utf8
 $artifacts=@(Get-ChildItem -LiteralPath $out -File -Force -Recurse)
 $artifacts | ForEach-Object {[pscustomobject]@{Path=[IO.Path]::GetRelativePath($out,$_.FullName);Bytes=$_.Length;SHA256=(Hash $_.FullName)}} |
  Export-Csv -LiteralPath (Join-Path $out 'evidence-manifest.csv') -NoTypeInformation
}
if($status -ne 'OBSERVED_SIX_TESTS_REVIEW_REQUIRED'){exit 1}
