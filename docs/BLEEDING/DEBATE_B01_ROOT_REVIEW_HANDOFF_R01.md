<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# PR703 front-page custody and B01 root review handoff R01

Entry PR703 HEAD 38cacfcad3aac471f8f9f3bcf90f3dd95edf5e8d, tree 4c71b1c5104627473cee5f84956e52900b9b364d. Open, draft, unmerged. User instruction in chat: "I approve, please proceed". Scope interpreted as authorization to continue author work and replace the nearly full PR description with a concise index, retaining its original contents. Not an independently attributable L01/L03 review, oracle freeze, native acceptance, or release authorization. GitHub review list empty at entry. No independent reviewer or decision fabricated. The original [PR description snapshot](PR703_DESCRIPTION_ARCHIVE_R01.md) is retained verbatim as returned by GitHub (65,340 JavaScript UTF-16 code units; Git blob e5fb140f212ad531b6bcc838d6baa3b4d5b727eb); full grant sidecar is this document for the first-party snapshot only, external references retain their original rights. Historical claims remain historical. No original lot, source, corpus, dependency or gate is modified. 0/36 accepted, release HOLD.

## Next admissible review

| Item | Exact entry blob |
| --- | --- |
| [L01 specification](DEBATE_L01.md) | 04c2bea0e7cb679328f6767cf0e778b1a171b627 |
| [L03 specification](DEBATE_L03.md) | 871008c134a63dd9dec77377ecdfb278381b96c8 |
| [L01 reference](../../shared/BIOFIZZ_DEBATE_L01.hpp) | 469a0c12a386df0deb3392183bbd0723e3e09ac0 |
| [L01 fixture](../../tests/BIOFIZZ_DEBATE_L01_test.cpp) | e8d4576f512ed34a63ca7ca55cfd33f720ccce99 |
| [L03 fixture](../../tests/BIOFIZZ_DEBATE_L03_test.cpp) | d19b9aeeeb5e048f3ef6c513d0804b467e6a464c |
| [Runtime fixture](../../tests/BIOFIZZ_DEBATE_B01_ROOT_RUNTIME_R01_test.cpp) | b14ed99d612376a2fde42f0be4a30ed43b26162c |
| [Author runtime corpus](DEBATE_B01_ROOT_RUNTIME_R01.tsv) | 66155503367df0b36f741b3837dd9b2142e9a686 |

Review L01 and L03 separately against [PE32](PE32.md), [PE32+](PE32_PLUS.md), [contract](CONTRACT.md), [qualification](QUALIFICATION.md), [STANDARD/1](../STANDARD.md). A valid token is not a real PE selector, source authentication or execution permission. L01 zero is distinct from missing and empty; L03 one is distinct from every nonzero unknown value and null; PE32+ role is literal AMD64 only in this profile. The shared decoder is not two independent implementations. An independent reviewer must verify the exact sources, assumptions, examples and limitations, prepare fresh post-build cases without using candidate outputs as expected results, and preserve dissent and withdrawal. Do not amend the frozen corpus. Native host authorization, pins and aggregate admission must precede execution; no fallback compiler, network, auto-retry, or new CI.

## New transport challenge preparation (author-only)

24 explicit argument vectors challenge the runtime CLI independently of its 1,308 logical rows. Each JSON-style array below denotes a list of exact individual strings, not a shell command; empty strings and trailing spaces must survive the runner. Compare actual process exits only after separate approved execution. Exit 10 wrong argument count, 11 invalid format or expected-kind range, 20 wrong expected classification, 0 correct expectation. All 24 expectations matched a fresh same-author specification transcription (exit counts 0=7, 10=2, 11=13, 20=2). This is not C++ execution or proof of a runner preserving arguments. Counterpoint: process wrappers can silently drop empty arguments or alter trailing spaces; retain raw argument boundaries and do not treat a transport rejection as a selector result.

