<#
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
#>
# SPDX-License-Identifier: 0BSD
# SILVERTHREAD R30 V01: exact prior snapshot; authorized offline native host only.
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
 [System.Runtime.InteropServices.RuntimeInformation]::ProcessArchitecture.ToString() -cne 'X64' -or
 ![BitConverter]::IsLittleEndian){throw 'HOLD: approved native AMD64 PowerShell 7.7.0 only'}
if($env:VSCMD_ARG_TGT_ARCH -notin @('x64','amd64') -or $env:VSCMD_ARG_HOST_ARCH -notin @('x64','amd64')){
 throw 'HOLD: native x64 MSVC developer shell required'
}
foreach($name in @('CL','_CL_','LINK','_LINK_','CXX','CXXFLAGS','CMAKE_TOOLCHAIN_FILE','CMAKE_GENERATOR','CMAKE_GENERATOR_PLATFORM','CMAKE_GENERATOR_TOOLSET','CMAKE_PREFIX_PATH','CMAKE_BUILD_PARALLEL_LEVEL','CTEST_PARALLEL_LEVEL')){
 if([Environment]::GetEnvironmentVariable($name)){throw "HOLD: environment override $name"}
}
$sourceCommit='87a5548a96bf2bd6611672dcc53bdf1bb5dc9933'
$sourceTree='601f96b77f3ebcd07422a4c42924b66e3e7e1ed9'
$root=[IO.Path]::GetFullPath($SnapshotRoot).TrimEnd([char]92,[char]47)
$out=[IO.Path]::GetFullPath($EvidenceDirectory).TrimEnd([char]92,[char]47)
function Within([string]$path,[string]$parent){
 return $path.Equals($parent,[StringComparison]::OrdinalIgnoreCase) -or
 $path.StartsWith($parent+[IO.Path]::DirectorySeparatorChar,[StringComparison]::OrdinalIgnoreCase)
}
if($root.Length -lt 4 -or $out.Length -lt 4 -or !(Test-Path -LiteralPath $root -PathType Container) -or
 (Test-Path -LiteralPath $out) -or (Within $root $out) -or (Within $out $root)){
 throw 'HOLD: exact export and fresh disjoint evidence directory required'
}
if((Get-Item -LiteralPath $root -Force).Attributes -band [IO.FileAttributes]::ReparsePoint){throw 'HOLD: snapshot root reparse'}
function Hash([string]$path){return (Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash}
function PlainFile([string]$path){
 $item=Get-Item -LiteralPath $path -Force
 if($item.PSIsContainer -or ($item.Attributes -band [IO.FileAttributes]::ReparsePoint)){throw "HOLD: not plain file $path"}
 return $item
}
function Blob([string]$path,[long]$bytes){
 $null=PlainFile $path
 $f=[IO.FileStream]::new($path,[IO.FileMode]::Open,[IO.FileAccess]::Read,[IO.FileShare]::Read,65536,[IO.FileOptions]::SequentialScan)
 $a=[Security.Cryptography.IncrementalHash]::CreateHash([Security.Cryptography.HashAlgorithmName]::SHA1)
 $b=[Security.Cryptography.IncrementalHash]::CreateHash([Security.Cryptography.HashAlgorithmName]::SHA256)
 try{
  if($f.Length -ne $bytes){throw "HOLD: file length mismatch $path"}
  $prefix=[Text.Encoding]::ASCII.GetBytes(('blob '+$bytes.ToString([Globalization.CultureInfo]::InvariantCulture))+[char]0)
  $a.AppendData($prefix)
  $buf=[byte[]]::new(65536);[long]$total=0
  while(($n=$f.Read($buf,0,$buf.Length)) -gt 0){
   $total+=$n;if($total -gt $bytes){throw "HOLD: grew while hashing $path"}
   $a.AppendData($buf,0,$n);$b.AppendData($buf,0,$n)
  }
  if($total -ne $bytes -or $f.Length -ne $bytes){throw "HOLD: read length mismatch $path"}
  return [pscustomobject]@{GitBlob=[Convert]::ToHexString($a.GetHashAndReset()).ToLowerInvariant();SHA256=[Convert]::ToHexString($b.GetHashAndReset())}
 }finally{$a.Dispose();$b.Dispose();$f.Dispose()}
}
$lock=[IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../docs/printtexas/SILVERTHREAD_R30_SOURCE_LOCK_V01.tsv'))
$lockId=Blob $lock (PlainFile $lock).Length
if($lockId.GitBlob -cne 'eb4c081ef465776e5c60e6c3e07f01d63e6c462c'){throw 'HOLD: source lock bytes changed'}
$entries=@(Import-Csv -LiteralPath $lock -Delimiter ([char]9))
if($entries.Count -ne 3653){throw 'HOLD: source lock count'}
$expected=[Collections.Generic.Dictionary[string,object]]::new([StringComparer]::Ordinal)
$dirs=[Collections.Generic.HashSet[string]]::new([StringComparer]::Ordinal)
[long]$sum=0
foreach($e in $entries){
 if($e.Path -notmatch '^[^/\\]+(?:/[^/\\]+)*$' -or $e.Path -match '(^|/)\.\.?(/|$)' -or
  $e.Path -match '[<>:"|?*\x00-\x1f]' -or $e.Mode -cnotin @('100644','100755') -or
  $e.GitBlob -cnotmatch '^[0-9a-f]{40}$' -or $e.Bytes -notmatch '^(0|[1-9][0-9]*)$' -or $expected.ContainsKey($e.Path)){
  throw 'HOLD: malformed source lock'
 }
 $expected.Add($e.Path,$e);$sum+=[long]$e.Bytes
 $at=$e.Path.LastIndexOf('/')
 while($at -ge 0){$null=$dirs.Add($e.Path.Substring(0,$at));$at=$e.Path.LastIndexOf('/',$at-1)}
}
if($sum -ne 73749315){throw 'HOLD: source lock byte count'}
# Local alias/ancestry protection and external job/isolation approval remain
# independently required. This script does not provision or attest a job.
function Assert-Snapshot([bool]$capture){
 $files=[Collections.Generic.HashSet[string]]::new([StringComparer]::Ordinal)
 foreach($item in (Get-ChildItem -LiteralPath $root -Force -Recurse)){
  if($item.Attributes -band [IO.FileAttributes]::ReparsePoint){throw 'HOLD: snapshot reparse entry'}
  $rel=[IO.Path]::GetRelativePath($root,$item.FullName).Replace('\','/')
  if($item.PSIsContainer){if(!$dirs.Contains($rel)){throw "HOLD: extra directory $rel"}}
  elseif(!$expected.ContainsKey($rel) -or !$files.Add($rel)){throw "HOLD: extra or duplicate file $rel"}
 }
 if($files.Count -ne $expected.Count){throw 'HOLD: missing snapshot file'}
 $manifest=foreach($e in $entries){
  $m=Blob (Join-Path $root $e.Path) ([long]$e.Bytes)
  if($m.GitBlob -cne $e.GitBlob){throw "HOLD: source blob mismatch $($e.Path)"}
  [pscustomobject]@{Commit=$sourceCommit;Path=$e.Path;Mode=$e.Mode;Bytes=[long]$e.Bytes;GitBlob=$m.GitBlob;SHA256=$m.SHA256}
 }
 if($capture){$manifest | Export-Csv -LiteralPath (Join-Path $out 'source-manifest.csv') -NoTypeInformation}
}
$inputs=@(
 @{Path=[IO.Path]::GetFullPath($ApprovedToolLedger);Expected=$ApprovedToolLedgerSHA256;Leaf='approved-tools.csv'},
 @{Path=[IO.Path]::GetFullPath($SdkManifest);Expected=$SdkManifestSHA256;Leaf='sdk-manifest.raw'},
 @{Path=[IO.Path]::GetFullPath($AdmissionEvidence);Expected=$AdmissionEvidenceSHA256;Leaf='admission.raw'}
)
foreach($i in $inputs){
 if((Within $i.Path $root) -or (Within $i.Path $out) -or
 $i.Expected -notmatch '^[0-9a-fA-F]{64}$' -or (PlainFile $i.Path).Length -le 0 -or
 (Hash $i.Path) -ine $i.Expected){throw "HOLD: external evidence missing or changed $($i.Leaf)"}
}
$roles=@('cmake','ctest','cl','nmake','link','rc','mt','pwsh')
$tools=@{}
foreach($e in (Import-Csv -LiteralPath $inputs[0].Path)){
 if($e.Role -cnotin $roles -or $tools.ContainsKey($e.Role) -or ![IO.Path]::IsPathFullyQualified($e.Path) -or $e.SHA256 -notmatch '^[0-9a-fA-F]{64}$'){
  throw 'HOLD: approved tool ledger schema'
 }
 $path=[IO.Path]::GetFullPath($e.Path)
 if((Within $path $root) -or (Within $path $out) -or [IO.Path]::GetFileName($path) -ine ($e.Role+'.exe') -or
  (PlainFile $path).Length -le 0 -or (Hash $path) -ine $e.SHA256){throw "HOLD: tool identity $($e.Role)"}
 $tools[$e.Role]=[pscustomobject]@{Role=$e.Role;Path=$path;SHA256=$e.SHA256.ToUpperInvariant()}
}
if($tools.Count -ne $roles.Count -or $tools['cl'].SHA256 -cne 'D8C46A127D398EBA987CAECDA686EC54F8563774535D364A784AAFFAC7DAADEE' -or
 !$tools['pwsh'].Path.Equals((Get-Process -Id $PID).Path,[StringComparison]::OrdinalIgnoreCase)){
 throw 'HOLD: pinned MSVC and running PowerShell identity required'
}
function Assert-Inputs{
 foreach($i in $inputs){if((Hash $i.Path) -ine $i.Expected){throw 'HOLD: approval input changed'}}
 foreach($r in $roles){if((Hash $tools[$r].Path) -cne $tools[$r].SHA256){throw "HOLD: tool changed $r"}}
 if((Hash $lock) -cne $lockId.SHA256){throw 'HOLD: source lock changed'}
}
function Copy-Exact([string]$src,[string]$dst,[string]$digest){
 if(Test-Path -LiteralPath $dst){throw "HOLD: evidence destination exists $dst"}
 Copy-Item -LiteralPath $src -Destination $dst
 if((Hash $dst) -ine $digest -or (Hash $src) -ine $digest){throw 'HOLD: copy hash mismatch'}
}
# An external reviewer must approve the exact snapshot, toolchain/SDK closure,
# protected paths, offline host and actual aggregate 4 GiB/4096-byte admission.
# Input hashes are custody only, not a substitute for that review.
[void][IO.Directory]::CreateDirectory($out)
$build=Join-Path $out 'build'
$temp=Join-Path $out 'fixture-temp'
[void][IO.Directory]::CreateDirectory($temp)
$oldTmp=$env:TMP;$oldTemp=$env:TEMP
$env:TMP=$temp;$env:TEMP=$temp
$events=Join-Path $out 'events.log'
function Record([string]$line){
 Add-Content -LiteralPath $events -Value ([DateTimeOffset]::UtcNow.ToString('o')+' '+$line) -Encoding utf8
}
function Run-Step([string]$label,[string]$exe,[string[]]$argv){
 $log=Join-Path $out ($label+'.log')
 if(Test-Path -LiteralPath $log){throw 'HOLD: duplicate step'}
 $start=[DateTimeOffset]::UtcNow
 Record ($label+' begin '+(ConvertTo-Json -InputObject (@($exe)+$argv) -Depth 9 -WarningAction Stop -Compress))
 & $exe @argv *> $log
 $exit=$LASTEXITCODE
 $end=[DateTimeOffset]::UtcNow
 Record ($label+' exit='+$exit+' end='+$end.ToString('o'))
 return [pscustomobject]@{Label=$label;Exit=$exit;Start=$start.ToString('o');End=$end.ToString('o');StartMs=$start.ToUnixTimeMilliseconds();EndMs=$end.ToUnixTimeMilliseconds();Log=$log}
}
function Check-Cache([string]$key,[string]$want){
 $hits=@(Get-Content -LiteralPath (Join-Path $build 'CMakeCache.txt') | Where-Object {$_ -match ('^'+$key+':[^=]+=(.*)$')})
 if($hits.Count -ne 1){throw "HOLD: cache key $key"}
 $actual=($hits[0] -split '=',2)[1]
 if(![IO.Path]::GetFullPath($actual).Equals($want,[StringComparison]::OrdinalIgnoreCase)){throw "HOLD: configured tool $key"}
}
function Assert-AMD64([string]$path){
 $f=[IO.File]::Open($path,[IO.FileMode]::Open,[IO.FileAccess]::Read,[IO.FileShare]::Read)
 $b=[IO.BinaryReader]::new($f)
 try{
  if($f.Length -lt 64 -or $b.ReadUInt16() -ne 0x5a4d){throw 'HOLD: not PE'}
  $f.Position=60;$offset=$b.ReadInt32()
  if($offset -lt 64 -or $offset -gt $f.Length-6){throw 'HOLD: PE bounds'}
  $f.Position=$offset
  if($b.ReadUInt32() -ne 0x4550 -or $b.ReadUInt16() -ne 0x8664){throw 'HOLD: not AMD64 PE'}
 }finally{$b.Dispose()}
}
$original=@('milletstoned_silverhand_r30','milletstoned_silverhand_custody_r30','milletstoned_silverhand_aux_custody_r30','milletstoned_silverhand_filesystem_r30')
$supplemental=@('milletstoned_silverhand_qualification_r30','milletstoned_silverhand_artifacts_r30','milletstoned_silverhand_dobj_r30')
$results=[Collections.Generic.List[object]]::new()
$steps=[Collections.Generic.List[object]]::new()
function Run-Test([string]$name,[string]$group){
 $row=[pscustomobject]@{Name=$name;Group=$group;State='HOLD';Selected=0;Passed=0;Exit=$null;Start='';End='';StartMs=$null;EndMs=$null;Exe='';Log='';JUnit='';Error=''}
 try{
  $pattern='^'+[regex]::Escape($name)+'$'
  $list=Run-Step ($name+'-enumerate') $tools['ctest'].Path @('--test-dir',$build,'-C','Release','--show-only=json-v1','-R',$pattern)
  if($list.Exit -ne 0){throw 'HOLD: test enumeration'}
  $tests=@((Get-Content -LiteralPath $list.Log -Raw | ConvertFrom-Json).tests)
  if($tests.Count -ne 1 -or $tests[0].name -cne $name -or @($tests[0].command).Count -ne 1){throw 'HOLD: wrong test selection'}
  $exe=[IO.Path]::GetFullPath($tests[0].command[0])
  if(!$exe.Equals((Join-Path $build ($name+'.exe')),[StringComparison]::OrdinalIgnoreCase)){throw 'HOLD: unexpected test executable'}
  Assert-AMD64 $exe
  $digest=Hash $exe
  $row.Exe=Join-Path $out ($name+'.exe')
  Copy-Exact $exe $row.Exe $digest
  $row.Log=Join-Path $out ($name+'.ctest.log')
  $row.JUnit=Join-Path $out ($name+'.junit.xml')
  $row.Selected=1
  $run=Run-Step ($name+'-console') $tools['ctest'].Path @('--test-dir',$build,'-C','Release','-j','1','--no-tests=error','--output-on-failure','--output-log',$row.Log,'--output-junit',$row.JUnit,'-R',$pattern)
  $row.Exit=$run.Exit;$row.Start=$run.Start;$row.End=$run.End;$row.StartMs=$run.StartMs;$row.EndMs=$run.EndMs
  if($run.Exit -ne 0 -or (Hash $exe) -cne $digest -or (Hash $row.Exe) -cne $digest){throw 'HOLD: test exit or executable mismatch'}
  $null=PlainFile $row.Log;$null=PlainFile $row.JUnit
  $settings=[Xml.XmlReaderSettings]::new();$settings.DtdProcessing=[Xml.DtdProcessing]::Prohibit;$settings.XmlResolver=$null
  $reader=[Xml.XmlReader]::Create($row.JUnit,$settings)
  try{$xml=[Xml.XmlDocument]::new();$xml.XmlResolver=$null;$xml.Load($reader)}finally{$reader.Dispose()}
  $cases=$xml.SelectNodes('//testcase')
  if($cases.Count -ne 1 -or $cases[0].GetAttribute('name') -cne $name -or $cases[0].GetAttribute('status') -cne 'run' -or
   $cases[0].SelectNodes('failure|error|skipped').Count -ne 0){throw 'HOLD: JUnit mismatch'}
  $row.Passed=1;$row.State='OBSERVED_EXIT_ZERO'
 }catch{$row.Error=$_.Exception.Message;Record ($name+' '+$row.Error)}
 return $row
}
$status='HOLD_INCOMPLETE';$failure=''
try{
 Record ('SourceCommit='+$sourceCommit+' SourceTree='+$sourceTree+' Release=HOLD')
 Record ('RunnerSHA256='+(Hash $PSCommandPath))
 Record 'External host authority, offline isolation, SDK closure and actual aggregate admission require independent review.'
 Assert-Inputs
 foreach($i in $inputs){Copy-Exact $i.Path (Join-Path $out $i.Leaf) $i.Expected}
 Copy-Exact $lock (Join-Path $out 'source-lock.tsv') $lockId.SHA256
 Copy-Exact $tools['pwsh'].Path (Join-Path $out 'pwsh.exe') $tools['pwsh'].SHA256
 Assert-Snapshot $true
 foreach($r in @('cmake','ctest')){
  $s=Run-Step ($r+'-version') $tools[$r].Path @('--version')
  $steps.Add($s)
  if($s.Exit -ne 0 -or (Get-Content -LiteralPath $s.Log -TotalCount 1) -cne ($r+' version 3.30.0')){throw 'HOLD: CMake/CTest pin'}
 }
 $cfg=Run-Step 'configure' $tools['cmake'].Path @('-S',(Join-Path $root 'labs/MILLETSTONED'),'-B',$build,'-G','NMake Makefiles',
  ('-DCMAKE_CXX_COMPILER:FILEPATH='+$tools['cl'].Path),('-DCMAKE_MAKE_PROGRAM:FILEPATH='+$tools['nmake'].Path),
  ('-DCMAKE_LINKER:FILEPATH='+$tools['link'].Path),('-DCMAKE_RC_COMPILER:FILEPATH='+$tools['rc'].Path),
  ('-DCMAKE_MT:FILEPATH='+$tools['mt'].Path),'-DCMAKE_BUILD_TYPE:STRING=Release','-DCMAKE_FIND_USE_PACKAGE_REGISTRY:BOOL=FALSE')
 $steps.Add($cfg);if($cfg.Exit -ne 0){throw 'HOLD: configure failed'}
 foreach($item in @(@('CMAKE_CXX_COMPILER','cl'),@('CMAKE_MAKE_PROGRAM','nmake'),@('CMAKE_LINKER','link'),@('CMAKE_RC_COMPILER','rc'),@('CMAKE_MT','mt'))){
  Check-Cache $item[0] $tools[$item[1]].Path
 }
 $ci=@(Get-ChildItem -LiteralPath (Join-Path $build 'CMakeFiles') -Filter CMakeCXXCompiler.cmake -File -Recurse)
 if($ci.Count -ne 1 -or (Get-Content -LiteralPath $ci[0].FullName -Raw) -notmatch 'set\(CMAKE_CXX_COMPILER_ID "MSVC"\)'){throw 'HOLD: compiler identity'}
 $toolchain=[ordered]@{Commit=$sourceCommit;Tools=@(foreach($r in $roles){$tools[$r]});CompilerRecord=(Get-Content -LiteralPath $ci[0].FullName -Raw);
  SDKManifestSHA256=$SdkManifestSHA256;INCLUDE=$env:INCLUDE;LIB=$env:LIB;LIBPATH=$env:LIBPATH;PATH=$env:PATH;HostArchitecture=$env:VSCMD_ARG_HOST_ARCH;TargetArchitecture=$env:VSCMD_ARG_TGT_ARCH}
 ConvertTo-Json -InputObject $toolchain -Depth 9 -WarningAction Stop | Set-Content -LiteralPath (Join-Path $out 'toolchain.json') -Encoding utf8
 Assert-Inputs
 $bo=Run-Step 'build-original' $tools['cmake'].Path (@('--build',$build,'--parallel','1','--target')+$original)
 $steps.Add($bo);if($bo.Exit -ne 0){throw 'HOLD: original build failed'}
 Assert-Snapshot $false
 foreach($name in $original){$results.Add((Run-Test $name 'ORIGINAL'))}
 $bs=Run-Step 'build-supplemental' $tools['cmake'].Path (@('--build',$build,'--parallel','1','--target')+$supplemental)
 $steps.Add($bs)
 if($bs.Exit -eq 0){foreach($name in $supplemental){$results.Add((Run-Test $name 'SUPPLEMENTAL'))}}
 Assert-Snapshot $false;Assert-Inputs
 $o=@($results | Where-Object Group -ceq 'ORIGINAL')
 $s=@($results | Where-Object Group -ceq 'SUPPLEMENTAL')
 if($o.Count -eq 4 -and @($o | Where-Object State -cne 'OBSERVED_EXIT_ZERO').Count -eq 0){
  $aggregate=Join-Path $out 'ctest-original.log'
  foreach($r in $o){
   Add-Content -LiteralPath $aggregate -Value ('=== '+$r.Name+' ===') -Encoding utf8
   Add-Content -LiteralPath $aggregate -Value (Get-Content -LiteralPath $r.Log -Raw) -Encoding utf8
  }
  $roleRows=[Collections.Generic.List[object]]::new()
  function Add-Role([string]$role,[string]$path){
   $i=PlainFile $path;if($i.Length -le 0 -or $i.Length -gt 1GB){throw 'HOLD: raw artifact length'}
   $roleRows.Add([pscustomobject]@{Index=$roleRows.Count;Role=$role;File=[IO.Path]::GetRelativePath($out,$path);Bytes=$i.Length;SHA256=(Hash $path)})
  }
  Add-Role 'source' (Join-Path $out 'source-manifest.csv')
  Add-Role 'toolchain' (Join-Path $out 'toolchain.json')
  Add-Role 'build_log' $bo.Log
  Add-Role 'ctest_log' $aggregate
  Add-Role 'sdk' (Join-Path $out 'sdk-manifest.raw')
  Add-Role 'powershell' (Join-Path $out 'pwsh.exe')
  Add-Role 'configure_log' $cfg.Log
  $names=@('model','custody','auxiliary','filesystem')
  for($i=0;$i -lt 4;++$i){Add-Role ($names[$i]+'_exe') $o[$i].Exe;Add-Role ($names[$i]+'_log') $o[$i].Log;Add-Role ($names[$i]+'_junit') $o[$i].JUnit}
  if($roleRows.Count -ne 19 -or ($roleRows | Measure-Object Bytes -Sum).Sum -gt 4GB){throw 'HOLD: raw read-volume cap'}
  $roleRows | Export-Csv -LiteralPath (Join-Path $out 'v02-raw-role-ledger.csv') -NoTypeInformation
  if($s.Count -eq 3 -and @($s | Where-Object State -cne 'OBSERVED_EXIT_ZERO').Count -eq 0){
   $status='SCOPED_NATIVE_EXIT_ZERO_REVIEW_REQUIRED'
  }else{$status='ORIGINAL_EXIT_ZERO_SUPPLEMENTAL_HOLD'}
 }else{$status='HOLD_ORIGINAL_INCOMPLETE_OR_FAILED'}
}catch{$failure=$_.Exception.Message;Record ('HOLD '+$failure)}
finally{
 $env:TMP=$oldTmp;$env:TEMP=$oldTemp
 $steps | Export-Csv -LiteralPath (Join-Path $out 'steps.csv') -NoTypeInformation
 $results | Export-Csv -LiteralPath (Join-Path $out 'test-results.csv') -NoTypeInformation
 @('Protocol=SILVERTHREAD-R30-V01',"SourceCommit=$sourceCommit","SourceTree=$sourceTree","Status=$status","Failure=$failure",
 'OriginalDenominator=4','SupplementalDenominator=3','RawRoleLedger=ONLY_IF_FOUR_OBSERVED_EXIT_ZERO',
 'FullSource=EXACT_GIT_BLOB_EXPORT_IF_CHECKED','IndependentAuthentication=PENDING','AggregateAdmission=EXTERNAL_EVIDENCE_REVIEW_REQUIRED',
 'ActualCrashPowerLoss=NOT_ESTABLISHED','Hardware=NOT_INVOKED','LOT42_AUTHORIZED=false','Release=HOLD',"UTC=$([DateTimeOffset]::UtcNow.ToString('o'))") |
 Set-Content -LiteralPath (Join-Path $out 'receipt.txt') -Encoding utf8
 $manifest=foreach($f in (Get-ChildItem -LiteralPath $out -File -Force -Recurse | Sort-Object FullName)){
  if($f.Attributes -band [IO.FileAttributes]::ReparsePoint){throw 'HOLD: evidence reparse entry'}
  [pscustomobject]@{File=[IO.Path]::GetRelativePath($out,$f.FullName);Bytes=$f.Length;SHA256=(Hash $f.FullName)}
 }
 $seal=Join-Path $out 'manifest.sha256.csv'
 $manifest | Export-Csv -LiteralPath $seal -NoTypeInformation
 Get-Content -LiteralPath (Join-Path $out 'receipt.txt')
 Get-FileHash -LiteralPath $seal -Algorithm SHA256
}
if($status -cne 'SCOPED_NATIVE_EXIT_ZERO_REVIEW_REQUIRED' -or $failure){throw 'HOLD: scoped native qualification incomplete; preserve evidence'}
