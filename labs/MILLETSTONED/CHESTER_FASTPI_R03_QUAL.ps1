# SPDX-License-Identifier: 0BSD
# CHESTER-FASTPI-R03: object-only qualification; no executable link or launch.
& {
    $ErrorActionPreference='Stop'
    $PSNativeCommandUseErrorActionPreference=$false
    $repo=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../..')).Path
    $base=Join-Path $HOME 'sf05'
    $out=Join-Path $base 'CHESTER-FASTPI-R03'
    $zip=Join-Path $base 'CHESTER-FASTPI-R03-EVIDENCE.zip'
    if ((Test-Path $out) -or (Test-Path $zip)) { throw 'HOLD: Preserve existing experiment.' }
    foreach ($name in @('CL','_CL_','LINK','_LINK_')) {
        if ([Environment]::GetEnvironmentVariable($name)) { throw "HOLD: Override $name" }
    }
    function Hash([string]$p) { (Get-FileHash -LiteralPath $p -Algorithm SHA256).Hash }
    function AssertHash([string]$p,[string]$expected) {
        if ((Hash $p) -ine $expected) { throw "HOLD: Hash mismatch: $p" }
    }
    function GitBlob([string]$p) {
        $bytes=[IO.File]::ReadAllBytes($p)
        $prefix=[Text.Encoding]::ASCII.GetBytes("blob $($bytes.Length)"+[char]0)
        [Convert]::ToHexString([Security.Cryptography.SHA1]::HashData([byte[]]($prefix+$bytes))).ToLowerInvariant()
    }
    $cl=(Get-Command cl.exe -CommandType Application | Select-Object -First 1).Source
    $dump=(Get-Command dumpbin.exe -CommandType Application | Select-Object -First 1).Source
    $link=(Get-Command link.exe -CommandType Application | Select-Object -First 1).Source
    $toolchain=[ordered]@{
        $cl='D8C46A127D398EBA987CAECDA686EC54F8563774535D364A784AAFFAC7DAADEE'
        $dump='91FB8A48A31959B2E27A605615FE20A1FAC1293A43D2AA5385A190E02363B4DA'
        $link='5AAF9365FABD86EB2A7F3FCCD85C835E1453C462A93D44270058BA583414C276'
    }
    $expected=[ordered]@{
        'src/main.h'='befe8583aac16b0d17072e10c639f79cba6bda15'
        'src/main.hpp'='0bd66efbb512f0d933fe54e1b90ed60a5d678129'
        'src/main.cpp'='70405586f3d3ad9a2bb73c4e4628f6520af975ef'
        'src/main.c'='0c7bff8234273be8aae6bb29f4ad45cf32c0c758'
        'shared/GLONASS_J3W5LA.hpp'='7d5aaddfce7c36ef5d9226e969a04793241aba9d'
        'include/pxor_coreao_r01.hpp'='046b4e73bbfc7c1ceee9aa0992bee884cd310505'
        'include/pentagonal_xor.hpp'='e6fcd8ed938a1260b962b964350c19b0b803b654'
        'include/pxor_memory.hpp'='dc5a870565daa11f85f45e43d761a25aaf39ec19'
        'shared/WATCHGUARD.hpp'='86dba36533f1aa28efd3993c3228002de64e720d'
    }
    $sources=@(foreach($f in $expected.Keys) {
        $p=Join-Path $repo $f
        if ((GitBlob $p) -cne $expected[$f]) { throw "HOLD: Source blob mismatch: $f" }
        [pscustomobject]@{File=$f;Blob=$expected[$f];SHA256=(Hash $p)}
    })
    foreach($p in $toolchain.Keys){ AssertHash $p $toolchain[$p] }
    New-Item -ItemType Directory -Path $out | Out-Null
    $sources | Export-Csv (Join-Path $out 'source-ledger.csv')
    Get-FileHash -LiteralPath @($cl,$dump,$link) | Export-Csv (Join-Path $out 'toolchain-ledger.csv')
    $common=@('/nologo','/c','/TP','/std:c++20','/Zc:__cplusplus','/GS','/Zl','/WX',
              '/O2','/Ob0','/options:strict','/showIncludes',
              "/I$(Join-Path $repo 'include')","/I$(Join-Path $repo 'shared')","/I$(Join-Path $repo 'src')")
    $main=Join-Path $repo 'src/main.cpp'
    $kernel=Join-Path $out 'FASTPI_KERNEL.cpp'
    $shortest=Join-Path $out 'SHORTESTPI_PACKED.cpp'
    $wheel=Join-Path $out 'FLYWHEEL.cpp'
    @'
// SPDX-License-Identifier: 0BSD
#include "main.h"
extern "C" pxor::u64 ChesterFastpi(pxor::u8* p, pxor::usize n, bool* valid) noexcept {
    if ((!p && n) || !valid) return 0;
    pxor::chester::fastpi::transform(p,n);
    const auto r=pxor::chester::fastpi::r03::observe(p,n,0x5A);
    *valid=r.valid;
    return r.witness;
}
'@ | Set-Content -LiteralPath $kernel -Encoding utf8
    @'
// SPDX-License-Identifier: 0BSD
#include "main.hpp"
extern "C" unsigned ChesterShortestpi(unsigned packed) noexcept {
    using namespace pxor::chester::shortestpi;
    return static_cast<unsigned>(sigmasigmasigmasigmasigma(packed));
}
'@ | Set-Content -LiteralPath $shortest -Encoding utf8
    @'
// SPDX-License-Identifier: 0BSD
#include "main.h"
extern "C" unsigned ChesterFlywheel(unsigned packed,unsigned spindle,unsigned candidate) noexcept {
    using namespace pxor::chester::flywheel;
    if(candidate>2u) return invalid;
    return move(packed,spindle,static_cast<Digit>(candidate));
}
'@ | Set-Content -LiteralPath $wheel -Encoding utf8
    $fast=@('/DSWE_CHESTER_FASTPI_ONLY=1')
    $r03=$fast+@('/DSWE_CHESTER_R03=1')
    $cases=@(
        @{ID='R02_CONTROL';Source=$main;Object='R02_CONTROL.obj';Flags=$fast}
        @{ID='R03_MAIN';Source=$main;Object='main.o';Flags=$r03}
        @{ID='C_ENTRY';Source=(Join-Path $repo 'src/main.c');Object='C_ENTRY.obj';Flags=$r03}
        @{ID='FASTPI_KERNEL';Source=$kernel;Object='FASTPI_KERNEL.obj';Flags=@()}
        @{ID='SHORTESTPI_PACKED';Source=$shortest;Object='SHORTESTPI_PACKED.obj';Flags=@()}
        @{ID='FLYWHEEL';Source=$wheel;Object='FLYWHEEL.obj';Flags=@()}
    )
    $retained=@('__imp_GetStdHandle','__imp_WriteFile','__imp_VirtualAlloc','__imp_VirtualFree')
    $rows=[Collections.Generic.List[object]]::new()
    $symbols=[Collections.Generic.List[object]]::new()
    $qualification='HOLD_REVIEW'
    Push-Location $out
    try {
        foreach($case in $cases) {
            $id=$case.ID
            $obj=$case.Object
            $argsNative=$common+$case.Flags+@("/Fo$obj",$case.Source)
            @($cl)+$argsNative | Set-Content "$id.arguments.txt"
            $status='FAILED'; $exit=$null; $ticks=$null; $objBytes=$null
            $codeBytes=$null; $codeHash=''; $objectHash=''; $imports=@()
            try {
                foreach($p in $toolchain.Keys){ AssertHash $p $toolchain[$p] }
                foreach($s in $sources){ AssertHash (Join-Path $repo $s.File) $s.SHA256 }
                $watch=[Diagnostics.Stopwatch]::StartNew()
                try {
                    & $cl @argsNative 1> "$id.compile.stdout" 2> "$id.compile.stderr"
                    $exit=$LASTEXITCODE
                } finally { $watch.Stop(); $ticks=$watch.ElapsedTicks }
                "$exit" | Set-Content "$id.compile.exit.txt"
                $diagnostics=Get-Content "$id.compile.stdout","$id.compile.stderr" | Out-String
                if($exit -ne 0 -or $diagnostics -match 'D9002|D8043' -or !(Test-Path $obj -PathType Leaf)){
                    throw 'Compile rejected; inspect logs.'
                }
                $objectHash=Hash $obj
                $raw=[IO.File]::ReadAllBytes((Join-Path $out $obj))
                $objBytes=$raw.Length
                if($raw.Length -lt 20 -or [BitConverter]::ToUInt16($raw,0) -ne 0x8664){throw 'Not AMD64 COFF'}
                $n=[BitConverter]::ToUInt16($raw,2)
                $start=20+[BitConverter]::ToUInt16($raw,16)
                if($start+$n*40 -gt $raw.Length){throw 'Truncated section table'}
                $stream=[IO.MemoryStream]::new(); [long]$codeBytes=0
                try {
                    for($i=0;$i -lt $n;$i++){
                        $at=$start+$i*40
                        if(([BitConverter]::ToUInt32($raw,$at+36)-band 0x20)-eq 0){continue}
                        $size=[BitConverter]::ToUInt32($raw,$at+16)
                        $ptr=[BitConverter]::ToUInt32($raw,$at+20)
                        if([long]$ptr+[long]$size -gt $raw.LongLength){throw 'Bad code bounds'}
                        $length=[BitConverter]::GetBytes([uint32]$size)
                        $stream.Write($length,0,4); $stream.Write($raw,[int]$ptr,[int]$size)
                        $codeBytes+=$size
                    }
                    if(!$codeBytes){throw 'No code payload'}
                    $codeHash=[Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($stream.ToArray()))
                } finally {$stream.Dispose()}
                foreach($mode in @('headers','symbols','directives','relocations','disasm')){
                    & $dump "/$mode" $obj 1> "$id.$mode.txt" 2> "$id.$mode.stderr"
                    $inspectExit=$LASTEXITCODE
                    "$inspectExit" | Set-Content "$id.$mode.exit.txt"
                    if($inspectExit -ne 0){throw "Inspection failed: $mode"}
                }
                foreach($line in Get-Content "$id.symbols.txt"){
                    $m=[regex]::Match($line,'\bUNDEF\b.*?\bExternal\b\s*\|\s*(\S+)')
                    if($m.Success){
                        $sym=$m.Groups[1].Value
                        $symbols.Add([pscustomobject]@{Candidate=$id;Symbol=$sym})
                        if($sym.StartsWith('__imp_',[StringComparison]::Ordinal)){ $imports+= $sym }
                    }
                }
                $imports=@($imports | Sort-Object -Unique -CaseSensitive)
                $want=@(if($id -in 'R02_CONTROL','R03_MAIN','C_ENTRY'){$retained})
                $delta=@(
                    foreach($name in $want){if($name -cnotin $imports){"MISSING $name"}}
                    foreach($name in $imports){if($name -cnotin $want){"EXTRA $name"}}
                )
                $delta | Out-String | Set-Content "$id.import-delta.txt"
                $status=if($delta.Count -eq 0){'EXPECTED_IMPORT_SET'}else{'IMPORT_DELTA_REVIEW'}
            } catch {
                $_ | Out-String | Set-Content "$id.failure.txt"
                Write-Host "$id | $($_.Exception.Message)"
            }
            $rows.Add([pscustomobject]@{Candidate=$id;Status=$status;Exit=$exit;CompileTicks=$ticks;
                Frequency=[Diagnostics.Stopwatch]::Frequency;ObjectFile=$obj;ObjectBytes=$objBytes;CodeBytes=$codeBytes;
                ObjectSHA256=$objectHash;CodeSHA256=$codeHash;DistinctImports=$imports.Count;
                Imports=($imports -join ';')})
        }
        foreach($p in $toolchain.Keys){AssertHash $p $toolchain[$p]}
        foreach($s in $sources){AssertHash (Join-Path $repo $s.File) $s.SHA256}
        if($rows.Count -eq 6 -and @($rows | Where-Object Status -ne 'EXPECTED_IMPORT_SET').Count -eq 0){
            $qualification='EXPECTED_OBJECT_IMPORT_SETS'
        }
    } catch {
        $_ | Out-String | Set-Content failure.txt
        $qualification='HOLD_REVIEW'
    } finally {
        $rows | Export-Csv comparison.csv
        $symbols | Export-Csv external-census.csv
        $externalSummary=@(foreach($row in $rows){
            $names=@($symbols | Where-Object Candidate -eq $row.Candidate | Select-Object -ExpandProperty Symbol | Sort-Object -Unique -CaseSensitive)
            [pscustomobject]@{Candidate=$row.Candidate;InspectionComplete=($row.Status -in 'EXPECTED_IMPORT_SET','IMPORT_DELTA_REVIEW');DistinctExternalNames=$names.Count;Names=($names -join ';')}
        })
        $externalSummary | Export-Csv external-summary.csv
        @('Protocol=CHESTER-FASTPI-R03',"Qualification=$qualification",
          'SourceBlobsVerified=9','Configurations=6','SHORTESTPI=PACKED_ICHOR5_FIXTURES','MainObject=main.o (AMD64 COFF, not ELF)','RuntimeSamples=0','FullRepositoryAttestation=NOT_ESTABLISHED',
          'IndependentToolchainTrust=NOT_ESTABLISHED','StackProtection=/GS',
          'Linking=NONE','NativeExecution=NONE','AggregateAdmission=NOT_ESTABLISHED',
          'RuntimeRanking=NOT_ESTABLISHED','Release=HOLD',
          "UTC=$([DateTimeOffset]::UtcNow.ToString('o'))") | Set-Content receipt.txt
        Pop-Location
    }
    $files=@(Get-ChildItem -LiteralPath $out -File | Sort-Object Name)
    $manifest=@(foreach($f in $files){[pscustomobject]@{File=$f.Name;Bytes=$f.Length;SHA256=(Hash $f.FullName)}})
    $seal=Join-Path $out 'manifest.sha256.csv'
    $manifest | Export-Csv $seal
    foreach($r in $manifest){
        $p=Join-Path $out $r.File
        AssertHash $p $r.SHA256
        if((Get-Item -LiteralPath $p).Length -ne $r.Bytes){throw 'HOLD: custody size mismatch'}
    }
    $rows | Format-Table Candidate,Status,ObjectFile,CodeBytes,DistinctImports | Out-Host
    Get-Content (Join-Path $out 'receipt.txt')
    Get-FileHash -LiteralPath $seal
    Compress-Archive -LiteralPath $out -DestinationPath $zip -CompressionLevel Optimal
    Get-FileHash -LiteralPath $zip
}
