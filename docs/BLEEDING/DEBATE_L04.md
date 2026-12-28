<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# BLEEDING B01 / L04 P1-V: right-role oracle preparation

PREPARATION / dependency HOLD. Entry revision 883f5895103926e7a08d8833cfe56dce854640a6. L03 author packet is not independently accepted. PR 703 review submissions, inline threads and discussion comments returned empty at entry. This is preparation by the same author, not independent evaluation, approval, or execution. The expected table must be independently reviewed and frozen before a validator runs candidate behavior. [PE32+ station](PE32_PLUS.md), [lot register](LOTS.tsv), [contract](CONTRACT.md), [original vectors](VECTORS.tsv), [L03](DEBATE_L03.md).

## X1 ASSERT: predeclare right-role expectations

Authority is the immutable original vector blob 1129bfa4adcf73ff2b506472280fbd6ce37da49f, not L03 output. The 28-case subset consists of G01-G06, Z01, O01-O18, N01, N04 and N20. All identifiers refer to existing rows, never a new corpus denominator.

| Existing cases | Expected disposition and reason |
| --- | --- |
| G01 | HOLD / NO_REQUEST |
| G02-G06 | REJECT / BAD_REQUEST |
| Z01 | MATCH_0 / OK / 014C010B / LEFT |
| O01 | MATCH_1 / OK / 8664020B / RIGHT |
| O02 | HOLD / NEED_MEMBER |
| O03 | REJECT / EXTRA_SLOT |
| O04-O09 | REJECT / PROFILE |
| O10-O11 | REJECT / BAD_FIELD |
| O12-O14 | REJECT / RANGE |
| O15 | HOLD / NEED_PROOF |
| O16 | HOLD / STALE |
| O17 | REJECT / CONFLICT |
| O18 | REJECT / BAD_BINDING |
| N01 | PAIR_ONLY / OK / 014C010B8664020B / NONE |
| N04 | HOLD / NEED_MEMBER |
| N20 | REJECT / BAD_BINDING |

Only the explicit one with exact right fields and valid binding can produce MATCH_1. The P0 pair on the right, an extra left slot, invalid request, explicit NULL with one member, and a previously selected RIGHT are distinct challenges. No native pointer width, truthiness, correct Magic alone or low-bit truncation can substitute for the exact role. Contract precedence governs all later adapters. NOP-CX Q05 forbids discovery from ONE; neither the fixture nor a future reply confers authority.

## X2 CHALLENGE: preserve the prior record and challenge the checker

[Standalone preparatory fixture](../../tests/BIOFIZZ_DEBATE_L04_test.cpp) uses the unchanged L01 token grammar, literal outcome expectations and an isolated synthetic observation schema. G03 and G06 use representative malformed token inputs, not a claim that the fixture-label strings are literal token bytes. No new production parser, comparator, ABI, CMake target or authority flag is introduced. The reference table contains case IDs and expected values; actual slot and binding inputs remain in VECTORS.tsv.

An already populated prior comparison is the exact right key with role RIGHT and synthetic generation 17. For each expected result, construct a synthetic good observation with an unchanged prior and a distinct fresh-result presence flag. All cases must reject changed prior generation, key or role; incorrect fresh presence; and changed reason. Positive observations must additionally reject wrong fresh key and role. Each nonpositive observation must reject a stale prior selection presented as fresh. The synthetic generation is an illustrative sentinel, not a production generation protocol. The checker does not verify source bytes, real generation/cohort, structural slot fields, actual PE image provenance or absence of mutation by a real selector; those require independent adapter tests. For nonpositive results, unused fresh storage is not itself a fresh result; the explicit presence indicator is authoritative. A future adapter must not expose stale storage through another output path.

The grammar exercise tests decoded kind, numerical extraction sentinel, and original token fields. Synthetic harness exercises are not evidence that a selector produces any of these results. The fixture has both static and main entry checks; neither was compiled or run in this turn. Expected counts: 28 synthetic good observations, 171 corrupted observations (5 per case, 2 extra per positive and 1 extra per nonpositive). The 28 cases are a subset, not an expanded BLEEDING denominator. The altered observations are checker self-tests, not new formal vectors. All arithmetic constants and control counts use verified unsigned 64-bit types; no narrow arithmetic or rounding. No optimization claimed; CLEAN_FOLD/NEAT_FOLD not applicable to a new isolated preparation fixture.

## X3 RECONCILE: actual evidence and open review

Author-side orchestration compared the independently expressed (but same-author) table with the exact original TSV expected disposition, reason, key and selected role: 28/28 matches; five HOLD, twenty REJECT, one MATCH_0, one MATCH_1, one PAIR_ONLY. No comparator or compiled fixture was executed. The literal expected table does not prove implementation correctness. Independent reviewer must check the expectations against the contract, confirm the source revisions and approve the corpus before formal L04 evaluation. Preserve any discrepancies and dissent; a changed protocol gets a new run identity.

A01 T1 remains a constructed exact orbital residual model, not an empirical satellite sample. The L03 reflection does not reverse PE roles, and observed zero is not a missing datum. Statista methodology remains an applied source reference only; observed, estimated, forecast and missing records retain distinct status, population, units, provenance and forecast vintage. No new literature qualification, original photos or proprietary data. 28 reference candidates remain unverified.

Entry exact-head GitHub run snapshot: PR runs DIAERY and QUADDI NI successful; EXCITE failed (ordered file/subproject/repository laps); Checks pending and PR-PARITY in progress. Push runs BRITISHISH FAIR, NULL OPTIMIZER and COREAO STANDARDIZER successful; HEXADI and LADDERDI failed; PR-PARITY pending. See [entry checks](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/commit/883f5895103926e7a08d8833cfe56dce854640a6/checks), [EXCITE](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/52191168516), [HEXADI](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/52191163918), [LADDERDI](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/52191163964). These run summaries are not root-cause findings or L04 native receipts. Preserve previous failures, IP1/IP2 historical inventories and the INTRIGUE crown (PR search returned only 702). No new label or gate changes. Inherited attribution inventory 1810 missing path rows and 62 unmatched current identities is carried forward from L03, not refreshed here. New first-party contributions carry the complete root grant; independent PENCE remains HOLD.

## Exit and withdrawal

Native MSVC x86/AMD64 compile, link, CTest and memory measurement NOT_TESTED. Existing offline execution, no outside libraries or STD/POSIX core, CMake/CTest 3.30.0, PowerShell 7.7.0, 4 GiB aggregate including restart overlap, 4096-byte page accounting, signed residuals, TARGETTING R12 and PRECISE R13 remain untouched. No CPU baseline, SIMD-free, hardware compatibility, performance or security certification. Accessibility: textual reason names and explicit records, actual assistive review pending. Require separately attributable L03 acceptance, independent oracle freeze, actual native receipts, source and output evidence, PENCE and review before formal L04 disposition. L02 remains gated on L01; L05 remains gated on both roots. No other lot advanced. 0/36 independently accepted, release HOLD. Original three projects, six stations, six batches, 36 lots, 57 edges, 64 BLEEDING vectors and 24 separate NOP-CX vectors unchanged. No inferred approval, no merge.
