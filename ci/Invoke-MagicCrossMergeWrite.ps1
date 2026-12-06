# SPDX-License-Identifier: 0BSD
# Copyright (c) 2026 Paul Allen Cheek
# MagicComb local cross-merge staging: immutable HEAD/Tail receipts.
[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)][string] $SourceBranch,
    [Parameter(Mandatory = $true)][string] $TargetBranch,
    [Parameter(Mandatory = $true)][string] $IntegrationBranch,
    [string] $RepositoryRoot = '.',
    [string] $ReceiptPath = '',
    [switch] $Apply,
    [string] $Confirm = ''
)
Set-StrictMode -Version 2.0
$ErrorActionPreference = 'Stop'
$utf8 = [Text.UTF8Encoding]::new($false, $true)

function Get-Sha256 {
    param([byte[]] $Bytes)
    return [Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($Bytes)).ToLowerInvariant()
}

function ConvertTo-Utf8Bytes {
    param([string] $Text)
    return $utf8.GetBytes($Text)
}

function Invoke-GitCapture {
    param([string[]] $Arguments, [switch] $AllowFailure)
    $start = [Diagnostics.ProcessStartInfo]::new()
    $start.FileName = 'git'
    $start.WorkingDirectory = $root
    foreach ($variable in @('GIT_DIR', 'GIT_WORK_TREE', 'GIT_INDEX_FILE', 'GIT_COMMON_DIR', 'GIT_OBJECT_DIRECTORY', 'GIT_ALTERNATE_OBJECT_DIRECTORIES', 'GIT_NAMESPACE')) {
        if (-not [string]::IsNullOrEmpty($start.Environment[$variable])) {
            throw "MAGIC_CROSS_MERGE|HOLD|git_environment_override|$variable"
        }
    }
    $start.UseShellExecute = $false
    $start.RedirectStandardOutput = $true
    $start.RedirectStandardError = $true
    foreach ($argument in (@('-c', 'core.fsmonitor=false') + $Arguments)) { [void] $start.ArgumentList.Add($argument) }
    $process = [Diagnostics.Process]::Start($start)
    if ($null -eq $process) { throw 'MAGIC_CROSS_MERGE|HOLD|cannot_start_git' }
    try {
        $outStream = [IO.MemoryStream]::new()
        $stderrTask = $process.StandardError.ReadToEndAsync()
        $process.StandardOutput.BaseStream.CopyTo($outStream)
        $stderr = $stderrTask.GetAwaiter().GetResult()
        $process.WaitForExit()
        $result = [pscustomobject]@{
            ExitCode = $process.ExitCode
            Stdout = $outStream.ToArray()
            Stderr = $stderr
        }
        if (-not $AllowFailure -and $result.ExitCode -ne 0) {
            throw ('MAGIC_CROSS_MERGE|HOLD|git_failed|exit=' + $result.ExitCode + '|stderr=' + $result.Stderr.Trim())
        }
        return $result
    } finally {
        if ($null -ne $outStream) { $outStream.Dispose() }
        $process.Dispose()
    }
}

function Get-GitText {
    param([string[]] $Arguments)
    $value = Invoke-GitCapture -Arguments $Arguments
    try { return $utf8.GetString($value.Stdout).TrimEnd("`r", "`n") }
    catch [Text.DecoderFallbackException] { throw 'MAGIC_CROSS_MERGE|HOLD|git_text_not_utf8' }
}

function Get-GitPaths {
    param([string[]] $Arguments)
    $value = Invoke-GitCapture -Arguments $Arguments
    try { $text = $utf8.GetString($value.Stdout) }
    catch [Text.DecoderFallbackException] { throw 'MAGIC_CROSS_MERGE|HOLD|git_path_not_utf8' }
    $paths = [Collections.Generic.List[string]]::new()
    foreach ($path in $text.Split([char]0)) {
        if ($path.Length -gt 0) { $paths.Add($path) }
    }
    $paths.Sort([StringComparer]::Ordinal)
    return @($paths)
}

function Write-JsonCreateNew {
    param([string] $Path, [object] $Value)
    $absolute = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Path)
    $directory = [IO.Path]::GetDirectoryName($absolute)
    if (-not [IO.Directory]::Exists($directory)) { throw "MAGIC_CROSS_MERGE|HOLD|receipt_parent_missing|$directory" }
    $json = $Value | ConvertTo-Json -Depth 9 -WarningAction Stop
    $stream = [IO.File]::Open($absolute, [IO.FileMode]::CreateNew, [IO.FileAccess]::Write, [IO.FileShare]::None)
    try {
        $bytes = ConvertTo-Utf8Bytes ($json + "`n")
        $stream.Write($bytes, 0, $bytes.Length)
        $stream.Flush($true)
    } finally { $stream.Dispose() }
    return $absolute
}

