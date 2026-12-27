# SPDX-License-Identifier: 0BSD
# NUTMEG TALON-R06: separate LR32, LRTRL4326 and true RTL64 BE preflight.
param([switch]$AuthorizeExperimentalClang)
$ErrorActionPreference='Stop'
$PSNativeCommandUseErrorActionPreference=$false
if(!$AuthorizeExperimentalClang){throw 'HOLD: explicit TALON experimental compiler authorization required'}
if(!$IsWindows -or $PSVersionTable.PSVersion.Major -lt 7 -or ![BitConverter]::IsLittleEndian){throw 'HOLD: Windows PowerShell 7+ LE host required'}
$repo=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../..')).Path
$base=Join-Path $HOME 'sf05'
$out=Join-Path $base 'NUTMEG-TALON-R06'
$zip=Join-Path $base 'NUTMEG-TALON-R06-EVIDENCE.zip'
if((Test-Path $out) -or (Test-Path $zip)){throw 'HOLD: preserve existing evidence'}
$llvm='C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Tools\Llvm\x64\bin'
$clang=Join-Path $llvm 'clang.exe'
$inspect=Join-Path $llvm 'llvm-readobj.exe'
$toolpins=[ordered]@{}
$toolpins[$clang]='4B0A905D901D2DD9F0FD034C9C4B91AE9E1FD9AB29DC3A29B022B044E8B7BA44'
$toolpins[$inspect]='C1AF4E2F4885F30E58FB9A203D67AF22E0FE34667408B5BDF409B920E005D6C3'
function Hash([string]$p){(Get-FileHash -LiteralPath $p -Algorithm SHA256).Hash}
function AssertHash([string]$p,[string]$h){if((Hash $p) -ine $h){throw "HOLD: Hash mismatch $p"}}
function AssertTools {
    foreach($p in $toolpins.Keys){
        AssertHash $p $toolpins[$p]
        $sig=Get-AuthenticodeSignature -LiteralPath $p
        if($sig.Status -ne 'Valid' -or $sig.SignerCertificate.Thumbprint -ine '587116075365AA15BCD8E4FA9CB31BE372B5DE51'){throw "HOLD: Signature continuity $p"}
    }
}
function Blob([string]$p){
    $b=[IO.File]::ReadAllBytes($p)
    $prefix=[Text.Encoding]::ASCII.GetBytes("blob $($b.Length)"+[char]0)
    [Convert]::ToHexString([Security.Cryptography.SHA1]::HashData([byte[]]($prefix+$b))).ToLowerInvariant()
}
$expected=[ordered]@{
    'labs/MILLETSTONED/NUTMEG_TALON_R06_CORE.cpp'='ee3c82c2d0ec63156678cad0b951c6cccfe2562d'
    'include/NUTMEG_TALON_SAPPHIRE.hpp'='ecd13a56f2ab3e5a6d31ed4e7407eed556e39481'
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
AssertTools
$sources=@(foreach($f in $expected.Keys){
    $p=Join-Path $repo $f
    if((Blob $p) -cne $expected[$f]){throw "HOLD: Source blob mismatch $f"}
    [pscustomobject]@{File=$f;Blob=$expected[$f];SHA256=(Hash $p)}
})
# Decode ELF fields from their declared target endian, not host endian.
function Read-U([byte[]]$b,[long]$at,[int]$n,[bool]$be){
    if($n -notin 2,4,8 -or $at -lt 0 -or $at -gt $b.LongLength-$n){throw 'Invalid ELF field bounds'}
    [uint64]$v=0
    for($i=0;$i -lt $n;$i++){
        $j=if($be){$n-1-$i}else{$i}
        $v=$v -bor ([uint64]$b[$at+$j] -shl (8*$i))
    }
    return $v
}
function Inspect-Elf([byte[]]$b,[int]$class,[int]$data){
    $is64=$class -eq 2
    $be=$data -eq 2
    $eh=if($is64){64}else{52}
    $sh=if($is64){64}else{40}
    if($b.Length -lt $eh -or $b[0] -ne 127 -or $b[1] -ne 69 -or $b[2] -ne 76 -or $b[3] -ne 70 -or
       $b[4] -ne $class -or $b[5] -ne $data -or $b[6] -ne 1){throw 'ELF magic/class/data mismatch'}
    if((Read-U $b 16 2 $be) -ne 1 -or (Read-U $b 18 2 $be) -ne 243 -or (Read-U $b 20 4 $be) -ne 1){throw 'Not RISC-V ET_REL'}
    $headerSize=Read-U $b ($eh-12) 2 $be
    $phnum=Read-U $b ($eh-8) 2 $be
    $shentsize=Read-U $b ($eh-6) 2 $be
    $shnum=Read-U $b ($eh-4) 2 $be
    $strindex=Read-U $b ($eh-2) 2 $be
    $shoff=if($is64){Read-U $b 40 8 $be}else{Read-U $b 32 4 $be}
    $flags=if($is64){Read-U $b 48 4 $be}else{Read-U $b 36 4 $be}
    if($headerSize -ne $eh -or $phnum -ne 0 -or $shentsize -ne $sh -or $shnum -lt 2 -or
       $strindex -eq 0 -or $strindex -ge $shnum -or ($flags -band 6) -ne 0 -or
       $shoff -lt $eh -or $shoff -gt [uint64]$b.Length -or $shnum*$sh -gt ([uint64]$b.Length-$shoff)){
        throw 'Unsupported or invalid ELF header/section table'
    }
    [uint64]$code=0
    for($i=0;$i -lt $shnum;$i++){
        $at=[long]($shoff+$sh*$i)
        $type=Read-U $b ($at+4) 4 $be
        $sf=if($is64){Read-U $b ($at+8) 8 $be}else{Read-U $b ($at+8) 4 $be}
        $offset=if($is64){Read-U $b ($at+24) 8 $be}else{Read-U $b ($at+16) 4 $be}
        $size=if($is64){Read-U $b ($at+32) 8 $be}else{Read-U $b ($at+20) 4 $be}
        if($type -eq 8 -or $type -eq 0){continue} # SHT_NOBITS/NULL
        if($offset -gt [uint64]$b.Length -or $size -gt ([uint64]$b.Length-$offset)){throw 'Section outside file'}
        if($type -eq 1 -and ($sf -band 4)){$code+=$size}
    }
    if(!$code){throw 'No executable PROGBITS'}
    return [pscustomobject]@{Class=$class;Data=$data;Machine=243;Type=1;Flags=$flags;Sections=$shnum;CodeBytes=$code}
}
New-Item -ItemType Directory -Path $out | Out-Null
$sources | Export-Csv (Join-Path $out 'source-ledger.csv')
Get-FileHash -LiteralPath @($clang,$inspect) | Export-Csv (Join-Path $out 'toolchain-ledger.csv')
$cases=@(
    @{ID='LR32';Triple='riscv32-unknown-elf';March='rv32imac';ABI='ilp32';Class=1;Data=1;Encoding='LittleEndian';Define='SWE_NUTMEG_LR32'}
    @{ID='LRTRL4326';Triple='riscv64-unknown-elf';March='rv64imac';ABI='lp64';Class=2;Data=1;Encoding='LittleEndian';Define='SWE_NUTMEG_LRTRL4326'}
    @{ID='RTL64';Triple='riscv64be-unknown-elf';March='rv64imac';ABI='lp64';Class=2;Data=2;Encoding='BigEndian';Define='SWE_NUTMEG_RTL64'}
)
$rows=[Collections.Generic.List[object]]::new()
$qualification='HOLD_REVIEW'
Push-Location $out
try{
    '// Empty translation unit for compiler predefined macro discovery.' | Set-Content -LiteralPath target-probe.cpp
    & $clang --version 1> clang.version.txt 2> clang.version.stderr
    if($LASTEXITCODE -ne 0){throw 'Version query failed'}
    & $inspect --version 1> readobj.version.txt 2> readobj.version.stderr
    if($LASTEXITCODE -ne 0){throw 'Inspector version query failed'}
    & $clang --print-targets 1> targets.txt 2> targets.stderr
    if($LASTEXITCODE -ne 0){throw 'Target enumeration failed'}
    $targetReport=Get-Content targets.txt -Raw
    foreach($c in $cases){
        $id=$c.ID
        $obj=Join-Path $out "$id.o"
        $status='HOLD_REVIEW'; $code=$null; $size=$null; $digest=''; $undefined=''
        try{
            $arch=$c.Triple.Split('-')[0]
            if($targetReport -notmatch ('(?m)^\s*'+[regex]::Escape($arch)+'\s+-')){throw "Target not registered: $arch"}
            AssertTools
            foreach($s in $sources){AssertHash (Join-Path $repo $s.File) $s.SHA256}
            $argsNative=@('--no-default-config',"--target=$($c.Triple)","-march=$($c.March)","-mabi=$($c.ABI)",
                "-D$($c.Define)=1",'-x','c++','-std=c++20','-ffreestanding','-fno-exceptions','-fno-rtti',
                '-fstack-protector-strong','-fno-builtin','-fno-lto','-nostdinc','-nostdinc++',
                '-O2','-Wall','-Wextra','-Werror',
                "-I$(Join-Path $repo 'src')","-I$(Join-Path $repo 'include')","-I$(Join-Path $repo 'shared')",
                '-c',(Join-Path $repo 'labs/MILLETSTONED/NUTMEG_TALON_R06_CORE.cpp'),'-o',$obj)
            @($clang)+$argsNative | Set-Content "$id.arguments.txt"
            $probeArgs=@('--no-default-config',"--target=$($c.Triple)","-march=$($c.March)","-mabi=$($c.ABI)",'-x','c++','-std=c++20','-ffreestanding','-nostdinc','-nostdinc++','-dM','-E',(Join-Path $out 'target-probe.cpp'))
            @($clang)+$probeArgs | Set-Content "$id.preflight.arguments.txt"
            & $clang @probeArgs 1> "$id.macros.txt" 2> "$id.preflight.stderr"
            $probeExit=$LASTEXITCODE
            "$probeExit" | Set-Content "$id.preflight.exit.txt"
            if($probeExit -ne 0){$status='PREFLIGHT_FAILED';throw 'Macro preflight failed'}
            $macros=Get-Content "$id.macros.txt" -Raw
            $width=if($c.Class -eq 1){32}else{64}
            $byteOrder=if($c.Data -eq 1){'(__ORDER_LITTLE_ENDIAN__|1234)'}else{'(__ORDER_BIG_ENDIAN__|4321)'}
            if($macros -notmatch ('(?m)^#define __riscv_xlen\s+'+$width+'\s*$')){$status='PREFLIGHT_WIDTH_MISMATCH';throw 'Compiler width mismatch'}
            if($macros -notmatch ('(?m)^#define __BYTE_ORDER__\s+'+$byteOrder+'\s*$')){$status='PREFLIGHT_ENDIAN_MISMATCH';throw 'Compiler frontend byte order mismatch; object not attempted'}
            & $clang @argsNative 1> "$id.compile.stdout" 2> "$id.compile.stderr"
            $exit=$LASTEXITCODE
            "$exit" | Set-Content "$id.compile.exit.txt"
            if($exit -ne 0 -or !(Test-Path -LiteralPath $obj -PathType Leaf)){throw 'Compile failed'}
            $raw=[IO.File]::ReadAllBytes($obj)
            $header=Inspect-Elf $raw $c.Class $c.Data
            $code=$header.CodeBytes; $size=$raw.Length; $digest=Hash $obj
            $header | ConvertTo-Json -Depth 9 -WarningAction Stop | Set-Content "$id.header.json"
            & $inspect --file-headers --sections --symbols --relocations $obj 1> "$id.readobj.txt" 2> "$id.readobj.stderr"
            $exit=$LASTEXITCODE
            "$exit" | Set-Content "$id.inspect.exit.txt"
            if($exit -ne 0){throw 'Inspector failed'}
            $report=Get-Content "$id.readobj.txt" -Raw
            if($report -notmatch 'EM_RISCV' -or $report -notmatch 'Relocatable' -or
               $report -notmatch ('DataEncoding:\s+'+$c.Encoding)){throw 'Inspector did not corroborate ELF'}
            $blocks=[regex]::Matches($report,'(?ms)^\s*Symbol\s*\{(.*?)^\s*\}')
            $namedUndefined=[Collections.Generic.List[string]]::new()
            $defined=[Collections.Generic.List[string]]::new()
            foreach($block in $blocks){
                $s=$block.Groups[1].Value
                $m=[regex]::Match($s,'(?m)^\s*Name:\s*(.*?)\s+\(0x?[0-9A-Fa-f]+\)\s*$')
                if(!$m.Success){$m=[regex]::Match($s,'(?m)^\s*Name:\s*(.*?)\s+\([0-9]+\)\s*$')}
                if(!$m.Success){continue}
                $name=$m.Groups[1].Value.Trim()
                if($s -match '(?m)^\s*Section:\s+Undefined\b'){if($name){$namedUndefined.Add($name)}}
                elseif($s -match '(?m)^\s*Binding:\s+Global\b' -and $s -match '(?m)^\s*Type:\s+Function\b'){$defined.Add($name)}
            }
            foreach($name in @('nutmeg_transform','nutmeg_observe','nutmeg_flywheel','nutmeg_shortestpi','nutmeg_wsxs_chorus','nutmeg_lrtrl4326','nutmeg_anena_step','nutmeg_talon','nutmeg_talon_checkpoint','nutmeg_talon_verify','nutmeg_talon32_head','nutmeg_talon32','nutmeg_talon32_checkpoint','nutmeg_talon32_verify','nutmeg_alpine_head','nutmeg_alpine_maestro','nutmeg_sapphire_bus','nutmeg_alpine_gate','nutmeg_prism_step','nutmeg_sapphire_prove')){
                if($name -cnotin $defined){throw "Missing defined global function $name"}
            }
            $undefined=($namedUndefined | Sort-Object -Unique -CaseSensitive) -join ';'
            "ObservedNamedUndefined=$undefined" | Set-Content "$id.external-review.txt"
            AssertHash $obj $digest
            AssertTools
            foreach($s in $sources){AssertHash (Join-Path $repo $s.File) $s.SHA256}
            $status='ELF_OBJECT_INSPECTED'
        }catch{
            $_ | Out-String | Set-Content "$id.failure.txt"
            Write-Warning "$id : $($_.Exception.Message)"
        }
        $rows.Add([pscustomobject]@{Candidate=$id;Status=$status;Target=$c.Triple;Class=$c.Class;Data=$c.Data;
            ObjectBytes=$size;CodeBytes=$code;ObjectSHA256=$digest;ObservedNamedUndefined=$undefined})
    }
    AssertTools
    foreach($s in $sources){AssertHash (Join-Path $repo $s.File) $s.SHA256}
    if($rows.Count -eq 3 -and @($rows | Where-Object Status -ne 'ELF_OBJECT_INSPECTED').Count -eq 0){
        $qualification='THREE_ELF_OBJECTS_INSPECTED'
    }elseif(@($rows | Where-Object { $_.Candidate -in 'LR32','LRTRL4326' -and $_.Status -eq 'ELF_OBJECT_INSPECTED' }).Count -eq 2){
        $qualification='LR32_LRTRL4326_INSPECTED_RTL64_HOLD'
    }
}catch{
    $_ | Out-String | Set-Content failure.txt
    Write-Warning $_.Exception.Message
}finally{
    $rows | Export-Csv comparison.csv
    @('Protocol=NUTMEG-TALON-R06',"Qualification=$qualification",
      'LR32=RV32IMAC;ILP32;ELF32;LE','LRTRL4326=RV64IMAC;LP64;ELF64;LE;BE64_WIRE_ONLY','RTL64=RV64IMAC;LP64;ELF64;BE_EXPERIMENTAL',
      'TrueRTL64=SEPARATE_REQUIRED_PROFILE','FrontendEndianPreflight=RECORDED_PER_PROFILE',
      'CHORUS=COMPILE_TIME_FIXTURES_IF_COMPILED','FOOTBALL_LOOPBACK=COMPILE_TIME_FIXTURES_IF_COMPILED',
      'CommonCore=LRTRL4326','SymbolicCopilot=anena','HEAD_KERNEL_MAESTRO=COMPILE_TIME_FIXTURES_IF_COMPILED',
      'Scheduler=CALLER_DRIVEN_ONE_TICK','DurableCheckpoint=NONE','TALON=32_BYTE_BASE_STATE','BUS=SAPPHIRE_LE32_LIMB_PAIRS','GATES=ALPINE_BE64','PRISM=FIVE_GATES','LACE=WORD_LOCAL_BUTTERFLY','WIRE_VERSION=4','LEGACY_ENDPOINTS=R03_ONLY','APPLICATION_OFFSET_EXTENSION=16_BYTES','LEGACY_TALON_R01=64_BYTES','BASE_ONLY_TICK=NO_APPLICATION_WITNESS','MEMORYGON=REFERENCE_GEOMETRY_CUSTODY_CODEC','N_PLUS_ONE=READINESS_MODEL_ONLY','SAPPHIRE=LE32_LOGICAL_OFFSET','ALPINE=BE64_LOGICAL_COORDINATE',
      'DualAddressReservation=MODEL_ONLY','ActualMemoryMapping=NONE','LiveMigration=NOT_ESTABLISHED',
      'ELF_R03_BASELINE=UNCHANGED','RUNTIME_ABI_CLOSURE=NOT_ESTABLISHED',
      'SourcePins=22_SELECTED','SAPPHIRE=COMPLETE_32_POSITION_ORIENTATION_WITNESS','TOPAZ=PARTIAL_WITNESS_HOLD','SAPPHIRE_PROOF=COMPILE_TIME_FIXTURES_IF_COMPILED','R04_REPAIR=QUALIFIED_DECODE_AND_LOOP_EXIT_LAYOUT','StackProtection=-fstack-protector-strong',
      'ExternalDependencyReview=PENDING','IndependentToolchainClosure=NOT_ESTABLISHED',
      'Linking=NONE','NativeExecution=NONE','Network=NONE','AggregateAdmission=NOT_ESTABLISHED',
      'Release=HOLD',"UTC=$([DateTimeOffset]::UtcNow.ToString('o'))") | Set-Content receipt.txt
    Pop-Location
}
$manifest=@(Get-ChildItem -LiteralPath $out -File | Sort-Object Name | ForEach-Object {
    [pscustomobject]@{File=$_.Name;Bytes=$_.Length;SHA256=(Hash $_.FullName)}
})
$seal=Join-Path $out 'manifest.sha256.csv'
$manifest | Export-Csv $seal
foreach($r in $manifest){$p=Join-Path $out $r.File; AssertHash $p $r.SHA256; if((Get-Item -LiteralPath $p).Length -ne $r.Bytes){throw 'HOLD: manifest length mismatch'}}
$rows | Format-Table Candidate,Status,ObjectBytes,CodeBytes
Get-Content (Join-Path $out 'receipt.txt')
Get-FileHash -LiteralPath $seal
Compress-Archive -LiteralPath $out -DestinationPath $zip -CompressionLevel Optimal
Get-FileHash -LiteralPath $zip
