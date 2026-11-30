<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# TREE PLI/1: native Git CLI evidence

Read-only inventory of a locally available repository. No fetch, checkout, merge,
push, prune, deletion, or installation. Use a complete clone with current refs;
local refs cannot establish the live remote state. Git and PowerShell Core are
required. No hosted runner is introduced.

```powershell
pwsh -NoProfile -File tools/Invoke-TreePli.ps1 -RepositoryRoot .
```

For an already populated origin tracking namespace, explicitly choose both
`-TrunkRef refs/remotes/origin/main` and `-BranchPrefix refs/remotes/origin/`.
This does not fetch. Compare the inventory to the live server separately.

| Gate | Evidence |
|---|---|
| ROOT | merge-base --all |
| TRUNK | merge-base --is-ancestor; rev-list --left-right --count |
| LEAF | rev-parse tree; diff --name-status |
| STEM | for-each-ref --contains (reachability, NOT semantic dependency) |
| EXCHANGE | log --left-right --cherry-mark (patch similarity, not proof) |
| POLARITY | endpoint delta, human review of additions/deletions |
| TSAR | tree identity or explicit reconciliation; no inferred equivalence |
| PENCE | independent rights and attribution review |
| DEKATANA | native regression, not executed by inventory |
| PRUNE | always HOLD; independent authorization and recovery record required |

CVS branch/trunk exchange and SVN leaf/stem/root are project-local review
metaphors, not claims about the implementations of those version control systems.

The inventory freezes the observed trunk and selected namespace and checks them
again before returning. It is not an atomic snapshot or a proof of absence of
concurrent changes. Containing refs do not establish external branch-name
dependencies, protection rules, open PRs or release requirements. Inspect those
separately. Divergent branches stay HOLD even when patches appear equivalent.
A branch with zero unique commits can still hold useful historical names.

No automatic deletion or grafting. Review each candidate against current main,
retain original history and use a separate PR for any necessary recovery.
Native qualification and repository-wide attribution reconciliation remain HOLD.
