# SPDX-License-Identifier: 0BSD
<#
.SYNOPSIS
    COREAO read/write integration staging for exactly one Git source branch.

.DESCRIPTION
    This tool first records the independent YIN, YANG and shared-path views.
    With -Apply -Confirm COREAO_RW it creates a new local integration branch
    from -Target and performs one --no-commit --no-ff merge. It never resolves
    conflicts, commits, pushes, opens a pull request, deletes a branch, rebases,
    or changes the target branch.
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string] $Source,
    [string] $Target = 'main',
    [string] $IntegrationBranch,
    [string] $RepositoryRoot = '.',
    [switch] $Apply,
    [string] $Confirm,
    [string] $ReceiptPath
)

Set-StrictMode -Version 2.0
$ErrorActionPreference = 'Stop'

if ([string]::IsNullOrWhiteSpace($IntegrationBranch)) {
    $IntegrationBranch = 'coreao/integration-' + ([DateTime]::UtcNow.ToString('yyyyMMddHHmmss'))
}
if ($Apply -and $Confirm -cne 'COREAO_RW') {
    throw 'COREAO|HOLD|WRITE_CONFIRMATION_REQUIRED'
}

function Invoke-GitText {
    param([Parameter(Mandatory)][string[]] $Arguments)
    $out = @(& git -C $RepositoryRoot @Arguments 2>&1)
    if ($LASTEXITCODE -ne 0) { throw ('COREAO|HOLD|GIT_FAILED|'+($out -join ' ')) }
    return ($out -join "`n").Trim()
}

function Invoke-GitBytes {
    param([Parameter(Mandatory)][string[]] $Arguments)
    $start = [Diagnostics.ProcessStartInfo]::new()
    $start.FileName = 'git'; $start.UseShellExecute = $false
    $start.RedirectStandardOutput = $true; $start.RedirectStandardError = $true
    $start.ArgumentList.Add('-C'); $start.ArgumentList.Add($RepositoryRoot)
    foreach ($argument in $Arguments) { $start.ArgumentList.Add($argument) }
    $process = [Diagnostics.Process]::new(); $process.StartInfo = $start
    try {
        if (-not $process.Start()) { throw 'COREAO|HOLD|GIT_NOT_STARTED' }
        $errorTask = $process.StandardError.ReadToEndAsync()
        $stream = [IO.MemoryStream]::new()
        try {
            $process.StandardOutput.BaseStream.CopyTo($stream); $process.WaitForExit()
            if ($process.ExitCode -ne 0) { throw ('COREAO|HOLD|GIT_FAILED|'+$errorTask.GetAwaiter().GetResult()) }
            return ,$stream.ToArray()
        } finally { $stream.Dispose() }
    } finally { $process.Dispose() }
}

$utf8 = [Text.UTF8Encoding]::new($false, $true)
function Get-ChangedPaths {
    param([Parameter(Mandatory)][string] $Base, [Parameter(Mandatory)][string] $Tip)
    $raw = Invoke-GitBytes @('-c','diff.renames=false','diff','--no-ext-diff','--no-textconv','--name-only','-z',$Base,$Tip,'--')
    $paths = [Collections.Generic.HashSet[string]]::new([StringComparer]::Ordinal)
    if ($raw.Length -eq 0) { return ,$paths }
    if ($raw[$raw.Length - 1] -ne 0) { throw 'COREAO|HOLD|PATH_FRAMING' }
    $start = 0
    for ($i = 0; $i -lt $raw.Length; $i++) {
        if ($raw[$i] -ne 0) { continue }
        if ($i -eq $start) { throw 'COREAO|HOLD|EMPTY_PATH' }
        if (-not $paths.Add($utf8.GetString($raw, $start, $i - $start))) { throw 'COREAO|HOLD|REPEATED_PATH' }
        $start = $i + 1
    }
    return ,$paths
}

$clean = Invoke-GitText @('status','--porcelain')
if ($clean) { throw 'COREAO|HOLD|WORKTREE_NOT_CLEAN' }
$sourceCommit = Invoke-GitText @('rev-parse','--verify',"$Source^{commit}")
$targetCommit = Invoke-GitText @('rev-parse','--verify',"$Target^{commit}")
$bases = @((Invoke-GitText @('merge-base','--all',$sourceCommit,$targetCommit)) -split '\r?\n' | Where-Object { $_ })
if ($bases.Count -ne 1) { throw 'COREAO|HOLD|AMBIGUOUS_BASE' }
$base = $bases[0]
$yin = Get-ChangedPaths $base $targetCommit
$yang = Get-ChangedPaths $base $sourceCommit
$shared = @($yin | Where-Object { $yang.Contains($_) } | Sort-Object -CaseSensitive)

$receipt = [ordered]@{
    schema = 'COREAO-CROSS-MERGE-WRITE/1'
    target = $targetCommit; source = $sourceCommit; merge_base = $base
    integration_branch = $IntegrationBranch
    shared_paths = $shared
    apply = [bool]$Apply
    decision = 'HOLD'
    integration = 'NOT_ATTEMPTED'
}

if ($Apply) {
    $existing = & git -C $RepositoryRoot show-ref --verify --quiet ("refs/heads/" + $IntegrationBranch)
    if ($LASTEXITCODE -eq 0) { throw 'COREAO|HOLD|INTEGRATION_BRANCH_EXISTS' }
    Invoke-GitText @('switch','--create',$IntegrationBranch,$targetCommit) | Out-Null
    $merge = @(& git -C $RepositoryRoot merge '--no-commit' '--no-ff' $sourceCommit 2>&1)
    $receipt.integration = if ($LASTEXITCODE -eq 0) { 'STAGED_REVIEW_REQUIRED' } else { 'CONFLICT_REVIEW_REQUIRED' }
    $receipt.merge_output = @($merge | ForEach-Object { [string]$_ })
    $receipt.decision = 'HOLD'
}

$json = $receipt | ConvertTo-Json -Depth 9 -WarningAction Stop
Write-Output $json
if ($ReceiptPath) { [IO.File]::WriteAllText([IO.Path]::GetFullPath($ReceiptPath), $json + [Environment]::NewLine, [Text.UTF8Encoding]::new($false)) }
