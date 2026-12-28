<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# IDR R01 · Station 05 review

**Eight requests prepared. Zero approvals evidenced. Native execution blocked. Release HOLD.**

Each row covers one profile. Open the Build request first. Its paired Run request requires the actual reviewed outputs of that build. The four /Od requests are diagnostic only. No request authorizes the other phase, another profile, a retry or release.

| Architecture | Optimization | Developer target | Expected Machine / Magic | Build request | Run request |
| --- | --- | --- | --- | --- | --- |
| x86 | /O2 | x86 | 014C / 010B | [Build · pending](x86-O2-Build.request.json) | [Run · pending](x86-O2-Run.request.json) |
| AMD64 | /O2 | x64 | 8664 / 020B | [Build · pending](AMD64-O2-Build.request.json) | [Run · pending](AMD64-O2-Run.request.json) |
| x86 | /Od | x86 | 014C / 010B | [Build · pending](x86-Od-Build.request.json) | [Run · pending](x86-Od-Run.request.json) |
| AMD64 | /Od | x64 | 8664 / 020B | [Build · pending](AMD64-Od-Build.request.json) | [Run · pending](AMD64-Od-Run.request.json) |

## What is fixed

- The [preparation packet](../REVIEW.md) entered this review at commit `f284303dd80ddacb03ac0a305e9291da041839ca`, tree `5d87d4e1eb980fc8e687e4119897f3535b66c7cb`.
- The [native qualification source](../../DEBATE_UNBLOCKEDNCHANGE_IDR_NATIVE_QUALIFICATION_R01.md) remains `d36b1ccbb35234cb0f4e5362d32ab02ffd749c98`. The collector remains Git blob `c9df9f64c973fa0ae1b9279644935929c530bca5`. The ten author-side SHA-256 comparisons in the [packet check](../../../../ci/Test-IDRStation05R01.ps1) detect changes to three source files, the collector, two schemas and four templates. Approved values must come through independent custody.
- Each request has one stable review ID and a proposed first run ID. No ID has been admitted or consumed here. Check freshness before use. A new attempt requires a fresh ID, decision and retained evidence. Keep the original bytes and prior findings.
- All requests retain `_template.status = DRAFT_NOT_AUTHORIZED`. The review fields stay in the private review record when deriving a separate final manifest. The [approval schema](../approval.schema.json) forbids the entire `_template` member. Never supply a request to the collector. Keep host paths, reviewer identities, decisions and receipts off the public branch.

## How to decide each request

1. **Establish authority.** In protected storage, tie the request ID to the preparer, an independent authorized reviewer, the conflict check, exact scope, evidence references, findings, dissent, decision and UTC ZULU time. Missing evidence leaves the decision pending. A matching historical tool hash establishes only byte equality.
2. **Check the common evidence.** Follow the [broker and approval contract](../../DEBATE_UNBLOCKEDNCHANGE_IDR_NATIVE_COLLECTOR_R01.md). Verify source and collector bytes, complete tool and runtime inventory, rights, environment, the seven budget categories, qualified broker and live outer supervisor reservation. Check the aggregate peak against the actual reservation as well as the 4 GiB ceiling. The frozen collector checks the peak against the ceiling and the page count separately. Until independently reconciled, this gap remains open. No direct launch.
3. **Build.** Verify the exact target and optimization above. Exclude binaries and corpus from the Build manifest. Authorize the exact final bytes out of band before execution. Retain the original and runtime fixture outputs separately, including image, Machine/Magic, tool closure, disassembly, imports, stack and trace evidence for review.
4. **Run.** Follow `build_request_id` to the matching Build, then record the actual Build run ID, approved receipt and both executable hashes. Reject a different architecture, optimization, source or retry. Freeze the two unseen same-length messages and expected answers with a separate approved oracle after build. Review the full [corpus](../post-build-corpus.template.json), including empty and 8,194-character arguments, recovery and a common frozen cohort across targets. Issue a separate Run decision bound to the exact final manifest and corpus.
5. **Retain the result.** Use a separate trusted channel for each final manifest digest. Reconcile containment, measured resources, actual argv, case outcomes and child shutdown against original receipts. A missing trace, failed comparison, stale lease or unexplained byte stops the affected operation. Preserve the failure and route resource shortages to GROUNDING. Independent PENCE and release authority remain separate.

## What was checked locally

The read-only check uses Windows PowerShell Core 7.7.0 with the original UTF-8 Git blobs and LF request bytes. It reads the collector as text. It never executes it. From the repository root in that shell, run `./ci/Test-IDRStation05R01.ps1` to repeat the packet checks. It takes no private manifest, invokes no external tools and writes no approvals.

| Check | Observation | Scope |
| --- | --- | --- |
| Collector syntax | 0 parser errors | Parsing only |
| Draft equality | 8 of 8 exact | Original values, proposed scope, nulls, paired Build and review state |
| Full approval schema | 8 of 8 requests rejected | Expected rejection of drafts. No valid host manifest tested |
| Original templates | 4 of 4 rejected | Inventory tested as an approval, corpus against its own schema |
| Isolated phase and target conditions | 8 matched, 16 substitutions rejected | The two original schema conditions in isolation |
| Reference corpus | 42 complete cases accepted for shape | In-memory analysis label only. Both post-build cases remain blank |
| Local inventory | 37 files sampled across 10 of 16 roles | 11 common, 13 per target. Actual loaded closure and approval pending |

A separate local control run from `2026-12-28T06:21:53.6400648Z` through `2026-12-28T06:21:56.1387231Z` rejected 12 altered copies. Each copy changed one item. The cases covered cross-target, cross-optimization and wrong-phase Build references, altered decision, duplicate key, reused ID, source drift, missing marker, diagnostic promotion, wrong Magic, missing request and extra request. The unchanged set passed again. These controls did not alter the original requests.

**Limits.** The reviewer could still encounter a schema-valid unauthorized manifest. This preparation checks a fixed public packet only. No independent decision, live reservation, actual broker, native MSVC Build or Run, ISA or stack measurement, or authenticated receipt was established. Native qualification remains NOT_TESTED. Existing protocols and the 36 planned lots are unchanged. Text labels and linked profile names carry all statuses. Assistive testing and independent PENCE remain pending.