| Case | Exact argument list (excluding executable) | Expected exit |
| --- | --- | --- |
| T01_ZERO | `["0000000000000001","0000000000000001","30000000","1","FFFFFFFFFFFFFFFF"]` | 0 |
| T02_FEWER | `["0000000000000001","0000000000000001","30000000","1"]` | 10 |
| T03_EXTRA | `["0000000000000001","0000000000000001","30000000","1","FFFFFFFFFFFFFFFF","X"]` | 10 |
| T04_EMPTY | `["","0000000000000001","30000000","1","FFFFFFFFFFFFFFFF"]` | 11 |
| T05_SHORT_PRESENCE | `["000000000000001","0000000000000001","30000000","1","FFFFFFFFFFFFFFFF"]` | 11 |
| T06_LONG_PRESENCE | `["00000000000000001","0000000000000001","30000000","1","FFFFFFFFFFFFFFFF"]` | 11 |
| T07_LOWERCASE | `["0000000000000001","0000000000000001","30000000","1","ffffffffffffffff"]` | 11 |
| T08_NEGATIVE | `["0000000000000001","-000000000000001","30000000","1","FFFFFFFFFFFFFFFF"]` | 11 |
| T09_PREFIX | `["0000000000000001","0000000000000001","0x300000","1","FFFFFFFFFFFFFFFF"]` | 11 |
| T10_SHORT_BYTES | `["0000000000000001","0000000000000001","3000000","1","FFFFFFFFFFFFFFFF"]` | 11 |
| T11_LONG_BYTES | `["0000000000000001","0000000000000001","300000000","1","FFFFFFFFFFFFFFFF"]` | 11 |
| T12_INVALID_NIBBLE | `["0000000000000001","0000000000000001","3G000000","1","FFFFFFFFFFFFFFFF"]` | 11 |
| T13_KIND_RANGE | `["0000000000000001","0000000000000001","30000000","5","FFFFFFFFFFFFFFFF"]` | 11 |
| T14_KIND_LONG | `["0000000000000001","0000000000000001","30000000","01","FFFFFFFFFFFFFFFF"]` | 11 |
| T15_KIND_EMPTY | `["0000000000000001","0000000000000001","30000000","","FFFFFFFFFFFFFFFF"]` | 11 |
| T16_WRONG_KIND | `["0000000000000001","0000000000000001","30000000","2","FFFFFFFFFFFFFFFF"]` | 20 |
| T17_WRONG_NULL | `["0000000000000001","0000000000000004","4E554C4C","1","FFFFFFFFFFFFFFFF"]` | 20 |
| T18_MISSING | `["0000000000000000","0000000000000000","FFFFFFFF","0","FFFFFFFFFFFFFFFF"]` | 0 |
| T19_LENGTH_MAX | `["0000000000000001","FFFFFFFFFFFFFFFF","30000000","4","FFFFFFFFFFFFFFFF"]` | 0 |
| T20_PRESENCE_MAX | `["FFFFFFFFFFFFFFFF","0000000000000001","30000000","4","FFFFFFFFFFFFFFFF"]` | 0 |
| T21_ONE | `["0000000000000001","0000000000000001","31FFFFFF","2","0000000000000000"]` | 0 |
| T22_NULL | `["0000000000000001","0000000000000004","4E554C4C","3","8000000000000000"]` | 0 |
| T23_PREFIX_NOT_NULL | `["0000000000000001","0000000000000003","4E554C4C","4","FFFFFFFFFFFFFFFF"]` | 0 |
| T24_SPACED | `["0000000000000001","0000000000000001","3000000 ","1","FFFFFFFFFFFFFFFF"]` | 11 |

## Unapproved review record

For each root separately: record lot, candidate HEAD/tree, exact source/corpus blobs, reviewer identity and independence/conflicts, approval scope, reviewed expectations, post-build corpus identity, x86/AMD64 source and binary hashes, native runtime receipt links, effective toolchain flags and versions, actual peak memory/aggregate admission, rights/PENCE, accessibility, findings/dissent, UTC ZULU decision time and disposition. No values are filled by this author on behalf of a reviewer. L01: HOLD; L03: HOLD. If either remains HOLD, only its admissible preparatory work may continue. L05 requires both root acceptances. L02/L04 formal work requires its respective root. Do not promote dependent work via front-page checkmarks.

No native compilation or execution, no new executable source, no performance or measured memory claim, no PENCE approval. Preserve exact pin requirements, ALONZ WIDE64, 4GiB aggregate and 4096-byte pages. All prior failed checks remain evidence. Textual statuses; actual assistive review pending. Release HOLD.
