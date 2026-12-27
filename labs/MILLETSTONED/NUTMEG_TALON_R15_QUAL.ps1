<#
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
#>
# SPDX-License-Identifier: 0BSD
# TALON R15: isolated native AMD64 MSVC, modular + zero-include translation unit.
param([switch]$AuthorizeNative64)
Set-StrictMode -Version 2.0
$ErrorActionPreference='Stop'
$PSNativeCommandUseErrorActionPreference=$false
if(!$AuthorizeNative64){throw 'HOLD: explicit R15 authorization required'}
if(!$IsWindows -or $PSVersionTable.PSVersion.Major -lt 7 -or ![BitConverter]::IsLittleEndian -or ![Environment]::Is64BitProcess){throw 'HOLD: Windows x64 PowerShell 7+ required'}
if([System.Runtime.InteropServices.RuntimeInformation]::ProcessArchitecture.ToString() -ne 'X64'){throw 'HOLD: x64 process required'}
foreach($name in @('CL','_CL_','LINK','_LINK_')){if([Environment]::GetEnvironmentVariable($name)){throw "HOLD: override $name"}}
$repo=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../..')).Path
$out=Join-Path $HOME 'sf05/NUTMEG-TALON-R15'
$zip=Join-Path $HOME 'sf05/NUTMEG-TALON-R15-EVIDENCE.zip'
if((Test-Path -LiteralPath $out) -or (Test-Path -LiteralPath $zip)){throw 'HOLD: preserve existing R15 evidence'}
$bin='C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Tools\MSVC\14.52.37025\bin\HostX64\x64'
$cl=Join-Path $bin 'cl.exe'
$dump=Join-Path $bin 'dumpbin.exe'
$tools=[ordered]@{}
$tools[$cl]='D8C46A127D398EBA987CAECDA686EC54F8563774535D364A784AAFFAC7DAADEE'
$tools[$dump]='91FB8A48A31959B2E27A605615FE20A1FAC1293A43D2AA5385A190E02363B4DA'
function Hash([string]$p){(Get-FileHash -LiteralPath $p -Algorithm SHA256).Hash}
function AssertHash([string]$p,[string]$h){if((Hash $p) -ine $h){throw "HOLD: Hash mismatch $p"}}
function Blob([string]$p){
    $b=[IO.File]::ReadAllBytes($p)
    $prefix=[Text.Encoding]::ASCII.GetBytes("blob $($b.Length)"+[char]0)
    [Convert]::ToHexString([Security.Cryptography.SHA1]::HashData([byte[]]($prefix+$b))).ToLowerInvariant()
}
$expected=[ordered]@{
    'shared/FLOMOTION_R01.hpp'='f430f1dcd5beb38712f0429649c06c13dd08d7a5'
    'shared/FLOMOTION_R02.hpp'='f46c0cc8fc15b787cdcd8e97f0f9c37bf51fa91f'
    'shared/BIOFIZZ_ENGINE2D3D_R01.hpp'='10f19741fcde9eb393d46f5a7b48352c9be25969'
    'shared/BIOFIZZ_FLOMOTION_XX_R02.hpp'='c0a3e0d16ac546f8b625788dc047d4c83c20f267'
    'labs/MILLETSTONED/NUTMEG_TALON_R15_CORE.cpp'='d1c80f870f8a60ce206a0a53d1664c91425b7e7d'
    'docs/BIOFIZZ/FLOMOTION_PROJECT_V01.md'='8905426430da3381dbea71584e0548c8ed1da938'
    'docs/BIOFIZZ/FLOMOTION_DIFFERENTIAL_R02.md'='d1ee77631abd74f3b334f5fcabd264e89952fb17'
}
$exports=@('nutmeg_flomotion_product_r02','nutmeg_flomotion_xy_r02','nutmeg_flomotion_track_r02','nutmeg_biofizz_xx_preview_r02')
foreach($p in $tools.Keys){AssertHash $p $tools[$p]}
$sources=@(foreach($f in $expected.Keys){
    $p=Join-Path $repo $f
    if((Blob $p) -cne $expected[$f]){throw "HOLD: Source blob mismatch $f"}
    [pscustomobject]@{File=$f;Blob=$expected[$f];SHA256=(Hash $p)}
})
New-Item -ItemType Directory -Path $out | Out-Null
$stage=Join-Path $out 'selected'
foreach($s in $sources){
    $dst=Join-Path $stage $s.File
    New-Item -ItemType Directory -Path (Split-Path -Parent $dst) -Force | Out-Null
    Copy-Item -LiteralPath (Join-Path $repo $s.File) -Destination $dst
    AssertHash $dst $s.SHA256
}
function AssertInputs {
    foreach($p in $tools.Keys){AssertHash $p $tools[$p]}
    foreach($s in $sources){AssertHash (Join-Path $repo $s.File) $s.SHA256;AssertHash (Join-Path $stage $s.File) $s.SHA256}
}
$sources | Export-Csv (Join-Path $out 'source-ledger.csv') -NoTypeInformation
Get-FileHash -LiteralPath @($cl,$dump) | Export-Csv (Join-Path $out 'toolchain-ledger.csv') -NoTypeInformation
$source=Join-Path $stage 'labs/MILLETSTONED/NUTMEG_TALON_R15_CORE.cpp'
$flat=Join-Path $out 'BIOFIZZ_FLOMOTION_R02_MONOLITH.cpp'
$common=@('/nologo','/TP','/std:c++20','/Zc:__cplusplus','/Zc:preprocessor','/utf-8','/GS','/Zl','/WX','/O2','/Ob0','/options:strict','/X','/constexpr:steps4000000')
$includes=@("/I$(Join-Path $stage 'shared')")
$rows=[Collections.Generic.List[object]]::new()
$qualification='HOLD_REVIEW'
$flatHash=''
function Inspect-Coff([string]$obj){
    $b=[IO.File]::ReadAllBytes($obj)
    if($b.Length -lt 20 -or [BitConverter]::ToUInt16($b,0) -ne 0x8664){throw 'Not AMD64 COFF'}
    $n=[BitConverter]::ToUInt16($b,2)
    $at0=20+[BitConverter]::ToUInt16($b,16)
    if(!$n -or $at0+40*$n -gt $b.Length){throw 'Invalid COFF sections'}
    [long]$code=0
    $stream=[IO.MemoryStream]::new()
    try{
        for($j=0;$j -lt $n;$j++){
            $at=$at0+40*$j
            if(([BitConverter]::ToUInt32($b,$at+36)-band 0x20)-eq 0){continue}
            $size=[BitConverter]::ToUInt32($b,$at+16)
            $off=[BitConverter]::ToUInt32($b,$at+20)
            if([long]$off+[long]$size -gt $b.LongLength){throw 'Bad code bounds'}
            $len=[BitConverter]::GetBytes([uint32]$size)
            $stream.Write($len,0,4);$stream.Write($b,[int]$off,[int]$size)
            $code+=$size
        }
        if(!$code){throw 'No executable code'}
        [pscustomobject]@{ObjectBytes=$b.Length;CodeBytes=$code;CodeSHA256=[Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($stream.ToArray()))}
    }finally{$stream.Dispose()}
}
Push-Location $out
try{
    foreach($id in @('NATIVE64_MODULAR','NATIVE64_MONOLITH')){
        $obj=Join-Path $out "$id.obj"
        $status='HOLD_REVIEW';$size=$null;$code=$null;$codeHash='';$digest='';$undefined=''
        try{
            AssertInputs
            if($id -eq 'NATIVE64_MONOLITH'){
                $pp=$common+$includes+@('/P','/EP',"/Fi$flat",$source)
                @($cl)+$pp | Set-Content "$id.preprocess.arguments.txt"
                & $cl @pp 1> "$id.preprocess.stdout" 2> "$id.preprocess.stderr"
                $exit=$LASTEXITCODE
                "$exit" | Set-Content "$id.preprocess.exit.txt"
                if($exit -ne 0 -or !(Test-Path -LiteralPath $flat -PathType Leaf)){throw 'Preprocessing failed'}
                if((Get-Content -LiteralPath $flat -Raw) -match '(?m)^\s*#\s*(include|import|using)\b'){throw 'Residual include/import/using directive'}
                $flatHash=Hash $flat
                $argsNative=$common+@('/c',"/Fo$obj",$flat)
            }else{
                $argsNative=$common+$includes+@('/c','/showIncludes',"/Fo$obj",$source)
            }
            @($cl)+$argsNative | Set-Content "$id.arguments.txt"
            & $cl @argsNative 1> "$id.compile.stdout" 2> "$id.compile.stderr"
            $exit=$LASTEXITCODE
            "$exit" | Set-Content "$id.compile.exit.txt"
            $diagnostics=Get-Content "$id.compile.stdout","$id.compile.stderr" | Out-String
            if($exit -ne 0 -or $diagnostics -match 'D9002|D8043' -or !(Test-Path -LiteralPath $obj -PathType Leaf)){throw 'Compile failed'}
            $w=Inspect-Coff $obj;$size=$w.ObjectBytes;$code=$w.CodeBytes;$codeHash=$w.CodeSHA256;$digest=Hash $obj
            foreach($mode in @('headers','symbols','directives','relocations')){
                & $dump "/$mode" $obj 1> "$id.$mode.txt" 2> "$id.$mode.stderr"
                $exit=$LASTEXITCODE
                "$exit" | Set-Content "$id.$mode.exit.txt"
                if($exit -ne 0){throw "Inspection failed: $mode"}
            }
            $defined=@();$undef=@()
            foreach($line in Get-Content "$id.symbols.txt"){
                $m=[regex]::Match($line,'\b(SECT[0-9A-Fa-f]+|UNDEF)\b.*?\bExternal\b\s*\|\s*(\S+)')
                if(!$m.Success){continue}
                if($m.Groups[1].Value -eq 'UNDEF'){$undef+=$m.Groups[2].Value}else{$defined+=$m.Groups[2].Value}
            }
            foreach($name in $exports){if($name -cnotin $defined){throw "Missing defined export $name"}}
            $undefined=($undef | Sort-Object -Unique -CaseSensitive) -join ';'
            "ObservedNamedUndefined=$undefined" | Set-Content "$id.external-review.txt"
            AssertInputs
            AssertHash $obj $digest
            if($id -eq 'NATIVE64_MONOLITH'){AssertHash $flat $flatHash}
            $status='AMD64_COFF_OBJECT_INSPECTED'
        }catch{
            $_ | Out-String | Set-Content "$id.failure.txt"
            Write-Warning "$id : $($_.Exception.Message)"
        }
        $rows.Add([pscustomobject]@{Candidate=$id;Status=$status;ObjectBytes=$size;CodeBytes=$code;ObjectSHA256=$digest;CodeSHA256=$codeHash;ObservedNamedUndefined=$undefined})
    }
    AssertInputs
    if($rows.Count -eq 2 -and @($rows | Where-Object Status -ne 'AMD64_COFF_OBJECT_INSPECTED').Count -eq 0){$qualification='BOTH_AMD64_COFF_OBJECTS_INSPECTED'}
}catch{
    $_ | Out-String | Set-Content failure.txt
    $qualification='HOLD_REVIEW'
}finally{
    $rows | Export-Csv comparison.csv -NoTypeInformation
    $same=if($qualification -eq 'BOTH_AMD64_COFF_OBJECTS_INSPECTED'){if($rows[0].CodeSHA256 -ceq $rows[1].CodeSHA256){'MATCH'}else{'DIFFERENT_REVIEW'}}else{'NOT_ESTABLISHED'}
    @('Protocol=NUTMEG-TALON-R15',"Qualification=$qualification",
      'ActiveExecutionProfile=MSVC_AMD64','LR32=HISTORICAL_NOT_ATTEMPTED','RTL64=HISTORICAL_NOT_ATTEMPTED',
      'FLOMOTION=XY_FOUR_LIGAND_CANDIDATE','BIOFIZZ_XX=READ_ONLY_PREVIEW_NOT_ACCEPTED',
      'Scope=DECLARED_GRAYSCALE_LATTICE_MAX_16_SQUARE','FiniteIncrement=EXACT_MIXED_TERMS','TemporalAverage=EXPLICIT_PIECEWISE_LINEAR_MODEL_ONLY','SampleAverage=SCOPED_ONLY',
      'Unknown=RESOLVE_NOT_ZERO','MPEGf=EXISTING_BLOCKCHAIN_MAPPING_PRESERVED',
      'MPEGIntegration=NOT_ESTABLISHED','SHRUG=RESOLVED_SAMPLE_COMPARISON_ONLY',
      'OCTANE=ACTION_COUNTS_NOT_MEASURED_SPEED','SourcePins=7_SELECTED','ActiveTranslationInputs=5',
      'Fixtures=COMPILE_TIME_IF_COMPILED','ExpectedExports=4',
      'Monolith=PREPROCESSED_SELECTED_SOURCES_ZERO_INCLUDE_IF_GENERATED',"MonolithSHA256=$flatHash",
      "FramedCodeSHA256Comparison=$same",'RuntimeBenchmark=NOT_EXECUTED',
      'ConstexprSteps=4000000','StackProtection=/GS','ExternalDependencyReview=PENDING',
      'IndependentToolchainClosure=NOT_ESTABLISHED','RuntimeABICLosure=NOT_ESTABLISHED',
      'Linking=NONE','NativeExecution=NONE','Network=NONE','ActualMemoryMapping=NONE',
      'DurableCheckpoint=NONE','N_PLUS_ONE=NOT_ESTABLISHED','AggregateAdmission=NOT_ESTABLISHED',
      'Release=HOLD',"UTC=$([DateTimeOffset]::UtcNow.ToString('o'))") | Set-Content receipt.txt
    Pop-Location
}
$manifest=@(Get-ChildItem -LiteralPath $out -File -Recurse | Sort-Object FullName | ForEach-Object {
    [pscustomobject]@{File=[IO.Path]::GetRelativePath($out,$_.FullName);Bytes=$_.Length;SHA256=(Hash $_.FullName)}
})
$seal=Join-Path $out 'manifest.sha256.csv'
$manifest | Export-Csv $seal -NoTypeInformation
foreach($r in $manifest){
    $p=Join-Path $out $r.File
    AssertHash $p $r.SHA256
    if((Get-Item -LiteralPath $p).Length -ne $r.Bytes){throw 'HOLD: manifest length mismatch'}
}
$rows | Format-Table Candidate,Status,ObjectBytes,CodeBytes | Out-Host
Get-Content (Join-Path $out 'receipt.txt') | Out-Host
Get-FileHash -LiteralPath $seal
Compress-Archive -LiteralPath $out -DestinationPath $zip -CompressionLevel Optimal
Get-FileHash -LiteralPath $zip
