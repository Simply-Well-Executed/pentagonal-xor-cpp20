# SPDX-License-Identifier: 0BSD
# Copyright (c) 2026 Paul Allen Cheek
[CmdletBinding()]
param([string] $ToolPath = (Join-Path $PSScriptRoot 'Invoke-MagicCrossMergeWrite.ps1'))
Set-StrictMode -Version 2.0
$ErrorActionPreference = 'Stop'
$root = Join-Path ([IO.Path]::GetTempPath()) ('magic-cross-merge-test-' + [Guid]::NewGuid().ToString('N'))
$head = ''
try {
    [void] [IO.Directory]::CreateDirectory($root)
    function Invoke-TestGit {
        param([string[]] $Arguments)
        $output = @(& git -C $root @Arguments 2>&1)
        if ($LASTEXITCODE -ne 0) { throw ('MAGIC_CROSS_MERGE_TEST|GIT_FAILED|' + ($output -join ' ')) }
        return $output
    }
    [void] (Invoke-TestGit @('init', '--quiet', '--initial-branch=master'))
    [void] (Invoke-TestGit @('config', 'user.name', 'Magic Test'))
    [void] (Invoke-TestGit @('config', 'user.email', 'magic-test@example.invalid'))
    [IO.File]::WriteAllText((Join-Path $root 'base.txt'), "base`n")
    [void] (Invoke-TestGit @('add', 'base.txt'))
    [void] (Invoke-TestGit @('commit', '--quiet', '-m', 'base'))
    [void] (Invoke-TestGit @('branch', 'source'))
    [void] (Invoke-TestGit @('switch', '--quiet', 'source'))
    [IO.File]::WriteAllText((Join-Path $root 'source.txt'), "source`n")
    [void] (Invoke-TestGit @('add', 'source.txt'))
    [void] (Invoke-TestGit @('commit', '--quiet', '-m', 'source'))
    [void] (Invoke-TestGit @('switch', '--quiet', 'master'))
    [IO.File]::WriteAllText((Join-Path $root 'target.txt'), "target`n")
    [void] (Invoke-TestGit @('add', 'target.txt'))
    [void] (Invoke-TestGit @('commit', '--quiet', '-m', 'target'))
    $head = [IO.Path]::GetTempFileName()
    [IO.File]::Delete($head)
    & $ToolPath -RepositoryRoot $root -SourceBranch source -TargetBranch master -IntegrationBranch magic/integration -Apply -Confirm MAGIC_RW -ReceiptPath $head
    if ($LASTEXITCODE -ne 0) { throw 'merge tool returned failure' }
    $headData = Get-Content -LiteralPath $head -Raw | ConvertFrom-Json
    $tailData = Get-Content -LiteralPath ($head + '.outcome.json') -Raw | ConvertFrom-Json
    if ($headData.phase -cne 'HEAD' -or $tailData.phase -cne 'TAIL') { throw 'HEAD/TAIL pairing missing' }
    if ($tailData.outcome -cne 'STAGED_REVIEW_REQUIRED') { throw "unexpected outcome: $($tailData.outcome)" }
    $staged = & git -C $root diff --cached --name-only
    if ($staged -notcontains 'source.txt') { throw 'source content was not staged' }
    Write-Host 'MAGIC_CROSS_MERGE_TEST|PASS'
} finally {
    if ($head -and [IO.File]::Exists($head)) { [IO.File]::Delete($head) }
    if ($head -and [IO.File]::Exists($head + '.outcome.json')) { [IO.File]::Delete($head + '.outcome.json') }
    if ([IO.Directory]::Exists($root)) {
        try {
            for ($attempt = 1; $attempt -le 3 -and [IO.Directory]::Exists($root); $attempt++) {
                try { [IO.Directory]::Delete($root, $true) }
                catch {
                    if ($attempt -eq 3) { throw }
                    [Threading.Thread]::Sleep(250)
                }
            }
        }
        catch { Write-Warning "Temporary test repository retained: $root" }
    }
}
