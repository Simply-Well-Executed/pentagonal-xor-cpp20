# SPDX-License-Identifier: 0BSD
# NUTMEG LR display alias; canonical ELF identification and target are unchanged.
# Separate experimental cross-target object path. Never invoke from production build.
param(
    [switch]$AuthorizeExperimentalClang,
    [Parameter(Mandatory)][string]$ClangPath,
    [Parameter(Mandatory)][string]$ClangSHA256,
    [Parameter(Mandatory)][string]$ReadObjPath,
    [Parameter(Mandatory)][string]$ReadObjSHA256
)
$ErrorActionPreference='Stop'
$PSNativeCommandUseErrorActionPreference=$false
if(!$AuthorizeExperimentalClang){throw 'HOLD: Existing compiler restriction requires explicit experimental exception.'}
if($PSVersionTable.PSVersion.Major -lt 7 -or !$IsWindows -or ![BitConverter]::IsLittleEndian){
    throw 'HOLD: Windows PowerShell 7+ little-endian host required.'
}
$repo=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../..')).Path
$base=Join-Path $HOME 'sf05'
$out=Join-Path $base 'NUTMEG-ELF-R03'
$zip=Join-Path $base 'NUTMEG-ELF-R03-EVIDENCE.zip'
if((Test-Path $out) -or (Test-Path $zip)){throw 'HOLD: Preserve existing evidence.'}
function Hash([string]$p){(Get-FileHash -LiteralPath $p -Algorithm SHA256).Hash}
function AssertHash([string]$p,[string]$expected){
    if($expected -notmatch '^[0-9a-fA-F]{64}$' -or (Hash $p) -ine $expected){throw "HOLD: Hash mismatch: $p"}
}
function Blob([string]$p){
    $b=[IO.File]::ReadAllBytes($p)
    $prefix=[Text.Encoding]::ASCII.GetBytes("blob $($b.Length)"+[char]0)
    [Convert]::ToHexString([Security.Cryptography.SHA1]::HashData([byte[]]($prefix+$b))).ToLowerInvariant()
}
$clang=(Resolve-Path -LiteralPath $ClangPath).Path
$inspect=(Resolve-Path -LiteralPath $ReadObjPath).Path
AssertHash $clang $ClangSHA256
AssertHash $inspect $ReadObjSHA256
$expected=[ordered]@{
    'labs/MILLETSTONED/NUTMEG_ELF_CORE.cpp'='49d5207aab3ef2e251b3892e3d064c37a60e53bc'
    'src/main.hpp'='86a91a3fbdf8337ec8648680dc2dbb5ce205f61a'
    'src/main.h'='0afde58e73cadb581223992656d99e27e3a1715d'
    'include/pxor_memory.hpp'='dc5a870565daa11f85f45e43d761a25aaf39ec19'
    'shared/GLONASS_J3W5LA.hpp'='7d5aaddfce7c36ef5d9226e969a04793241aba9d'
}
$sources=@(foreach($f in $expected.Keys){
    $p=Join-Path $repo $f
    if((Blob $p) -cne $expected[$f]){throw "HOLD: Blob mismatch: $f"}
    [pscustomobject]@{File=$f;Blob=$expected[$f];SHA256=(Hash $p)}
})
New-Item -ItemType Directory -Path $out | Out-Null
$sources | Export-Csv (Join-Path $out 'source-ledger.csv')
Get-FileHash -LiteralPath @($clang,$inspect) | Export-Csv (Join-Path $out 'toolchain-ledger.csv')
$qualification='HOLD_REVIEW'
Write-Host "=== NUTMEG LR | ELF-R03 ===" -ForegroundColor Cyan
Push-Location $out
try{
    & $clang --version 1> clang.version.txt 2> clang.version.stderr
    if($LASTEXITCODE -ne 0){throw 'Compiler version query failed'}
    & $inspect --version 1> readobj.version.txt 2> readobj.version.stderr
    if($LASTEXITCODE -ne 0){throw 'Inspector version query failed'}
    $obj=Join-Path $out 'main.o'
    $source=Join-Path $repo 'labs/MILLETSTONED/NUTMEG_ELF_CORE.cpp'
    $argsNative=@('--no-default-config','--target=riscv64-unknown-elf','-march=rv64imac','-mabi=lp64',
        '-x','c++','-std=c++20','-ffreestanding','-fno-exceptions','-fno-rtti',
        '-fstack-protector-strong','-fno-builtin','-fno-lto','-nostdinc','-nostdinc++',
        '-O2','-Wall','-Wextra','-Werror',
        "-I$(Join-Path $repo 'src')","-I$(Join-Path $repo 'include')","-I$(Join-Path $repo 'shared')",
        '-c',$source,'-o',$obj)
    @($clang)+$argsNative | Set-Content arguments.txt
    & $clang @argsNative 1> compile.stdout 2> compile.stderr
    $exit=$LASTEXITCODE
    "$exit" | Set-Content compile.exit.txt
    if($exit -ne 0 -or !(Test-Path -LiteralPath $obj -PathType Leaf)){throw 'ELF compile failed'}
    $b=[IO.File]::ReadAllBytes($obj)
    if($b.Length -lt 64 -or $b[0] -ne 127 -or $b[1] -ne 69 -or $b[2] -ne 76 -or $b[3] -ne 70 -or
       $b[4] -ne 2 -or $b[5] -ne 1 -or $b[6] -ne 1 -or
       [BitConverter]::ToUInt16($b,16) -ne 1 -or [BitConverter]::ToUInt16($b,18) -ne 243 -or
       [BitConverter]::ToUInt32($b,20) -ne 1 -or [BitConverter]::ToUInt16($b,52) -ne 64 -or
       [BitConverter]::ToUInt16($b,56) -ne 0){throw 'Not ELF64 little-endian ET_REL EM_RISCV'}
    $shoff=[BitConverter]::ToUInt64($b,40)
    $entsize=[BitConverter]::ToUInt16($b,58)
    $count=[BitConverter]::ToUInt16($b,60)
    $stridx=[BitConverter]::ToUInt16($b,62)
    if($entsize -ne 64 -or $count -lt 2 -or $stridx -eq 0 -or $stridx -ge $count -or
       $shoff -lt 64 -or $shoff -gt [uint64]$b.Length -or
       [uint64]$count*64 -gt ([uint64]$b.Length-$shoff)){throw 'Invalid or unsupported section table'}
    [uint64]$code=0
    for($i=0;$i -lt $count;$i++){
        $at=[int]($shoff+64*$i)
        $type=[BitConverter]::ToUInt32($b,$at+4)
        $flags=[BitConverter]::ToUInt64($b,$at+8)
        $offset=[BitConverter]::ToUInt64($b,$at+24)
        $size=[BitConverter]::ToUInt64($b,$at+32)
        if($type -eq 1 -and ($flags -band 4)){
            if($offset -gt [uint64]$b.Length -or $size -gt ([uint64]$b.Length-$offset)){throw 'Invalid code section'}
            $code+=$size
        }
    }
    if(!$code){throw 'No executable section bytes'}
    & $inspect --file-headers --sections --symbols --relocations $obj 1> main.readobj.txt 2> main.readobj.stderr
    $exit=$LASTEXITCODE
    "$exit" | Set-Content inspect.exit.txt
    if($exit -ne 0){throw 'ELF inspection failed'}
    $report=Get-Content main.readobj.txt -Raw
    if($report -notmatch 'EM_RISCV' -or $report -notmatch 'Relocatable'){
        throw 'Independent inspector did not corroborate target/type'
    }
    foreach($symbol in @('nutmeg_transform','nutmeg_observe','nutmeg_flywheel','nutmeg_shortestpi')){
        if($report -notmatch ('(?m)^\s*Name:\s+'+[regex]::Escape($symbol)+'(?:\s|$)')){throw "Missing symbol: $symbol"}
    }
    @("DisplayDesignation=LR","CanonicalMagic=$([Convert]::ToHexString($b[0..3]))","Machine=EM_RISCV (243)","Class=ELF64","ByteOrder=LITTLE_ENDIAN","Type=ET_REL","CodeBytes=$code",
      "ObjectBytes=$($b.Length)","ObjectSHA256=$(Hash $obj)") | Set-Content object-receipt.txt
    AssertHash $clang $ClangSHA256
    AssertHash $inspect $ReadObjSHA256
    foreach($s in $sources){AssertHash (Join-Path $repo $s.File) $s.SHA256}
    $qualification='RV64_ELF_OBJECT_INSPECTED'
}catch{
    $_ | Out-String | Set-Content failure.txt
    Write-Warning $_.Exception.Message
}finally{
    @('Protocol=NUTMEG-ELF-R03','DisplayDesignation=LR','ByteOrder=LITTLE_ENDIAN_ONLY','RequiredCanonicalMagic=7F454C46',"Qualification=$qualification",
      'CompilerException=EXPERIMENTAL_ONLY','Target=riscv64-unknown-elf;rv64imac;lp64',
      'Scope=PURE_CORE_NOT_WINDOWS_CLI','FullToolchainClosure=NOT_ESTABLISHED',
      'FullRepositoryAttestation=NOT_ESTABLISHED','StackProtection=-fstack-protector-strong',
      'ExternalDependencyReview=PENDING','Linking=NONE','NativeExecution=NONE',
      'RuntimeRanking=NOT_ESTABLISHED','AggregateAdmission=NOT_ESTABLISHED','Release=HOLD',
      "UTC=$([DateTimeOffset]::UtcNow.ToString('o'))") | Set-Content receipt.txt
    Pop-Location
}
$manifest=@(Get-ChildItem -LiteralPath $out -File | Sort-Object Name | ForEach-Object {
    [pscustomobject]@{File=$_.Name;Bytes=$_.Length;SHA256=(Hash $_.FullName)}
})
$seal=Join-Path $out 'manifest.sha256.csv'
$manifest | Export-Csv $seal
foreach($r in $manifest){
    $p=Join-Path $out $r.File
    AssertHash $p $r.SHA256
    if((Get-Item -LiteralPath $p).Length -ne $r.Bytes){throw 'HOLD: custody size mismatch'}
}
Get-Content (Join-Path $out 'receipt.txt')
Get-FileHash -LiteralPath $seal
Compress-Archive -LiteralPath $out -DestinationPath $zip -CompressionLevel Optimal
Get-FileHash -LiteralPath $zip