$root = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($RepositoryRoot)
if (-not [IO.Directory]::Exists((Join-Path $root '.git'))) { throw 'MAGIC_CROSS_MERGE|HOLD|repository_root_not_git_worktree' }
foreach ($name in @($SourceBranch, $TargetBranch, $IntegrationBranch)) {
    if ($name -match '[\x00\r\n]' -or $name.StartsWith('-')) { throw "MAGIC_CROSS_MERGE|HOLD|unsafe_branch_name|$name" }
}
$sourceRef = Get-GitText @('rev-parse', '--symbolic-full-name', '--verify', $SourceBranch)
$targetRef = Get-GitText @('rev-parse', '--symbolic-full-name', '--verify', $TargetBranch)
foreach ($branchRef in @($sourceRef, $targetRef)) {
    if ($branchRef -cnotmatch '^refs/(heads|remotes)/') { throw "MAGIC_CROSS_MERGE|HOLD|branch_ref_required|$branchRef" }
}
$sourceCommit = Get-GitText @('rev-parse', '--verify', "$sourceRef^{commit}")
$targetCommit = Get-GitText @('rev-parse', '--verify', "$targetRef^{commit}")
$mergeBase = Get-GitText @('merge-base', $SourceBranch, $TargetBranch)
$yinOnly = Get-GitPaths @('diff', '--name-only', '-z', '--no-renames', '--ignore-submodules=none', "$mergeBase..$SourceBranch")
$yangOnly = Get-GitPaths @('diff', '--name-only', '-z', '--no-renames', '--ignore-submodules=none', "$mergeBase..$TargetBranch")
$shared = @($yinOnly | Where-Object { $yangOnly -ccontains $_ })
$input = [ordered]@{
    repository_root = $root
    source_branch = $SourceBranch
    source_commit = $sourceCommit
    target_branch = $TargetBranch
    target_commit = $targetCommit
    integration_branch = $IntegrationBranch
    merge_base = $mergeBase
    yin_only_paths = @($yinOnly)
    yang_only_paths = @($yangOnly)
    shared_paths = @($shared)
}
$inputJson = $input | ConvertTo-Json -Depth 9 -WarningAction Stop
$head = [ordered]@{
    schema = 'SWE-MAGIC-CROSS-MERGE-HEAD-v1'
    phase = 'HEAD'
    created_utc = [DateTime]::UtcNow.ToString('o')
    input = $input
    input_sha256 = Get-Sha256 (ConvertTo-Utf8Bytes $inputJson)
}
if (-not $Apply) {
    $head | ConvertTo-Json -Depth 9 -WarningAction Stop
    Write-Host 'MAGIC_CROSS_MERGE|READ_ONLY|HEAD_READY'
    return
}
if ($Confirm -cne 'MAGIC_RW') { throw 'MAGIC_CROSS_MERGE|HOLD|explicit_confirmation_required' }
if ([string]::IsNullOrWhiteSpace($ReceiptPath)) { throw 'MAGIC_CROSS_MERGE|HOLD|receipt_path_required_for_apply' }
$headPath = Write-JsonCreateNew -Path $ReceiptPath -Value $head
$status = Get-GitText @('status', '--porcelain=v1', '--untracked-files=all', '--ignored', '--ignore-submodules=none')
if ($status.Length -ne 0) { throw "MAGIC_CROSS_MERGE|HOLD|working_tree_not_clean|HEAD_RECORDED|status=$status" }
$existing = Invoke-GitCapture -Arguments @('show-ref', '--verify', '--quiet', "refs/heads/$IntegrationBranch") -AllowFailure
if ($existing.ExitCode -eq 0) { throw 'MAGIC_CROSS_MERGE|HOLD|integration_branch_exists|HEAD_RECORDED' }
$hookPath = Join-Path ([IO.Path]::GetTempPath()) ('magic-cross-merge-no-hooks-' + [Guid]::NewGuid().ToString('N'))
$gitSafe = @('-c', "core.hooksPath=$hookPath", '-c', 'rerere.enabled=false', '-c', 'rerere.autoupdate=false')
$outcome = 'FAILED'
$detail = ''
try {
    [void] (Invoke-GitCapture -Arguments ($gitSafe + @('branch', $IntegrationBranch, $TargetCommit)))
    [void] (Invoke-GitCapture -Arguments ($gitSafe + @('switch', '--no-overwrite-ignore', $IntegrationBranch)))
    $merge = Invoke-GitCapture -Arguments ($gitSafe + @('merge', '--no-commit', '--no-ff', '--no-overwrite-ignore', '--no-rerere-autoupdate', $SourceCommit)) -AllowFailure
    $unmerged = Get-GitText @('ls-files', '-u')
    if ($unmerged.Length -ne 0) { $outcome = 'CONFLICTED'; $detail = $merge.Stderr.Trim() }
    elseif ($merge.ExitCode -ne 0) { $outcome = 'FAILED'; $detail = $merge.Stderr.Trim() }
    else {
        $cached = Invoke-GitCapture -Arguments @('diff', '--cached', '--quiet', '--ignore-submodules=none') -AllowFailure
        $mergeHead = Invoke-GitCapture -Arguments @('rev-parse', '--verify', '--quiet', 'MERGE_HEAD') -AllowFailure
        if ($cached.ExitCode -notin @(0, 1) -or $mergeHead.ExitCode -notin @(0, 1)) { throw 'MAGIC_CROSS_MERGE|HOLD|cannot_classify_merge_state' }
        if ($cached.ExitCode -eq 0 -and $mergeHead.ExitCode -eq 1) { $outcome = 'NO_OP' } else { $outcome = 'STAGED_REVIEW_REQUIRED' }
    }
} catch {
    $outcome = 'FAILED'
    $detail = $_.Exception.Message
}
$tailCore = [ordered]@{
    schema = 'SWE-MAGIC-CROSS-MERGE-TAIL-v1'
    phase = 'TAIL'
    head_receipt = $headPath
    outcome = $outcome
    detail = $detail
    integration_commit = Get-GitText @('rev-parse', '--verify', 'HEAD^{commit}')
}
$tailJson = $tailCore | ConvertTo-Json -Depth 9 -WarningAction Stop
$tail = [ordered]@{} + $tailCore
$tail.output_sha256 = Get-Sha256 (ConvertTo-Utf8Bytes $tailJson)
$tailPath = Write-JsonCreateNew -Path ($headPath + '.outcome.json') -Value $tail
Write-Host "MAGIC_CROSS_MERGE|$outcome|head=$headPath|tail=$tailPath"
if ($outcome -ne 'STAGED_REVIEW_REQUIRED' -and $outcome -ne 'NO_OP') { exit 1 }
