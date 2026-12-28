<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# B01 POSH / GLONASS diagnostic R01

Same-author evidence acquisition and proposed review controls only. Entry HEAD 248ec8ccababfb271ea6c42c76c642c35d083004, tree 87553cd0db6abf58c7cbe0760c3fcdb5ed31c819; PR 703 open, draft, unmerged. No independent reviewer submissions, inline threads or discussion at entry. No mutation of inherited source, legal terms, gate, fixtures or dependency graph. [Prior gate evidence](DEBATE_B01_GATE_EVIDENCE_R01.md), [AGENTS](../../AGENTS.md), [STANDARD/1](../STANDARD.md), [qualification](QUALIFICATION.md). Not a new lot, independent PENCE decision, native receipt or oracle freeze.

## X1 ASSERT: isolate POSH exact comparison failure

| Exact input | Entry Git blob |
| --- | --- |
| [Root LICENSE](../../LICENSE) | cb3bd41a4da3c784be3c3367db3272f4b6a7e693 |
| [Pinned 0BSD reference](../../LICENSES/text/0BSD.txt) | 0b8ae762b2405a862d8592c5ff2799a1bd9c43e0 |
| [License verifier](../../ci/Assert-LocalLicenseRegistry.ps1) | 4e7316b81e4bf1c3f39220ec248c4cd0671e6438 |
| [LOCK.tsv](../../LICENSES/LOCK.tsv) | 3245f9e9a33337ad255c8a3d50a4dce3fb859b17 |
| [.gitattributes](../../.gitattributes) | 7965ef3d45083fc5fe04c2f6cdf49b4fd8c592f6 |
| [Registry guidance](../../LICENSES/README.md) | 8014b0e1680ba70c9efb6f96159e9501164c52d8 |

Root, pinned reference, gate, lock and attributes also have these same blob identities at original BLEEDING planning base 6d92a93ed66be95058f546e34b479cb2a38bae0b. LOCK binds the reference to spdx/license-list-data commit 31ba1a50e5397e00a304dbadc76531740e89ee48, text/0BSD.txt, matching local blob. The current gate reads strict UTF-8, checks the placeholder and two LF characters at lines 77-80, substitutes its hard-coded copyright notice at line 82 and tests ordinal equality against decoded root bytes at line 85. Failure at line 86 is reproduced by exact text comparison. No normalization or license alteration.

The gate's line 78 expects the email token without the mailto: prefix. The root first line contains the same email token with the seven ASCII bytes mailto: prefixed. All other notice text agrees under that single explicit substitution. Gate-generated expected text is 662 UTF-16 code units (663 UTF-8 bytes); actual root is 669 code units (670 bytes). The first differing zero-based UTF-16 position is 36 because the two strings share the leading letters mail; this is a string-comparison position, not a unique edit alignment. Semantic difference: one seven-byte prefix in the copyright notice.

