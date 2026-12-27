# Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824
# 
# Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.
# 
# THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
# SPDX-License-Identifier: 0BSD
[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$RepositoryRoot,
      [Parameter(Mandatory=$true)][string]$EvidenceDirectory)
Set-StrictMode -Version 2.0
$ErrorActionPreference='Stop'
$root=[IO.Path]::GetFullPath($RepositoryRoot)
$out=[IO.Path]::GetFullPath($EvidenceDirectory)
if(-not $IsWindows -or -not [IO.Directory]::Exists($root) -or
 [IO.Directory]::Exists($out) -or $out -ceq $root -or
 $out.StartsWith($root+[IO.Path]::DirectorySeparatorChar,[StringComparison]::OrdinalIgnoreCase)){
 throw 'OCTANE|HOLD|UNSAFE_HOST_OR_DESTINATION'
}
[void][IO.Directory]::CreateDirectory($out)
$utf8=[Text.UTF8Encoding]::new($false,$true)
$receipt=Join-Path $out 'receipt.tsv'
$lines=[Collections.Generic.List[string]]::new()
function Record([string]$name,[string]$state,[string]$detail){
 $detail=$detail.Replace([char]9,' ').Replace([char]10,' ').Replace([char]13,' ')
 $line=$name+[char]9+$state+[char]9+$detail
 $lines.Add($line)
 [IO.File]::WriteAllText($receipt,([string]::Join([string][char]10,$lines)+[char]10),$utf8)
 Write-Host ('OCTANE|'+$name+'|'+$state+'|'+$detail)
}
$lines.Add('phase'+[char]9+'status'+[char]9+'detail')
Record 'UTC' 'OBSERVED' ([DateTimeOffset]::UtcNow.ToString('o'))
Record 'CI_SCOPE' 'OBSERVED' ('event='+$env:GITHUB_SHA+';run='+$env:GITHUB_RUN_ID+';attempt='+$env:GITHUB_RUN_ATTEMPT)
$cm=@(& cmake --version)
$cmExit=$LASTEXITCODE
$psVersion=$PSVersionTable.PSVersion.ToString()
if($cmExit -ne 0 -or $cm.Count -lt 1 -or $cm[0] -cne 'cmake version 3.30.0' -or $psVersion -cne '7.7.0'){
 Record 'TOOLCHAIN' 'HOLD' ('PowerShell='+$psVersion+';CMake='+($cm -join ';')+';required=7.7.0/3.30.0')
 throw 'OCTANE|HOLD|PIN_MISMATCH_NO_INSTALL'
}
Record 'TOOLCHAIN' 'PASS' 'version screening only; independent compiler trust pending'
$failed=0
$projects=@('r01','r02','r03','r04','r05','r06','r07','octane_r08')
foreach($p in $projects){
 $src=Join-Path $root ('ci/biofizz_pikingstar_'+$p)
 $build=Join-Path $out $p
 $log=Join-Path $out ($p+'.log')
 try{
  if(-not [IO.File]::Exists((Join-Path $src 'CMakeLists.txt'))){throw 'missing project'}
  & cmake -S $src -B $build -G 'Visual Studio 17 2022' -A x64 2>&1 | Tee-Object -FilePath $log
  if($LASTEXITCODE -ne 0){throw 'configure failed'}
  & cmake --build $build --config Release --parallel 1 2>&1 | Tee-Object -FilePath $log -Append
  if($LASTEXITCODE -ne 0){throw 'build failed'}
  & ctest --test-dir $build -C Release --verbose --output-on-failure --no-tests=error 2>&1 | Tee-Object -FilePath $log -Append
  if($LASTEXITCODE -ne 0){throw 'CTest failed'}
  Record $p 'PASS' ('CI_ONLY;log_sha256='+(Get-FileHash -LiteralPath $log -Algorithm SHA256).Hash)
 }catch{
  ++$failed
  Record $p 'HOLD' ([string]$_.Exception.Message)
 }
}
Record 'NATIVE_ACCEPTANCE' 'HOLD' 'Hosted CI diagnostic only; compiler trust, aggregate 4 GiB, independent PENCE and release approval outstanding'
if($failed){throw ('OCTANE|HOLD|FAILED_PROJECTS='+$failed)}
Write-Host 'OCTANE|CI_TESTS_COMPLETE|RELEASE=HOLD'
