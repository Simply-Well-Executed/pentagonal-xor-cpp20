<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# B01 DEBATE root-review preflight R01

Same-author preflight only; independent approval and oracle freeze HOLD. Entry HEAD ce1c1e1fa7fa28dd59efd1368eee45e7b89fae2d, tree bfea649b942f2c02b32d07146525a0d8e5b9128b. No lot advanced, no independent review represented, no code or original corpus edited. This is a separate evidence record, not a 37th lot. Scope: L01/L03 root readiness and L02/L04 preparatory-oracle limits. Authority: [contract](CONTRACT.md), [qualification](QUALIFICATION.md), [lot register](LOTS.tsv), [vectors](VECTORS.tsv), [STANDARD/1](../STANDARD.md), [AGENTS](../../AGENTS.md).

## X1 ASSERT: exact review inputs

| Path | Entry Git blob |
| --- | --- |
| [L01 packet](DEBATE_L01.md) | 04c2bea0e7cb679328f6767cf0e778b1a171b627 |
| [L01 reference](../../shared/BIOFIZZ_DEBATE_L01.hpp) | 469a0c12a386df0deb3392183bbd0723e3e09ac0 |
| [L01 test](../../tests/BIOFIZZ_DEBATE_L01_test.cpp) | e8d4576f512ed34a63ca7ca55cfd33f720ccce99 |
| [L02 packet](DEBATE_L02.md) | f60bc9c4f4ff4d5d851ec18c739d7b33798c3682 |
| [L02 test](../../tests/BIOFIZZ_DEBATE_L02_test.cpp) | 4eddc21f54f8b4c4a24796ed2a4c01badf459b05 |
| [L03 packet](DEBATE_L03.md) | 871008c134a63dd9dec77377ecdfb278381b96c8 |
| [L03 test](../../tests/BIOFIZZ_DEBATE_L03_test.cpp) | d19b9aeeeb5e048f3ef6c513d0804b467e6a464c |
| [L04 packet](DEBATE_L04.md) | 9e9baeef12e0d09ee3edbadcc6899e4eced12048 |
| [L04 test](../../tests/BIOFIZZ_DEBATE_L04_test.cpp) | 4c8f779d24df7ba1dbd19af6ecd4e284bdf2eb81 |
| CONTRACT.md | ee73ad56a4f5e4920bbfc0fb6b2b4880e7490226 |
| LOTS.tsv | 998e0719269c8877e02926a73b8e20989aa75fe2 |
| VECTORS.tsv | 1129bfa4adcf73ff2b506472280fbd6ce37da49f |
| [NOP-CX vectors](NOP_CX_VECTORS.tsv) | 401f270eb6dda9c8443cd2f8ac3032f9fc16d183 |
| [Research crosswalk](DEBATE_INDEX_R01.md) | 953c5438daa7b4bd53a12f2619563dce47f8165d |

PR 703 open, draft, unmerged; review submissions, inline threads and discussion empty at entry. No requested reviewer recorded. L01 and L03 are roots; L02 requires L01, L04 requires L03, L05 requires both. Root author deliveries remain submitted, not approved. A shared reference parser is not two independent implementations. Independent reviewers should check request grammar and extraction, Z01/O01 role semantics, the A01 signed residual and reflection witnesses, and the gap between constructed token evidence and real selector behavior. A valid decoded tag is not a qualified record.

## X2 CHALLENGE: concrete freshness blind spot in L04

Review of the existing L04 agrees predicate shows that it compares disposition, reason, unchanged prior and presence; for positive observations it compares fresh key and role, but not fresh generation or independently attributable result identity. This is a limitation of the synthetic checker, not evidence of a production comparator failure (none exists). The authored fixture uses generation 17 for prior, 18 for good fresh and tests changed prior generation 19. It does not challenge changed fresh generation. Preserve the original fixture and its 171 authored corruption challenges; do not retroactively relabel its results.

Same-author orchestration transcribed the predicate and used the three positive literal rows from VECTORS.tsv. For each row, the good observation was accepted by the transcription, and both a fresh generation changed to 17 and one changed to 19 also passed: six accepted generation-only mutations out of six. The full prior record presented as fresh for O01 also passed, because the prior key and role are exactly O01's key and role. For Z01 and N01 the same full-prior replay was rejected on key/role. Thus one of three full-prior replays passed. This is model-level reproduction of a source-inspection finding, not compiled C++ results. No independent evidence or new formal case IDs.

