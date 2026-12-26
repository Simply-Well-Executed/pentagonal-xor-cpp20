# SPDX-License-Identifier: 0BSD
# CHESTER ELF-R02 | LR. Discovery only; no tool invocation or trust grant.
& {
    $ErrorActionPreference = 'Stop'
    if ($PSVersionTable.PSVersion.Major -lt 7 -or !$IsWindows) {
        throw 'HOLD: Windows PowerShell 7+ required.'
    }
    Write-Host '=== CHESTER LR | ELF-R02 PRE-FLIGHT ===' -ForegroundColor Cyan
    'Target=RV64IMAC; LP64; ELF64; ET_REL'
    'RequiredCanonicalMagic=7F454C46'

    $dirs = @(
        foreach ($name in @('clang.exe','llvm-readobj.exe')) {
            Get-Command $name -All -CommandType Application -ErrorAction SilentlyContinue |
                ForEach-Object { Split-Path -Parent $_.Source }
        }
        foreach ($root in @($env:ProgramFiles,[Environment]::GetEnvironmentVariable('ProgramFiles(x86)'))) {
            if (!$root) { continue }
            Join-Path $root 'LLVM\bin'
            $vs = Join-Path $root 'Microsoft Visual Studio'
            if (Test-Path -LiteralPath $vs -PathType Container) {
                foreach ($version in Get-ChildItem -LiteralPath $vs -Directory) {
                    foreach ($edition in Get-ChildItem -LiteralPath $version.FullName -Directory) {
                        Join-Path $edition.FullName 'VC\Tools\Llvm\x64\bin'
                        Join-Path $edition.FullName 'VC\Tools\Llvm\bin'
                    }
                }
            }
        }
        if ($env:VSINSTALLDIR) {
            Join-Path $env:VSINSTALLDIR 'VC\Tools\Llvm\x64\bin'
            Join-Path $env:VSINSTALLDIR 'VC\Tools\Llvm\bin'
        }
    ) | Sort-Object -Unique
    $rows = @(foreach ($dir in $dirs) {
        foreach ($name in @('clang.exe','llvm-readobj.exe')) {
            $path = Join-Path $dir $name
            if (Test-Path -LiteralPath $path -PathType Leaf) {
                $f = Get-Item -LiteralPath $path
                [pscustomobject]@{
                    Tool = $name
                    Path = $f.FullName
                    FileVersion = $f.VersionInfo.FileVersion
                    SHA256 = (Get-FileHash -LiteralPath $f.FullName -Algorithm SHA256).Hash
                }
            }
        }
    })
    if ($rows.Count) {
        $rows | Format-List Tool,Path,FileVersion,SHA256 | Out-Host
    } else {
        Write-Host 'No candidate tools discovered in PATH or checked installation roots.'
    }
    $pairs = @(foreach ($dir in $dirs) {
        $c = Join-Path $dir 'clang.exe'
        $r = Join-Path $dir 'llvm-readobj.exe'
        if ((Test-Path -LiteralPath $c -PathType Leaf) -and
            (Test-Path -LiteralPath $r -PathType Leaf)) { $dir }
    })
    "SameDirectoryPairs=$($pairs.Count)"
    $pairs | Out-Host
    if ($pairs.Count -eq 0) {
        'Discovery=NO_SAME_DIRECTORY_PAIR_FOUND'
    } else {
        'Discovery=CANDIDATE_PAIR_FOUND'
    }
    'Hashes=OBSERVED_NOT_APPROVED'
    'CompilerException=REQUIRES_EXPLICIT_AUTHORIZATION'
    'IndependentToolchainTrust=NOT_ESTABLISHED'
    'RV64TargetCapability=NOT_TESTED'
    'Compilation=NONE'
    'Release=HOLD'
    "UTC=$([DateTimeOffset]::UtcNow.ToString('o'))"
}
