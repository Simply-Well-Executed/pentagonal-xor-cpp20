# Magic Cross-Merge Write

`ci/Invoke-MagicCrossMergeWrite.ps1` is a PowerShell Core local staging tool. It derives a deterministic, ordinally sorted path topology between a source and target branch, then records it as an immutable MagicComb `HEAD` receipt. With explicit write authorization, it creates a new local integration branch and leaves a merge result staged for human review.

The `HEAD` receipt captures every source input (absolute repository root, branches, immutable commits, merge base, and source-only, target-only, and shared paths) plus a strict UTF-8 SHA-256 witness. The paired `TAIL` receipt records the operation outcome and a SHA-256 witness for its output. Receipts are `CreateNew`: a prior receipt is never overwritten.

Default mode is read-only:

```powershell
pwsh ./ci/Invoke-MagicCrossMergeWrite.ps1 -SourceBranch source -TargetBranch main -IntegrationBranch review/source-into-main
```

The one local write operation requires a clean worktree, a new integration branch, a non-existing receipt path outside the worktree, `-Apply`, and `-Confirm MAGIC_RW`:

```powershell
pwsh ./ci/Invoke-MagicCrossMergeWrite.ps1 -SourceBranch source -TargetBranch main -IntegrationBranch review/source-into-main -ReceiptPath ./magic-head.json -Apply -Confirm MAGIC_RW
```

The script disables hooks and rerere only for its Git invocations, uses `--no-overwrite-ignore`, includes gitlinks in topology calculation, and distinguishes `NO_OP`, `STAGED_REVIEW_REQUIRED`, `CONFLICTED`, and `FAILED`. It never commits, pushes, opens or merges a pull request, deletes a branch, rebases history, or resolves a conflict.

Run the committed synthetic regression with:

```powershell
pwsh ./ci/Test-MagicCrossMergeWrite.ps1
```
