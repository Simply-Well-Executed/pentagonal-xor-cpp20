# COREAO Cross-Merge Write

`ci/Invoke-CoreaoCrossMergeWrite.ps1` stages one source branch into a new local
integration branch. Before any write it records a single merge base and the
YIN-only, YANG-only and shared changed paths. It defaults to read-only output.

To allow the one local write operation, supply both `-Apply` and
`-Confirm COREAO_RW`:

```powershell
pwsh -NoLogo -NoProfile -File ci/Invoke-CoreaoCrossMergeWrite.ps1 `
  -RepositoryRoot . -Target main -Source origin/feature -IntegrationBranch coreao/review-feature `
  -Apply -Confirm COREAO_RW -ReceiptPath coreao-receipt.json
```

The script never resolves a conflict, commits a merge, pushes a branch, opens
a pull request, deletes a branch, rebases history, or mutates the target branch.
The staged result remains `HOLD` until a reviewer resolves any conflicts,
inspects the diff, tests the integration branch and creates a separate commit.
