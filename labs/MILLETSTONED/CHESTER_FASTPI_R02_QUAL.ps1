# SPDX-License-Identifier: 0BSD
# CHESTER-FASTPI-R02: object-only qualification; no executable link or launch.
& {
    $ErrorActionPreference='Stop'
    $PSNativeCommandUseErrorActionPreference=$false
    $repo=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../..')).Path
    $base=Join-Path $HOME 'sf05'
    $out=Join-Path $base 'CHESTER-FASTPI-R02'
    $zip=Join-Path $base 'CHESTER-FASTPI-R02-EVIDENCE.zip'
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
        'src/main.h'='4e0809070be1d5515d57d3598bc7d0ab7b549c3e'
        'src/main.hpp'='08235e1c582a15cab55d5a4026525ffa39eca7dd'
        'src/main.cpp'='93997a1e0afebf5cc42c2a8a8ec4f726a52df8ad'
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
    $shortest=Join-Path $out 'SHORTESTPI.cpp'
    @'
// SPDX-License-Identifier: 0BSD
#include "main.h"
extern "C" pxor::u64 ChesterFastpi(pxor::u8* p, pxor::usize n, bool* valid) noexcept {
    if ((!p && n) || !valid) return 0;
    pxor::chester::fastpi::transform(p,n);
    const auto r=pxor::chester::fastpi::observe(p,n,0x5A);
    *valid=r.valid;
    return r.witness;
}
'@ | Set-Content -LiteralPath $kernel -Encoding utf8
    @'
// SPDX-License-Identifier: 0BSD
#include "main.hpp"
extern "C" unsigned ChesterShortestpi(const unsigned char* state) noexcept {
    using namespace pxor::chester::shortestpi;
    if(!state) return static_cast<unsigned>(Status::HOLD);
    ICHOR5 e{};
    for(unsigned i=0;i<5;++i) e.lane[i]=static_cast<Ligand>(state[i]);
    return static_cast<unsigned>(sigmasigmasigmasigmasigma(e));
}
'@ | Set-Content -LiteralPath $shortest -Encoding utf8
    $cases=@(
        @{ID='DUAL';Source=$main;Flags=@()}
        @{ID='R01_CONTROL';Source=$main;Flags=@('/DSWE_CHESTER_FASTPI_ONLY=1','/DSWE_CHESTER_FASTPI_R01_CONTROL=1')}
        @{ID='FASTPI_ONLY';Source=$main;Flags=@('/DSWE_CHESTER_FASTPI_ONLY=1')}
        @{ID='FASTPI_KERNEL';Source=$kernel;Flags=@()}
        @{ID='SHORTESTPI';Source=$shortest;Flags=@()}
    )
    $scheduler=@('__imp_GetCurrentProcess','__imp_GetCurrentThread','__imp_SetThreadPriority',
                 '__imp_SetPriorityClass','__imp_GetCurrentProcessorNumberEx','__imp_SetThreadGroupAffinity')
    $retained=@('__imp_GetStdHandle','__imp_WriteFile','__imp_VirtualAlloc','__imp_VirtualFree')
    $rows=[Collections.Generic.List[object]]::new()
    $symbols=[Collections.Generic.List[object]]::new()
    $qualification='HOLD_REVIEW'
    Push-Location $out
    try {
        foreach($case in $cases) {
            $id=$case.ID
            $obj="$id.obj"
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
                $want=@(if($id -eq 'DUAL'){$scheduler+$retained}elseif($id -in 'R01_CONTROL','FASTPI_ONLY'){$retained})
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
                Frequency=[Diagnostics.Stopwatch]::Frequency;ObjectBytes=$objBytes;CodeBytes=$codeBytes;
                ObjectSHA256=$objectHash;CodeSHA256=$codeHash;DistinctImports=$imports.Count;
                Imports=($imports -join ';')})
        }
        foreach($p in $toolchain.Keys){AssertHash $p $toolchain[$p]}
        foreach($s in $sources){AssertHash (Join-Path $repo $s.File) $s.SHA256}
        if($rows.Count -eq 5 -and @($rows | Where-Object Status -ne 'EXPECTED_IMPORT_SET').Count -eq 0){
            $qualification='EXPECTED_OBJECT_IMPORT_SETS'
        }
    } catch {
        $_ | Out-String | Set-Content failure.txt
        $qualification='HOLD_REVIEW'
    } finally {
        $rows | Export-Csv comparison.csv
        $symbols | Export-Csv external-census.csv
        @('Protocol=CHESTER-FASTPI-R02',"Qualification=$qualification",
          'SourceBlobsVerified=8','Configurations=5','SHORTESTPI=FULL_ICHOR5','RuntimeSamples=0','FullRepositoryAttestation=NOT_ESTABLISHED',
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
    $rows | Format-Table Candidate,Status,CodeBytes,DistinctImports | Out-Host
    Get-Content (Join-Path $out 'receipt.txt')
    Get-FileHash -LiteralPath $seal
    Compress-Archive -LiteralPath $out -DestinationPath $zip -CompressionLevel Optimal
    Get-FileHash -LiteralPath $zip
}
