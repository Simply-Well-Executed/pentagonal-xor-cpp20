<#
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
#>
[CmdletBinding()]
param(
 [Parameter(Mandatory)][string]$ApprovalPath,
 [Parameter(Mandatory)][string]$ApprovedSha256,
 [Parameter(Mandatory)][string]$SourceRoot,
 [Parameter(Mandatory)][string]$EvidenceRoot,
 [Parameter(Mandatory)][ValidatePattern('^[A-Za-z0-9][A-Za-z0-9_-]{0,63}$')][string]$RunId,
 [Parameter(Mandatory)][ValidateSet('x86','AMD64')][string]$Architecture,
 [Parameter(Mandatory)][ValidateSet('O2','Od')][string]$Optimization,
 [Parameter(Mandatory)][ValidateSet('Build','Run')][string]$Phase
)
Set-StrictMode -Version 2.0
$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $false
$ProgressPreference = 'SilentlyContinue'
$cap = [uint64]4294967296
$capPages = [uint64]1048576
$entry = 'd36b1ccbb35234cb0f4e5362d32ab02ffd749c98'
$sourcePins = [ordered]@{
 'shared/BIOFIZZ_UNBLOCKEDNCHANGE_IRREGULAR_DIPLO_ROOT_R01.hpp' = 'ff008736551a7cfd9d987667c8b5017909bda391'
 'tests/BIOFIZZ_UNBLOCKEDNCHANGE_IRREGULAR_DIPLO_ROOT_R01_test.cpp' = '772595601fcc6d019f76fc1fe0859cd5b696f596'
 'tests/BIOFIZZ_UNBLOCKEDNCHANGE_IDR_NATIVE_QUALIFICATION_R01_test.cpp' = '7c8aca7cd70cab7e357bb78f9d8f5acfe46fe7f0'
}
$run = $null
$script:ordinal = [uint64]0
$script:started = [uint64]0
$script:matched = [uint64]0
$script:active = $false
$script:admissionId = ''
$script:approvalDigest = ''
function Stop-IDR([string]$Reason) { throw "STOP/IDR: $Reason" }
function Now-Zulu { [DateTimeOffset]::UtcNow.ToString('o') }
function Local-Path([string]$Path) {
 if ($Path -notmatch '^[A-Za-z]:[\\/]') { Stop-IDR 'absolute local drive path required' }
 $full = [IO.Path]::GetFullPath($Path)
 # Reject alternate data streams and nonlocal namespaces. Provisioned volume/reparse
 # point custody is also an external supervisor obligation.
 if ($full.Substring(2).Contains(':')) { Stop-IDR 'alternate stream path' }
 return $full
}
function Hash-File([string]$Path) {
 return (Get-FileHash -LiteralPath $Path -Algorithm SHA256).Hash.ToLowerInvariant()
}
function Pin-File([string]$Path,[string]$Expected) {
 if ($Expected -cnotmatch '^[0-9a-f]{64}$') { Stop-IDR 'missing/invalid SHA256 pin' }
 if (!(Test-Path -LiteralPath $Path -PathType Leaf)) { Stop-IDR "missing file $Path" }
 if ((Hash-File $Path) -cne $Expected) { Stop-IDR "digest mismatch $Path" }
}
function Read-Record([string]$Path) {
 if ((Get-Item -LiteralPath $Path).Length -gt 1048576) { Stop-IDR 'JSON exceeds 1 MiB' }
 return (Get-Content -LiteralPath $Path -Raw -Encoding utf8 | ConvertFrom-Json -AsHashtable -Depth 9)
}
function Write-New([string]$Path,$Value) {
 $json = ConvertTo-Json -InputObject $Value -Depth 9 -WarningAction Stop
 $bytes = [Text.UTF8Encoding]::new($false,$true).GetBytes($json)
 $stream = [IO.File]::Open($Path,[IO.FileMode]::CreateNew,[IO.FileAccess]::Write,[IO.FileShare]::None)
 try { $stream.Write($bytes,0,$bytes.Length); $stream.Flush($true) } finally { $stream.Dispose() }
}
function U64($Value) {
 # Decimal strings only: JSON floating point and signed coercion are forbidden.
 if ($Value -isnot [string] -or $Value -cnotmatch '^(0|[1-9][0-9]{0,19})$') { Stop-IDR 'noncanonical unsigned integer' }
 [uint64]$v = 0
 if (![uint64]::TryParse($Value,[Globalization.NumberStyles]::None,[Globalization.CultureInfo]::InvariantCulture,[ref]$v)) { Stop-IDR 'unsigned overflow' }
 return $v
}
function Pages([uint64]$Bytes) {
 [uint64]$q = $Bytes -shr 12
 if (($Bytes -band [uint64]4095) -ne 0) { $q += [uint64]1 }
 return $q
}
function Git-Blob([string]$Path) {
 # Scoped small source files only. Git SHA1 checks frozen object identity,
 # independent SHA256 pins are additionally required.
 if ((Get-Item -LiteralPath $Path).Length -gt 1048576) { Stop-IDR 'source exceeds bound' }
 $b = [IO.File]::ReadAllBytes($Path)
 $h = [Text.Encoding]::ASCII.GetBytes("blob $($b.Length)" + [char]0)
 $sha = [Security.Cryptography.IncrementalHash]::CreateHash([Security.Cryptography.HashAlgorithmName]::SHA1)
 try { $sha.AppendData($h); $sha.AppendData($b); return [Convert]::ToHexString($sha.GetHashAndReset()).ToLowerInvariant() } finally { $sha.Dispose() }
}
function Copy-New([string]$From,[string]$To) {
 [IO.File]::Copy($From,$To,$false)
}
function Assert-Inventory {
 foreach ($item in $approval.inventory) { Pin-File (Local-Path $item.path) $item.sha256 }
 foreach ($name in @('PATH','INCLUDE','LIB','LIBPATH','VCToolsInstallDir','WindowsSdkDir','WindowsSDKVersion','VSCMD_ARG_TGT_ARCH','TEMP','TMP')) {
  $actual = [Environment]::GetEnvironmentVariable($name)
  if (!$approval.environment.Contains($name) -or [string]$actual -cne [string]$approval.environment[$name]) { Stop-IDR "environment mismatch $name" }
 }
 foreach ($name in @('CL','_CL_','LINK','_LINK_','CC','CXX','CFLAGS','CXXFLAGS','LDFLAGS')) {
  if (![string]::IsNullOrEmpty([Environment]::GetEnvironmentVariable($name))) { Stop-IDR "unexpected override $name" }
 }
}
function Invoke-Broker([string]$Mode,[string]$File,[string[]]$Arguments,[string]$Work,[int]$Expected,[string]$CaseId) {
 # The broker is separately approved and already covered by the outer admission.
 # No direct launch fallback. Request/receipt are data, never evaluated as code.
 Assert-Inventory
 $script:ordinal += [uint64]1
 $id = '{0:D4}-{1}' -f $script:ordinal,$CaseId
 $dir = Join-Path $run $id
 New-Item -ItemType Directory -Path $dir -ErrorAction Stop | Out-Null
 $request = Join-Path $dir 'request.json'
 $reply = Join-Path $dir 'broker-receipt.json'
 $stdout = Join-Path $dir 'stdout.bin'
 $stderr = Join-Path $dir 'stderr.bin'
 $trace = Join-Path $dir 'native-trace.bin'
 $targetHash = if ($Mode -eq 'invoke') { Hash-File $File } else { '' }
 $record = [ordered]@{
  schema='IDR-BROKER-R01'; mode=$Mode; run=$RunId; case_id=$id; approval_sha256=$script:approvalDigest
  admission_id=$script:admissionId; collector_pid=[string]$PID; source_revision=$entry
  architecture=$Architecture; optimization=$Optimization; phase=$Phase
  target=$File; target_sha256=$targetHash; argv=@($Arguments); working_directory=$Work
  expected_exit=$Expected; cap_bytes=[string]$cap; reserved_pages=[string]$reservedPages
  reserve_grounding_pages=[string]$groundPages; timeout_seconds=$approval.timeout_seconds
  stdout_path=$stdout; stderr_path=$stderr; trace_path=$trace; created_utc=(Now-Zulu)
 }
 Write-New $request $record
 $requestHash = Hash-File $request
 $begin = Now-Zulu
 $script:active = $true
 $script:started += [uint64]1
 & $broker $Mode $request $reply 1> (Join-Path $dir 'broker.stdout.txt') 2> (Join-Path $dir 'broker.stderr.txt')
 $brokerExit = $LASTEXITCODE
 $end = Now-Zulu
 Write-New (Join-Path $dir 'broker-invocation.json') @{start=$begin;end=$end;exit=$brokerExit;request_sha256=$requestHash;broker_sha256=(Hash-File $broker)}
 if ($brokerExit -ne 0 -or !(Test-Path -LiteralPath $reply -PathType Leaf)) { Stop-IDR 'broker failed or receipt absent; reconciliation required' }
 $r = Read-Record $reply
 if ($r.schema -cne 'IDR-BROKER-R01' -or $r.request_sha256 -cne $requestHash -or
     $r.run -cne $RunId -or $r.case_id -cne $id -or $r.admission_id -cne $script:admissionId -or
     $r.target_sha256 -cne $targetHash -or $r.containment -cne 'ENFORCED' -or $r.descendants_quiescent -ne $true) { Stop-IDR 'broker binding or containment evidence mismatch' }
 if ((U64 $r.aggregate_peak_bytes) -gt $cap -or (U64 $r.aggregate_reserved_pages) -gt $reservedPages -or
     (U64 $r.aggregate_reserved_pages) -lt $groundPages -or (U64 $r.unaccounted_bytes) -ne 0) { Stop-IDR 'ALONZ observed scope invalid' }
 foreach ($pair in @(@($stdout,$r.stdout_sha256),@($stderr,$r.stderr_sha256),@($trace,$r.trace_sha256))) {
  Pin-File $pair[0] $pair[1]
 }
 if ((Get-Item -LiteralPath $trace).Length -eq 0) { Stop-IDR 'empty native trace' }
 $script:active = $false
 if ($Mode -eq 'invoke') { Pin-File $File $targetHash }
 if ($r.exit_code -isnot [long] -and $r.exit_code -isnot [int]) { Stop-IDR 'noninteger target exit' }
 $status = if ($r.exit_code -eq $Expected) {'MATCH'} else {'FAIL'}
 Write-New (Join-Path $dir 'comparison.json') @{case_id=$id;expected_exit=$Expected;actual_exit=$r.exit_code;status=$status;receipt_sha256=(Hash-File $reply);recorded_utc=(Now-Zulu)}
 if ($status -ne 'MATCH') { Stop-IDR "case $id expected $Expected got $($r.exit_code)" }
 $script:matched += [uint64]1
}
try {
 if (!$IsWindows -or $PSVersionTable.PSEdition -cne 'Core' -or $PSVersionTable.PSVersion.ToString() -cne '7.7.0') { Stop-IDR 'exact native Windows PowerShell Core 7.7.0 required' }
 $ApprovalPath = Local-Path $ApprovalPath
 $SourceRoot = Local-Path $SourceRoot
 $EvidenceRoot = Local-Path $EvidenceRoot
 Pin-File $ApprovalPath $ApprovedSha256
 $approval = Read-Record $ApprovalPath
 $script:approvalDigest = $ApprovedSha256
 if ($approval.schema -cne 'IDR-COLLECTOR-R01' -or $approval.source_revision -cne $entry -or
     $approval.architecture -cne $Architecture -or $approval.optimization -cne $Optimization -or $approval.phase -cne $Phase) { Stop-IDR 'approval scope mismatch' }
 if ($approval.run_id -cne $RunId -or $approval.admission_id -cnotmatch '^[A-Za-z0-9_-]{1,128}$' -or
     $approval.reviewer -isnot [string] -or [string]::IsNullOrWhiteSpace($approval.reviewer)) { Stop-IDR 'approval identity missing' }
 $script:admissionId = $approval.admission_id
 if ((U64 $approval.timeout_seconds) -eq 0 -or (U64 $approval.timeout_seconds) -gt 86400) { Stop-IDR 'timeout outside scope' }
 Pin-File (Local-Path $PSCommandPath) $approval.collector_sha256
 $hostExe = Local-Path ([Diagnostics.Process]::GetCurrentProcess().MainModule.FileName)
 Pin-File $hostExe $approval.pwsh_sha256
 $broker = Local-Path $approval.broker.path
 Pin-File $broker $approval.broker.sha256
 if ([IO.Path]::GetExtension($broker) -ine '.exe') { Stop-IDR 'native broker executable required' }
 $tools = @{}
 foreach ($role in @('cl','link','dumpbin')) {
  $tools[$role] = Local-Path $approval.tools[$role].path
  Pin-File $tools[$role] $approval.tools[$role].sha256
 }
 if ($approval.inventory.Count -lt 1 -or $approval.inventory.Count -gt 4096) { Stop-IDR 'inventory size' }
 Assert-Inventory
 $expectedArch = if ($Architecture -eq 'x86') {'x86'} else {'x64'}
 if ($env:VSCMD_ARG_TGT_ARCH -cne $expectedArch) { Stop-IDR 'developer shell architecture mismatch' }
 $remaining = $capPages
 $groundPages = [uint64]0
 foreach ($key in @('original','replacement','workers','runtime','io','grounding','unassigned')) {
  $charge = Pages (U64 $approval.budget[$key])
  if ($charge -gt $remaining) { Stop-IDR 'SHORT/RESOURCE: aggregate exceeds 4GiB' }
  $remaining -= $charge
  if ($key -eq 'grounding') { $groundPages = $charge }
 }
 $reservedPages = $capPages - $remaining
 if ($groundPages -eq 0 -or $reservedPages -eq 0) { Stop-IDR 'protected GROUNDING reserve required' }
 # Outer supervisor MUST admit collector itself before PowerShell begins.
 # This is a preflight calculation, not an OS reservation.
 if (!(Test-Path -LiteralPath $EvidenceRoot -PathType Container)) { Stop-IDR 'existing exclusive evidence parent required' }
 $run = Join-Path $EvidenceRoot $RunId
 if (Test-Path -LiteralPath $run) { $run = $null; Stop-IDR 'run already exists' }
 New-Item -ItemType Directory -Path $run -ErrorAction Stop | Out-Null
 Copy-New $ApprovalPath (Join-Path $run 'approval.json')
 Pin-File (Join-Path $run 'approval.json') $ApprovedSha256
 Write-New (Join-Path $run 'entry.json') @{run=$RunId;utc=(Now-Zulu);source_revision=$entry;phase=$Phase;architecture=$Architecture;optimization=$Optimization;approval_sha256=$ApprovedSha256;reserved_pages=[string]$reservedPages;grounding_pages=[string]$groundPages;collector_pid=$PID;collector_sha256=$approval.collector_sha256;psversion=$PSVersionTable.PSVersion.ToString()}
 # First broker call validates live outer containment and all reservation categories.
 Invoke-Broker 'probe' '' @() $run 0 'outer-admission'
 $snapshot = Join-Path $run 'snapshot'
 New-Item -ItemType Directory -Path $snapshot | Out-Null
 foreach ($relative in $sourcePins.Keys) {
  $src = Join-Path $SourceRoot $relative
  Pin-File $src $approval.sources[$relative]
  if ((Git-Blob $src) -cne $sourcePins[$relative]) { Stop-IDR "frozen Git blob mismatch $relative" }
  $dest = Join-Path $snapshot $relative
  $parent = Split-Path -Parent $dest
  if (!(Test-Path -LiteralPath $parent)) { New-Item -ItemType Directory -Path $parent | Out-Null }
  Copy-New $src $dest
  Pin-File $dest $approval.sources[$relative]
 }
 $fixtures = [ordered]@{
  original='tests/BIOFIZZ_UNBLOCKEDNCHANGE_IRREGULAR_DIPLO_ROOT_R01_test.cpp'
  runtime='tests/BIOFIZZ_UNBLOCKEDNCHANGE_IDR_NATIVE_QUALIFICATION_R01_test.cpp'
 }
 if ($Phase -eq 'Build') {
  foreach ($name in $fixtures.Keys) {
   $dir = Join-Path $run $name
   New-Item -ItemType Directory -Path $dir | Out-Null
   $src = Join-Path $snapshot $fixtures[$name]
   $flags = @('/nologo','/Bv','/c','/std:c++20','/permissive-','/Zc:__cplusplus','/utf-8','/GS','/W4','/WX','/MT','/Zi',"/$Optimization",'/FAs','/Faidr.asm','/Foidr.obj','/Fdidr-compile.pdb')
   if ($Architecture -eq 'x86') { $flags += '/arch:IA32' }
   Invoke-Broker 'invoke' $tools.cl ($flags+@($src)) $dir 0 "$name-compile"
   $machine = if ($Architecture -eq 'x86') {'X86'} else {'X64'}
   Invoke-Broker 'invoke' $tools.link @('/NOLOGO','/DEBUG','/INCREMENTAL:NO',"/MACHINE:$machine",'/OUT:idr.exe','/PDB:idr.pdb','/MAP:idr.map','idr.obj') $dir 0 "$name-link"
   foreach ($opt in @('HEADERS','DIRECTIVES','SYMBOLS','DISASM')) {
    Invoke-Broker 'invoke' $tools.dumpbin @("/$opt",'idr.obj') $dir 0 "$name-obj-$opt"
   }
   foreach ($opt in @('HEADERS','IMPORTS','DEPENDENTS','DISASM')) {
    Invoke-Broker 'invoke' $tools.dumpbin @("/$opt",'idr.exe') $dir 0 "$name-pe-$opt"
   }
   if ($Architecture -eq 'AMD64') { Invoke-Broker 'invoke' $tools.dumpbin @('/UNWINDINFO','idr.exe') $dir 0 "$name-unwind" }
   $hashes = [ordered]@{}
   foreach ($file in @('idr.obj','idr.exe','idr.asm','idr-compile.pdb','idr.pdb','idr.map')) {
    $hashes[$file] = Hash-File (Join-Path $dir $file)
   }
   Write-New (Join-Path $dir 'artifacts.json') $hashes
  }
 } else {
  # A separately approved post-build corpus and exact build binaries are mandatory.
  $corpus = Local-Path $approval.corpus.path
  Pin-File $corpus $approval.corpus.sha256
  Copy-New $corpus (Join-Path $run 'corpus.json')
  Pin-File (Join-Path $run 'corpus.json') $approval.corpus.sha256
  $cases = Read-Record (Join-Path $run 'corpus.json')
  if ($cases.schema -cne 'IDR-CASES-R01' -or $cases.cohort -cne $approval.corpus.cohort -or
      $cases.cases.Count -lt 8 -or $cases.cases.Count -gt 512) { Stop-IDR 'corpus scope/count' }
  $seen = @{}
  $positive = @{}
  $negative = 0
  foreach ($c in $cases.cases) {
   if ($c.id -cnotmatch '^[A-Za-z0-9_-]{1,48}$' -or $seen.ContainsKey($c.id) -or
       $c.argv -isnot [array] -or $c.argv.Count -gt 8) { Stop-IDR 'case identity or argv shape' }
   $seen[$c.id] = $true
   foreach ($a in $c.argv) { if ($a -isnot [string] -or $a -cnotmatch '^[A-Za-z0-9_-]{0,8194}$') { Stop-IDR 'argv outside frozen ASCII contract' } }
   $e = U64 $c.expected_exit
   if ($e -ne 0 -and $e -ne 2 -and ($e -lt 64 -or $e -gt 95)) { Stop-IDR 'unsupported expected exit' }
   if ($e -eq 0) {
    if ($c.argv.Count -lt 1 -or $c.argv[0] -cnotin @('raw','pattern','tree','deep')) { Stop-IDR 'positive case mode' }
    $positive[$c.argv[0]] = $true
   } else { $negative++ }
  }
  if ($positive.Count -ne 4 -or $negative -lt 2 -or (U64 $cases.cases[-1].expected_exit) -ne 0) { Stop-IDR 'required mode/negative/recovery coverage' }
  foreach ($name in $fixtures.Keys) {
   $bin = Local-Path $approval.binaries[$name].path
   Pin-File $bin $approval.binaries[$name].sha256
   $dest = Join-Path $run "$name.exe"
   Copy-New $bin $dest
   Pin-File $dest $approval.binaries[$name].sha256
   if ($name -eq 'original') {
    Invoke-Broker 'invoke' $dest @() $run 0 'original-full'
   } else {
    foreach ($c in $cases.cases) {
     Pin-File $dest $approval.binaries[$name].sha256
     Invoke-Broker 'invoke' $dest ([string[]]$c.argv) $run ([int](U64 $c.expected_exit)) $c.id
    }
   }
  }
 }
 foreach ($relative in $sourcePins.Keys) { Pin-File (Join-Path $snapshot $relative) $approval.sources[$relative] }
 Invoke-Broker 'close' '' @() $run 0 'outer-reconciliation'
 Write-New (Join-Path $run 'disposition.json') @{status='EVIDENCE_COLLECTED_REVIEW_REQUIRED';release='HOLD';native_qualified=$false;run=$RunId;phase=$Phase;started=[string]$script:started;matched=[string]$script:matched;utc=(Now-Zulu)}
} catch {
 $reason = $_.Exception.Message
 if ($null -ne $run -and (Test-Path -LiteralPath $run -PathType Container)) {
  try { Write-New (Join-Path $run 'STOP.json') @{status='STOP';release='HOLD';run=$RunId;reason=$reason;broker_state_uncertain=$script:active;started=[string]$script:started;matched=[string]$script:matched;utc=(Now-Zulu);route='retain evidence; reconcile through external supervisor and GROUNDING if SHORT'} } catch { [Console]::Error.WriteLine("STOP receipt unavailable: $($_.Exception.Message)") }
 }
 [Console]::Error.WriteLine($reason)
 exit 1
}
