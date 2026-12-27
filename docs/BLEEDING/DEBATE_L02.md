<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# BLEEDING B01 / L02 P0-V: DEBATE zero and absence challenge packet

Status: PREPARATION / dependency HOLD, not accepted. Source revision 336a4f3626170f16522c19f31877cf0991a89ce9. L01 author header blob 469a0c12a386df0deb3392183bbd0723e3e09ac0. The existing [PE32 station](PE32.md) requires L01 acceptance before L02 evaluation for acceptance. GitHub review query for PR 703 returned no review submissions at this source snapshot. Do not interpret the user's instruction to proceed, this author's analysis, or any CI success unrelated to the new fixture as independent approval. This packet prepares the oracle and runs bounded author-side model checks only; L02 formal execution/acceptance is blocked. L03 remains independent.

## X1 ASSERT: predeclare the expectations

Authority: [CONTRACT.md](CONTRACT.md) and frozen [VECTORS.tsv](VECTORS.tsv) (blob 1129bfa4adcf73ff2b506472280fbd6ce37da49f). Do not infer a default operand from source bytes. The literal ZERO token must survive decoding, display and extraction as a present zero. ABSENT means HOLD/NO_REQUEST; EMPTY and malformed tokens REJECT/BAD_REQUEST. With valid role records, ONE means MATCH_1, explicit NULL means PAIR_ONLY and no member selected. An extra right slot with literal ZERO is REJECT/EXTRA_SLOT even when left matches. With missing left member or missing proof, hold; preserve output and source witnesses. A prior accepted key must not be returned as the current result.

| Frozen case | Input challenge | Expected |
| --- | --- | --- |
| Z01 | Explicit 0, left exact, right absent, binding OK | MATCH_0 / LEFT |
| G01 | No request, both slots present | HOLD / NO_REQUEST |
| G02 | Present empty | REJECT / BAD_REQUEST |
| G04 | Numeric 2 | REJECT / BAD_REQUEST |
| Z03 | Explicit 0 and both slots populated | REJECT / EXTRA_SLOT |
| Z04 | Left wrong Magic | REJECT / PROFILE |
| Z15 | Missing binding | HOLD / NEED_PROOF |
| O01 | Explicit 1, right only | MATCH_1 / RIGHT |
| N01 | Explicit NULL, both correct | PAIR_ONLY / NONE |
| N03 | Explicit NULL, missing right | HOLD / NEED_MEMBER |
| N18 | Explicit NULL, missing right with conflicting binding | REJECT / CONFLICT |

## X2 CHALLENGE: no shared expected-value implementation

The separate native fixture uses ASCII octet constants and explicit literal expectations rather than calling the candidate to compute its own answer. The frozen expected population is:

| Family | Number | Expected |
| --- | ---: | --- |
| All possible one-octet tokens | 256 | one ZERO, one ONE, 254 invalid |
| All single-position substitutions of NULL | 1020 | invalid (4 * 255) |
| Exact NULL | 1 | null_operand |
| Present length 0,2,3,5,UINT64_MAX with fixed bytes | 5 | invalid |
| Missing length 0,1,4,UINT64_MAX with fixed bytes | 4 | one missing, three invalid |
| Unknown presence tags 2 and UINT64_MAX | 2 | invalid |
| Valid logical 0 or 1 with poisoned unused storage | 2 | ZERO or ONE |

Total 1290 cases: two ZERO, two ONE, one NULL_OPERAND, one MISSING, 1284 invalid. Every case checks display, extraction and sentinel preservation on nonnumeric inputs and named fields of the original token. This is not an exhaustive enumeration of all possible four-byte tokens or all 64-bit metadata. The C++ test is authored only, no compilation or runtime reported. Char octet and ASCII assumptions are asserted. No PE slot comparator is implemented in L01 or this fixture; the source contract remains authoritative for those later lots. No attempt to claim end-to-end no-mutation of a nonexistent selector.

Three explicit fault models for review: Boolean conversion conflates 0 with false; prefix matching admits a malformed multi-byte token; default numeric initialization converts missing into a zero. G01/G02 and the mutation families challenge these distinct mistakes. A valid token alone cannot authenticate a source or choose an image. The L01 orbit witness is a different namespace function: zero residual is an observation, not a request. The 9-point synthetic grid is not statistical inference. The original NOP-CX optional query plane remains scoped to explicit NULL and eligible HOLD reasons; missing or invalid requests do not authorize queries. No HELPER-C reply establishes acceptance.

## X3 RECONCILE: author-side results and limits

A separately written orchestration model of the ordered contract was compared to the literal frozen outcomes, reasons, keys and selected fields of G01-G06, Z01-Z18, O01, N01, N03 and N18 (28 records): 28/28 match; 5 HOLD, 20 REJECT, 1 MATCH_0, 1 MATCH_1, 1 PAIR_ONLY. These checks are on a transcription of the specification, not the repository selector. The original vector bytes are unchanged. A separate direct transcription of the exact L01 token decoder was compared to all 1290 literal byte-family expectations: zero discrepancies. It was not native C++20 execution. Both checks are performed by the same assistant/author; independent preparation and execution must be verified by a separate reviewer, who may reject this packet or replace its proposed corpus with a new revision-bound corpus.

Required later receipts: exact L01 review approval; independent expected-case review and freeze; actual native MSVC x86 and AMD64 executions of this test and L01 test; effective flags, source and binary hashes, runtime input and aggregate admission evidence; independent PENCE and approval. Later comparator lots must exercise original slots and output sentinels. CMake 3.30.0, PowerShell 7.7.0, existing MSVC-only and no outside libraries, no STD/POSIX core, ALONZ/WIDE64, 4 GiB aggregate and historical CPU boundaries unchanged. No new tool or workflow, build target, original dependency edge, release or source policy. No measured performance claim. Accessible text/reason labels; actual accessibility review pending. No new literature or market-data ingestion in this lot; the [research crosswalk](DEBATE_INDEX_R01.md) remains the queue for subsequent review.

Disposition: L01 author packet remains IN_REVIEW proposed; L02 challenge preparation delivered, formal acceptance HOLD; 0/36 independently accepted; L03 may be authored without waiting for L01. Freeze no new acceptance protocol without review. Preserve prior failures, old receipts and exact identities. Release HOLD. Root grant covers new first-party material only; independent PENCE pending.
