# SPDX-License-Identifier: 0BSD
# TALON R07: isolated native AMD64 MSVC, modular + zero-include translation unit.
param([switch]$AuthorizeNative64)
$ErrorActionPreference='Stop'
$PSNativeCommandUseErrorActionPreference=$false
if(!$AuthorizeNative64){throw 'HOLD: explicit R07 authorization required'}
if(!$IsWindows -or $PSVersionTable.PSVersion.Major -lt 7 -or ![BitConverter]::IsLittleEndian -or ![Environment]::Is64BitProcess){throw 'HOLD: Windows x64 PowerShell 7+ required'}
if([System.Runtime.InteropServices.RuntimeInformation]::ProcessArchitecture.ToString() -ne 'X64'){throw 'HOLD: x64 process required'}
foreach($name in @('CL','_CL_','LINK','_LINK_')){if([Environment]::GetEnvironmentVariable($name)){throw "HOLD: override $name"}}
$repo=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../..')).Path
$out=Join-Path $HOME 'sf05/NUTMEG-TALON-R07'
$zip=Join-Path $HOME 'sf05/NUTMEG-TALON-R07-EVIDENCE.zip'
if((Test-Path -LiteralPath $out) -or (Test-Path -LiteralPath $zip)){throw 'HOLD: preserve existing R07 evidence'}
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
    'include/NUTMEG_TALON162.hpp'='f3478330ed501c25f659475fac9095edea1926c2'
    'labs/MILLETSTONED/NUTMEG_TALON_R07_CORE.cpp'='2eea24120e241a1e1d14c0b9c5b50063568a96d6'
    'include/NUTMEG_TALON_SAPPHIRE.hpp'='437401745e5937649d4ebe11cfc815b3ec6e7aad'
    'include/NUTMEG_TALON_PRISM.hpp'='bebdbedbf252c233e7c15165615e8ba34377101c'
    'include/NUTMEG_TALON_LACE.hpp'='9e9811057e82d6c0585154f3fbbb49c54c0a79c9'
    'include/NUTMEG_TALON_ALPINE.hpp'='bcdf318e422ae4a2c9137df9a4be9b3fce569373'
    'include/NUTMEG_TALON32.hpp'='73372276dd9469364146dab23c755fab037c79ec'
    'include/NUTMEG_TALON.hpp'='3b26f0da7f12b310b87a18c0e40ba4315db12481'
    'shared/GLONASS_MEMORYGON_ORIGIN.hpp'='ae2b33a9fd5b0123efc791d2b6237a35741e8c8d'
    'shared/GLONASS_MEMORYGON_FOUNDATION.hpp'='ae574465a2f0697cd39669617122d35123088d6c'
    'shared/GLONASS_MEMORYGON_BIND.hpp'='01f7de44b305c18e2f363413334412e2c27924c0'
    'shared/GLONASS_MEMORYGON_PENTAGONSTAR.hpp'='6790725e1223d91d5ad63624834419ee969c452e'
    'shared/GLONASS_MEMORYGON_SEAL_CUSTODY.hpp'='45a85b9e1ed607c48f94e36b16167d5c1f1a0edf'
    'shared/GLONASS_MEMORYGON_TETRIS.hpp'='fd3344de4bcc760e65798ff374992bfa4b9cda0f'
    'shared/GLONASS_MEMORYGON_CORE_DDR.hpp'='cb7d894aa008a6de9db266920b8408019172db4e'
    'shared/GLONASS_MEMORYGON_SPARSE.hpp'='17ea63390c97c06950b12ebc8971534f518ec035'
    'include/NUTMEG_ANENA.hpp'='584f52946a2664728d29436802eb624f63c88291'
    'include/NUTMEG_LRTRL4326.hpp'='9468b5f6dfae22df9422b21220e5d07cd2c7f0a0'
    'include/NUTMEG_WSXS.hpp'='f3524b036d3f2a3197e86274d318da2bd92e9d70'
    'src/main.hpp'='86a91a3fbdf8337ec8648680dc2dbb5ce205f61a'
    'src/main.h'='0afde58e73cadb581223992656d99e27e3a1715d'
    'include/pxor_memory.hpp'='dc5a870565daa11f85f45e43d761a25aaf39ec19'
    'shared/GLONASS_J3W5LA.hpp'='7d5aaddfce7c36ef5d9226e969a04793241aba9d'
}
$exports=@('nutmeg_transform','nutmeg_observe','nutmeg_flywheel','nutmeg_shortestpi','nutmeg_wsxs_chorus','nutmeg_lrtrl4326','nutmeg_anena_step','nutmeg_talon','nutmeg_talon_checkpoint','nutmeg_talon_verify','nutmeg_talon32_head','nutmeg_talon32','nutmeg_talon32_checkpoint','nutmeg_talon32_verify','nutmeg_alpine_head','nutmeg_alpine_maestro','nutmeg_sapphire_bus','nutmeg_alpine_gate','nutmeg_prism_step','nutmeg_sapphire_prove','nutmeg_sapphire162_encode','nutmeg_sapphire162_prove','nutmeg_sapphire162_step')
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
$source=Join-Path $stage 'labs/MILLETSTONED/NUTMEG_TALON_R07_CORE.cpp'
$flat=Join-Path $out 'TALON162_MONOLITH.cpp'
$common=@('/nologo','/TP','/std:c++20','/Zc:__cplusplus','/Zc:preprocessor','/utf-8','/GS','/Zl','/WX','/O2','/Ob0','/options:strict','/X','/constexpr:steps4000000')
$includes=@("/I$(Join-Path $stage 'src')","/I$(Join-Path $stage 'include')","/I$(Join-Path $stage 'shared')")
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
    @('Protocol=NUTMEG-TALON-R07',"Qualification=$qualification",
      'ActiveExecutionProfile=MSVC_AMD64','LR32=HISTORICAL_NOT_ATTEMPTED','RTL64=HISTORICAL_NOT_ATTEMPTED',
      'TALON=32_BYTE_BASE_STATE','SAPPHIRE_BUS=162_BYTES','FRAME_VERSION=7','LANES=5x32_BYTES_PLUS_2_OCTETS',
      'LANE0=CANONICAL_LE64','LANES1_TO_4=FIVE_TAP_XOR_CHECKS','GATES=ALPINE_BE64','PRISM=FIVE_GATES',
      'SAPPHIRE=COMPLETE_162_BYTE_WITNESS','TOPAZ=PARTIAL_HOLD','Fixtures=COMPILE_TIME_IF_COMPILED',
      'R06_FIXTURES=PARTITIONED_NOT_REMOVED','CorruptionCases162=1296_AUTHORED',
      'Native64API=U64_STATUS_BUDGET_PERMIT','ApplicationWitness=NONE_BASE_ONLY',
      'Monolith=PREPROCESSED_SELECTED_SOURCES_ZERO_INCLUDE_IF_GENERATED',"MonolithSHA256=$flatHash",
      "FramedCodeSHA256Comparison=$same",'SourcePins=23_SELECTED','ExpectedExports=23',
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
