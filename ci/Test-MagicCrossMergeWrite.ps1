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
    & git -C $root init --quiet
    & git -C $root config user.name 'Magic Test'
    & git -C $root config user.email 'magic-test@example.invalid'
    [IO.File]::WriteAllText((Join-Path $root 'base.txt'), "base`n")
    & git -C $root add base.txt
    & git -C $root commit --quiet -m base
    & git -C $root branch source
    & git -C $root switch --quiet source
    [IO.File]::WriteAllText((Join-Path $root 'source.txt'), "source`n")
    & git -C $root add source.txt
    & git -C $root commit --quiet -m source
    & git -C $root switch --quiet master
    [IO.File]::WriteAllText((Join-Path $root 'target.txt'), "target`n")
    & git -C $root add target.txt
    & git -C $root commit --quiet -m target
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