Retrieved both Git blobs as base64 and decoded bytes without normalization. Root has 670 bytes, reference 643; notice before first LF has 61 versus 34 bytes; both have five LF and zero CR. The remaining 609 bytes starting at the first LF are byte-for-byte identical, including permission/disclaimer and terminal LF. This is a source-bound comparison, not a legal opinion or independently verified license admission. Current .gitattributes marks LICENSE and LICENSES/** -text. Registry README contains both older and newer notice descriptions; preserve the contradictory historical text rather than choosing a new authority by assumption.

Latest entry [Checks license job](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/52208507989/job/161446688061) reports actual root_license_differs_from_standard_0BSD at 2026-12-28T02:19:10Z and exit 1. This confirms the observed stop. The exact text mismatch is isolated; actual license qualification remains HOLD.

## X2 CHALLENGE: separately scoped POSH correction proposal

Review candidate only: align the verifier's single fixed copyright-notice literal to the actual approved root notice (including the seven-byte prefix), not the other way around. Keep strict UTF-8, pinned reference/lock verification, exact ordinal comparison, full grant, failure reasons, reference-set validation and no-network rule. Do not derive expected notice dynamically from the root, remove the assertion, use a permissive regex, strip prefixes or normalize content. Dynamic derivation would eliminate the independent fixed-notice constraint. Independent rights/policy review and explicit authorization must precede any change; the present increment does not apply even this narrow candidate.

Same-author ordinal comparison model on the exact retrieved texts: eight cases, eight expected outcomes. These are diagnostic cases, not new BLEEDING vectors or PowerShell/native execution.

| Comparison | Expected and observed model result |
| --- | --- |
| Existing fixed notice against current root | REJECT |
| Proposed fixed notice against current root | MATCH |
| Proposed fixed notice against old notice | REJECT |
| Changed grant word (any purpose to one purpose) | REJECT |
| Additional condition appended | REJECT |
| LF replaced with CRLF | REJECT |
| Terminal LF removed | REJECT |
| Extra notice space | REJECT |

This does not test every check in the actual PowerShell verifier. Before adoption require an independently frozen expected literal, separate positive and negative temporary workspaces, exact before/after hashes, native offline PowerShell 7.7.0 execution of the entire unchanged-strength gate and its HEAD/TAIL checks, preservation of prior failure receipts, and independent PENCE. The verifier and LOCK contain older PREFERRED/REVIEW/vendor policy categories; current POSH exact-0BSD-only admission supersedes older approval classifications. Inventory integrity is not component approval. Reconciliation of those categories is a separate review, not implied by this notice correction.

## X3 RECONCILE: GLONASS diagnostic boundary

[Previous exact-head push compiler log](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/52193450799/job/161402886533) at 2026-12-28T00:27:10Z reports C2143 and C2059 before constant at shared/GLONASS_REVERSE_01.hpp(9,39) while compiling BIOMIZZ_C7_test. The exact header blob 1d7831850f1cbe255409984b8f7bec8bd7a260ea is unchanged from the original planning base. Column 39 of line 9 is the D starting DOMAIN in the scoped REASON enum. Four exact DOMAIN token occurrences at lines 9, 25, 27 and 107. The other diagnostics follow this declaration failure, but not all errors are proven cascading.

Exact inspected paths include tests/BIOMIZZ_C7_test.cpp 10abca032356fe759991558950abe165ec9cc0a6, tests/slackline_test.cpp b5d4b2e712ac6a486a256a9a13b9046a6f489e07, shared/GLONASS_REVERSE_02.hpp f2081562a709438b19823bee4771717f292e3013, shared/JEWLIESTLONSTAR.hpp 148cfe2e941397e3fc38a980f87c745c33d1776f. The header directly includes the last two. A broader recursive include traversal exceeded the connector call limit; full include graph and preprocessed translation unit are not available here. A numeric macro replacing DOMAIN is consistent with the reported token error, not yet observed. Other possible causes include prior malformed declarations, forced includes or command-line definitions. No macro origin claimed.

Proposed offline native diagnostic protocol (not executed):

1. Obtain the exact failed target's generated project, effective compiler command including response files, include directories and ordering, forced includes, macros, SDK/MSVC hashes, working directory and architecture. Preserve the original source tree and logs. Compare event merge candidate with head separately.
2. In a separate bounded workspace reproduce the original invocation first, with native Windows MSVC C++20 and declared target width. Capture the first error, /showIncludes output and separate preprocessor-only /P output retaining line directives. Keep effective macros and forced includes. Do not alter the source, reorder includes, introduce an alternate compiler or suppress diagnostics. A preprocessing run is not compilation.
3. Locate the exact expanded token at the enum declaration and all four usages, compare original and expanded spelling, resolve any macro origin to pinned SDK/header or command-line evidence. If expansion remains DOMAIN, reject the macro hypothesis and inspect prior syntax and actual command. If it is replaced by a constant, prove the origin before proposing a repair.
4. Independently review any future rename or macro isolation proposal against every use, enum numeric compatibility, public API, original flat ASCII protocol, signed residuals, invalid input and lock/admission semantics. Do not globally undefine a macro or change serialized fields by assumption. Reproduce the original first failure and require separate x86 and AMD64 native regressions before adoption.

Original header's synthetic fixture claims partition 8+1 with left 336, right 0, cross 204, total 540, and codec/replay checks. These are existing fixture expectations, not newly executed results. Preserve [original STATE_SAVE description](../GLONASS_REVERSE_01.md), original bytes, exact arithmetic and wire format. No CLEAN_FOLD/NEAT_FOLD optimization proposed. Compiler root cause remains HOLD.

## Exit and scope

Entry run census at initial fetch: five successful, three failed (EXCITE, HEXADI, LADDERDI), three unfinished (Checks and two PR-PARITY runs). Entry Checks later returned failed license_custody and source_guard (actual same historical Python path in job 161446688107), failed triforce step, successful INCEPTION/openbsd and unfinished reelnative. Both parity jobs still unfinished at inspected snapshot. No rerun or pin change. Prior complete census of 3968 paths excluding ledger, 2096 exact matches, 1810 missing path rows and 62 unmatched identities remains bound to its own tree; not recounted here.

Preserve all 3 projects, 6 stations, 6 batches, 36 lots, 57 edges, 64 BLEEDING vectors, 24 NOP-CX vectors, 15 attachments, 30 references and 45 CROWN obligations. 28 journal candidates remain unverified; IP1/IP2 historical 333/366; INTRIGUE exclusive at previous snapshot not refreshed. No STATISTA data, NOP-CX networking, dependency or production change. L01/L03 independent decisions and R02 review/oracle freeze remain outstanding; L02/L04 formal evaluation HOLD; L05 blocked. Independent acceptance 0/36.

Native Windows MSVC C++20, offline, x86 and AMD64 separate receipts, no outside libraries or STD/POSIX core, ALONZ/WIDE64, exact rational and ties-to-odd where applicable, CMake/CTest 3.30.0, PowerShell 7.7.0, aggregate 4 GiB including restart overlap, 4096-byte pages, i486 research/i586 reviewed fallback, TARGETTING R12/PRECISE R13 unchanged. No native execution, memory measurement or accessibility review performed. Existing root grant carried in this first-party record; independent PENCE HOLD. No license conversion, gate patch, source patch, merge, approval or release. Failure never becomes policy. RELEASE HOLD.
