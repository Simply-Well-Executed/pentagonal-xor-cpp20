# CROSS-MERGE-SORT | PR #95 ↔ PR #316

Status: **EXPLORATORY / HOLD**, not permission to merge either PR.

## Ownership and terminology

- **THAILONG = hides** (user-defined name).
- **THAILONGA = proud to be open** (user-defined name).
- The adapter therefore uses THAILONGA's **open provenance**: all inputs, changed paths, original Git object IDs, merge-base, proposed tree, and Git's raw conflict diagnostics are disclosed.
- **Cross-merge-sort** is the user-defined feature name, not a built-in Git, CVS, or SVN command.
- Git, CVS and Subversion (SVN) are distinct version-control systems. This adapter uses Git's merge-base, diff, object IDs and merge-tree, without claiming one is an implementation of the others.

## Exactly observed source heads

- PR #95 QUADDI-NI: `0179dc7de04c74637bfcf3d8da39b2d7fc0ef16f` (`feat/quaddi-ni-oracle-cpp20-20261123`)
- PR #316 APPLICATION OF Y=MX+B: `d75aff4e987492a6e098ec18b3e786aa8d9e77da` (`feat/application-of-ymxb-diaery-minting-20261124`)
- Common ancestor from GitHub's native compare: `2e53fddcd007c740ebb21c8c4748c131e6834842`.
- At audit time, the branches **diverged**: 146 commits ahead and 237 behind from PR #316 toward PR #95. The reverse comparison reports 237 ahead and 146 behind. These are directional history metrics, not file conflict counts.
- PR #95 holds `quaddi-ni/Invoke-NativeQualification.ps1`. The same path was **absent** on PR #316's head. EXCITE on #316 rejected this as `REPO_CIRCUIT|HOLD|missing_lap|quaddi-ni/Invoke-NativeQualification.ps1`.

**Do not infer** that copying only the missing script is sufficient: its C++ sources, TSV fixtures, other PowerShell functions, and source paths must stay dependency-consistent. PR #95's actual `quaddi-ni/` files must be considered as a unit during reconciliation.

## Local execution, no network or checkout mutations

Prepare a **local** Git worktree where both exact commit objects and their reachable trees are already present. Do not use a shallow clone missing either history, or silently pull from remote. Example:

```powershell
$repo = 'C:\\path\\to\\pentagonal-xor-cpp20'
$out = Join-Path $env:TEMP 'cross-merge-sort-pr95-pr316-review'
pwsh -NoLogo -NoProfile -NonInteractive -ExecutionPolicy Bypass -File (Join-Path $repo 'tools/Invoke-CrossMergeSort.ps1') `
  -RepositoryRoot $repo `
  -Pr95Commit 0179dc7de04c74637bfcf3d8da39b2d7fc0ef16f `
  -Pr316Commit d75aff4e987492a6e098ec18b3e786aa8d9e77da `
  -EvidenceDirectory $out
```

`$out` must not already exist and must be outside the repository. The command writes three files: `cross-merge-sort.json`, `cross-merge-sort.tsv`, and `merge-tree-evidence.txt`.

**Outcomes**: exit 0 means Git produced a conflict-free *preview tree*; exit 2 means Git reported a conflict, with the tree and diagnostics preserved. Infrastructure, missing history, invalid inputs, and ambiguous merge bases fail closed with an error. A clean preview does not qualify Oracle/C++ parity, make a merge commit, update branches, infer a release, or prove all tests.

In the sorted ledger:
- `PR95_ONLY` and `PR316_ONLY` indicate a changed path on one side since the common ancestor.
- `BOTH_IDENTICAL` means both changed the same path to identical Git object IDs.
- `BOTH_DIFFERENT` means both changed the path but its object IDs differ. It is a **review candidate**, not necessarily a merge conflict. Git's `merge-tree` result is authoritative.
- `ABSENT` is explicitly different from empty content.

The preview tree object is created in the local Git object database; it does **not** touch the working tree or update a Git ref. Reject or resolve conflicts explicitly on a separately reviewed integration branch, and run the existing QUADDI, EXCITE, DIAERY, PR-PARITY and REDNECKENGINEERED checks there. Do not turn HOLD into PASS through filename sorting or process exits.

## Offline regression test

```powershell
pwsh -NoLogo -NoProfile -NonInteractive -ExecutionPolicy Bypass -File (Join-Path $repo 'tests/Test-CrossMergeSort.ps1')
```

The test creates two **disposable** local Git histories: one with independent changes and identical overlap, one with a genuine same-line conflict. It asserts ordinal path sorting, preserved source pointers, two-parent merge-tree behavior, fail-closed conflict reporting, and unchanged refs. No Python, Node, REST, GitHub token, or network required.

## Custody

Source records, commit ancestry, Git object IDs, and raw merge diagnostics outrank a generated report. Move does not mean edit; archive does not erase; historical failures remain evidence. The resulting review is **THAILONGA** because everything needed to evaluate the proposed merge is openly accounted for.
# Cross-Merge-Sort: PR #95 and PR #316

Status: EXPLORATORY / RELEASE=HOLD. This is an offline, read-only reconciliation protocol, NOT a merge authorization.

## Inputs and custody

