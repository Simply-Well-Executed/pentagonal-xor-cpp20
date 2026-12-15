# DEKATONGUE D06 — exact-head observation
SPDX-License-Identifier: 0BSD

PR #451, draft/open. Observed source HEAD:
852dcfdd9fd66e2551b51f89385b75409e215c6a
Base: 2464f1c28080f931c428fe9a8dca94fcffc513dc

GitHub connector observations, 2026-12-14 Pacific.
Run association was queried by commit; returned run summaries did not expose
head_sha. This is not independent verification of evaluated checkout identity.
Status snapshot is historical, not transferable to later commits.

| Event | Run | Workflow | Observed status |
|---|---:|---|---|
| PR | 49432432196 | Checks | pending |
| PR | 49432432260 | PR-PARITY | pending |
| PR | 49432432170 | QUADDI NI | in progress |
| PR | 49432432217 | EXCITE | pending |
| PR | 49432432154 | DIAERY XHTML | in progress |
| push | 49432424477 | PR-PARITY | pending |
| push | 49432424358 | COREAO STANDARDIZER | in progress |
| push | 49432424457 | NULL OPTIMIZER | success |
| push | 49432424507 | BRITISHISH FAIR | success |
| push | 49432424334 | HEXADI | failure |
| push | 49432424458 | LADDERDI | queued |

Combined commit status returned an empty statuses array; this is not PASS.

## HEXADI blocker
Run 49432424334, job 152160791596, step 3 failed:
HEXADI_BOOT|HOLD|offline_pinned_archive_not_staged

The log identifies Install-HexaDiPowerShell.ps1 line 15 in a source
directory named for 852dcfd. This is supporting provenance, not an
independent full checkout digest. Fifth and sixth lane tests were skipped.
The source download step succeeded; hosted workflow execution therefore
does not demonstrate an offline end-to-end environment.

The offline bootstrap refuses to proceed without a staged pinned archive.
Do not restore live download, substitute a version, waive digest checking,
or label skipped tests as passed. Operator-provisioned authenticated
archive and approved native offline environment remain prerequisites.

## Qualification disposition
All seven targeted LADDERDI migrations have source and runner paths,
but their native execution receipts remain unverified in this observation.
Reconcile exact checkout identity, test receipts, source hashes, toolchain
provenance and offline custody before promotion. Preserve earlier snapshots.
No workflow changes, merge, deletion or release authorization.

RELEASE HOLD.
