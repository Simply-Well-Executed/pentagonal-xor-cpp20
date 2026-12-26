# SPDX-License-Identifier: 0BSD
# TALON R12: isolated native AMD64 MSVC, modular + zero-include translation unit.
param([switch]$AuthorizeNative64)
$ErrorActionPreference='Stop'
$PSNativeCommandUseErrorActionPreference=$false
if(!$AuthorizeNative64){throw 'HOLD: explicit R12 authorization required'}
if(!$IsWindows -or $PSVersionTable.PSVersion.Major -lt 7 -or ![BitConverter]::IsLittleEndian -or ![Environment]::Is64BitProcess){throw 'HOLD: Windows x64 PowerShell 7+ required'}
if([System.Runtime.InteropServices.RuntimeInformation]::ProcessArchitecture.ToString() -ne 'X64'){throw 'HOLD: x64 process required'}
foreach($name in @('CL','_CL_','LINK','_LINK_')){if([Environment]::GetEnvironmentVariable($name)){throw "HOLD: override $name"}}
$repo=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../..')).Path
$out=Join-Path $HOME 'sf05/NUTMEG-TALON-R12'
$zip=Join-Path $HOME 'sf05/NUTMEG-TALON-R12-EVIDENCE.zip'
if((Test-Path -LiteralPath $out) -or (Test-Path -LiteralPath $zip)){throw 'HOLD: preserve existing R12 evidence'}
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
    'shared/BIOFIZZ_KITCHEN_PHY_R01.hpp'='5900655207fe9cc9e80ce71a2be49f7c5e1e9f17'
    'labs/MILLETSTONED/NUTMEG_TALON_R12_CORE.cpp'='9f8938170872e774cbd7a771efe0d271dd31026c'
    'shared/GLONASS_COOKING11_KITCHEN.hpp'='22df651194e105067b93da9d1ea9ba394ba5956e'
    'shared/GLONASS_COOKING11_LONGAS.hpp'='6a702cffc4689af28d9929d78bf7944ec73f59ab'
    'shared/GLONASS_COOKING11_MEMORY.hpp'='5c55e2296d60c5899fd7196353befd98782ee209'
    'shared/GLONASS_COOKING11_LASAGNA.hpp'='f79ae4111b1cac4af01ecea865f06398ddfac875'
    'shared/BIOFIZZ_CROWN_R02.hpp'='abd8793fd89c4830537abafbb869c36b0cec2500'
    'docs/PHYSICS_LAB/COREAO.hpp'='0967bbf693f5407e85190663f556c702777b8d9f'
    'docs/PHYSICS_LAB/COOKBOOK_QUALIFIED_ROUTES.hpp'='ed7197bd0dbc58f00c31151a3bf8bbf497f1eb01'
    'docs/FEDRESERVEWIFIHOTSPOT/ECONOMIC_INPUT.hpp'='1c5b13a82f7bba2f2a13df6cc051c714ad1af8fd'
    'docs/DEATHNEVERDIES/KINGCHARLES/KINGCHARLES.hpp'='b7235e23bb8a7192cf11a8600f631706c28a2eee'
    'docs/DEATHNEVERDIES/KINGCHARLES/REMBAI/REMBAI.hpp'='3f44b2e26dc90ddda99c65109f846563a7e40995'
    'shared/GLONASS_MEMORYGON_SPARSE.hpp'='17ea63390c97c06950b12ebc8971534f518ec035'
    'shared/GLONASS_MEMORYGON_CORE_DDR.hpp'='cb7d894aa008a6de9db266920b8408019172db4e'
    'shared/GLONASS_J3W5LA.hpp'='7d5aaddfce7c36ef5d9226e969a04793241aba9d'
    'docs/PHYSICS_LAB/LIKEGETSLIKE.hpp'='04d14856a1d10b6098c0a283ae1637c4707107a8'
    'docs/PHYSICS_LAB/BIGBANG_MODEL_MODEL.hpp'='6a5a0c780c72b514f9b15c2213bc07b4e7b148fa'
    'docs/FEDRESERVEWIFIHOTSPOT/MODEL_MODEL.hpp'='bd5a9da6b17663b1d2542fb73220b7a09fad15b9'
    'docs/FEDRESERVEWIFIHOTSPOT/BETABEE.hpp'='047c8cb5e4ab0609d981c15ea0f3240434dda555'
}
$exports=@('nutmeg_kitchen_symbol','nutmeg_kitchen_receive','nutmeg_kitchen_inspect')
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
$source=Join-Path $stage 'labs/MILLETSTONED/NUTMEG_TALON_R12_CORE.cpp'
$flat=Join-Path $out 'BIOFIZZ_KITCHEN_MONOLITH.cpp'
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
    @('Protocol=NUTMEG-TALON-R12',"Qualification=$qualification",
      'ActiveExecutionProfile=MSVC_AMD64','LR32=HISTORICAL_NOT_ATTEMPTED','RTL64=HISTORICAL_NOT_ATTEMPTED',
      'L1=COOKING11_KITCHEN_LOGICAL_PHY','L2=SPERM60','Symbols=480_MSB_FIRST',
      'KitchenRecipe=ORIGINAL_COOKING11_COOK','LogicalSymbolStorage=CALLER_SUPPLIED',
      'PhysicalSignal=NOT_ESTABLISHED','EntireKitchenClosure=NOT_ESTABLISHED',
      'Fixtures=COMPILE_TIME_IF_COMPILED','WireProtocolConformance=NOT_ESTABLISHED',
      'Monolith=PREPROCESSED_SELECTED_SOURCES_ZERO_INCLUDE_IF_GENERATED',"MonolithSHA256=$flatHash",
      "FramedCodeSHA256Comparison=$same",'SourcePins=19_SELECTED','ExpectedExports=3',
      'RuntimeBenchmark=NOT_EXECUTED','PhysicalFaultDomains=NOT_ESTABLISHED',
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