| Case | Good 18 | Changed to 17 | Changed to 19 | Full prior as fresh |
| --- | --- | --- | --- | --- |
| Z01 | accepts | accepts | accepts | rejects |
| O01 | accepts | accepts | accepts | accepts |
| N01 | accepts | accepts | accepts | rejects |

The two mutation families overlap at O01; do not add them as disjoint populations. A later checker needs a separately supplied expected result identity, resolved source/cohort evidence, explicit fresh-versus-prior comparison, and a changed-result-disposition control. A synthetic generation is not a production protocol: neither equality to a literal 18 nor inequality to 17 establishes real freshness. A real new comparison may have the same key and role as an old one; value equality does not prove or disprove replay. Review the correction design and freeze a new revision-bound oracle before using it for formal evaluation. This preflight does not implement, adopt, freeze or approve that correction.

## X3 RECONCILE: scope and readiness

Parsed original lot and vector registers in author-side orchestration: 36 lots, 57 edges, 2 roots (L01/L03), 64 original vectors. The L02 documented subset and the L04 literal table each contain 28 case IDs. Intersection: G01-G06, Z01, O01, N01 (9). Union: 47 distinct IDs, not 56 independent cases and not 47 executed selector tests. The 17 original rows outside both preparatory subsets are N02, N05-N17, N19, N21, N22. They remain in the original corpus; their evaluation is gated. The 24 NOP-CX vectors are separate. No added formal vector or dependency.

Exact entry workflow read: PR and push events together 5 successful, 3 failed, 3 unfinished. [EXCITE](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/52191915726) failed ordered file/subproject/repository laps; [HEXADI](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/52191910856) failed PowerShell 7.7.0 archive verification; [LADDERDI](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/52191910887) eight failed rung jobs and one successful UnDecaDi job. Failed steps include migration, custody/replay and attestation. [Checks](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/52191915719) in progress at read, INCEPTION successful, source_guard and license_custody failed, triforce/openbsd/reelnative still unfinished in inspected jobs. Both PR-PARITY runs pending. Step summaries only, not a root-cause conclusion or a native receipt for B01. No reruns, suppression, gate changes or promotion. The INTRIGUE PR search returned the Operation ZERO donor alone; no label mutation. IP1/IP2 333/366 remain historical inventory. The 1810 missing attribution paths and 62 unmatched identities are inherited counts, not refreshed by this increment.

Reviewer action (proposed, not a submitted independent review): record reviewer identity, conflicts, exact source bindings, scope, independent derivations and dissent. Independently decide L01 and L03 separately against their own entry/exit requirements. Reject or hold unsupported claims. For L02/L04, verify the expectations and fault model without calling the candidate for expected answers; freeze independently before formal evaluation, with L04 freshness gap addressed in a separately reviewed revision. Require actual x86 and AMD64 MSVC receipts for applicable qualification, exact source/binary hashes, effective flags, input/output custody, aggregate memory and independent PENCE. Use separate run IDs; preserve failures. No review status is implied by this packet or by a passing workflow.

No changes to 3 projects, 6 stations, 6 batches, 36 lots, 57 edges, 64 BLEEDING vectors, 24 NOP-CX vectors, 15 attachments, 30 journal references or 45 CROWN obligations. The 28 unverified journal candidates are still candidates. Statista methodology remains context only; no new data or research verification. Preserve observed/missing/estimated/forecast distinctions, units, population, source and vintage. NOP-CX discovery is separately authorized and bounded; no networking, recursion, retry or automatic permission.

Native MSVC compile/link/CTest and memory measurement NOT_TESTED for this preflight. No new executable source, dependencies, build, toolchain or workflow. Existing Windows x86/AMD64 separate evidence, offline execution, no STD/POSIX core, ALONZ/WIDE64, exact rational and ties-to-odd where applicable, CMake/CTest 3.30.0, PowerShell 7.7.0, aggregate 4 GiB including restart overlap and 4096-byte pages, i486 research/i586 reviewed fallback, TARGETTING R12 and PRECISE R13 unchanged. No optimization proposed; CLEAN_FOLD before NEAT_FOLD remains mandatory when applicable. Textual tables and reasons, actual accessibility review pending. Root grant for this new first-party record only; independent PENCE HOLD. No native qualification, reviewer approval, merge or release.

Exit: 0/36 independently accepted. L01/L03 review remains the next admissible station activity; L02/L04 formal evaluation and L05 implementation remain blocked. This record is a same-author review aid, not an independent oracle freeze or approval. Release HOLD.