Source repository: Simply-Well-Executed/pentagonal-xor-cpp20.

| PR | Captured head | Base branch | Recorded state |
| --- | --- | --- | --- |
| #95 | `0179dc7de04c74637bfcf3d8da39b2d7fc0ef16f` | `feat/jstar-msvc-process-provenance-20261121` | open draft |
| #316 | `d75aff4e987492a6e098ec18b3e786aa8d9e77da` | `feat/jstar-msvc-process-provenance-20261121` | open draft |

Verified common ancestor on 2026-11-25: `2e53fddcd007c740ebb21c8c4748c131e6834842`. Git compare said divergent: #95 146 commits behind #316's head comparison, #316 237 commits ahead relative to common ancestor. These counts belong to the captured refs only. Re-query before relying on them.

### Algorithm

1. Resolve exact, immutable Git commit IDs for A and B, verify that both objects exist. Never treat PR number, display path, file name or static SHA in this document as authority for current head.
2. Compute `git merge-base A B`. If no unique ancestor, stop for review. If more than one best ancestor, do not choose one silently: HOLD.
3. Compute `git diff --name-only --no-ext-diff BASE A` and likewise for B, with Git's path quoting enabled. Sort path records ordinally and classify A-only, B-only, and shared-path. This is a deterministic *review order*, NOT a safe method of applying patches.
4. For shared paths, inspect `git diff BASE A -- path`, `git diff BASE B -- path`, rename history, and semantics. Equal final content does not establish equal provenance or complete functional parity.
5. Run a separate in-memory / temporary worktree three-way integration trial if explicitly authorized. Git's `merge-tree --write-tree` is an optional next stage: it does not move branch refs or change the working tree, but can write temporary/unreferenced objects to the Git object database. Its zero status alone is not a test pass.
6. Execute native C++20 optimized tests, CI policy gates, and all applicable parity checks. Conflict-free is necessary but never sufficient. Record exact input SHAs, commands, compiler, outcomes, dissent and provenance.
7. Only after review, choose a single integration branch and perform an explicitly approved merge or cherry-pick. Do not rebase, force-push, remove either source branch, squash away history, alter original PRs, or enable auto-merge by default.

### Observed overlap

The source PR file-list intersection included `.github/workflows/LADDERDI.yml`. It needs line-level and behavioral review. A file-list intersection says nothing about whether the lines conflict.

### What 'Subversion' means here

CROSS-MERGE-SORT is a project-defined Git reconciliation workflow with SVN/CVS-inspired vocabulary, not an SVN remote-procedure-call feature. Git, CVS, and Subversion have different version-control architectures; `THAILONG(CVS,SVN)` is project terminology rather than a claim that Git contains or inherits CVS/SVN internals.

### Invariants

- A and B are distinct until proven equivalent under a specified test; neither source's custody is overwritten.
- Sort only presentation records, not Git's ordered commit DAG.
- Merge-base and ancestry remain Git authority; ledger is derived.
- No silent conflict resolution or semantic deduplication; all unresolved overlaps HOLD.
- Source branch history retained; MOVE != EDIT; RETIRE != ERASE.
- Git porcelain and plumbing are local operations, not remote procedure calls. Fetching from a remote is separate, explicit, and disallowed in offline runs.
- Original PRs are not automatically modified, merged, or retargeted.

### Reproducible inspection (PowerShell, no network)

```powershell
$A = '0179dc7de04c74637bfcf3d8da39b2d7fc0ef16f'
$B = 'd75aff4e987492a6e098ec18b3e786aa8d9e77da'
git cat-file -e "$A^{commit}"; if ($LASTEXITCODE -ne 0) { throw 'A unavailable locally' }
git cat-file -e "$B^{commit}"; if ($LASTEXITCODE -ne 0) { throw 'B unavailable locally' }
$Bases = @(git merge-base --all $A $B)
if ($LASTEXITCODE -ne 0 -or $Bases.Count -ne 1) { throw 'HOLD: missing/ambiguous merge base' }
$Base = $Bases[0]
$APaths = @(git -c core.quotepath=true diff --no-ext-diff --name-only $Base $A)
$BPaths = @(git -c core.quotepath=true diff --no-ext-diff --name-only $Base $B)
if ($LASTEXITCODE -ne 0) { throw 'HOLD: diff failed' }
$MapA = [Collections.Generic.HashSet[string]]::new([StringComparer]::Ordinal)
$MapB = [Collections.Generic.HashSet[string]]::new([StringComparer]::Ordinal)
foreach ($p in $APaths) { [void]$MapA.Add($p) }
foreach ($p in $BPaths) { [void]$MapB.Add($p) }
$Both = @($MapA | Where-Object { $MapB.Contains($_) } | Sort-Object -CaseSensitive)
[pscustomobject]@{ A=$A; B=$B; Base=$Base; ACount=$MapA.Count; BCount=$MapB.Count; SharedPaths=$Both; Decision='HOLD' } | ConvertTo-Json -Depth 5
```

The PowerShell example does not fetch objects, run merge-tree, or modify files. If source commit objects are missing, it fails closed. A production implementation should use NUL-delimited Git paths to correctly handle arbitrary newline-containing file names and verify both diff exit codes individually. No current merge execution, CI pass, or test qualification is claimed.
