<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# NORP SHUNT VISTA R03: five BUS identities

Operator-designated project-local nomenclature supplement. Entry HEAD 50530539680b81bb8c8668cbbc931640d67ddbf0, tree 330caa351e5a63a0d19da4d09d86906b2d33a6d3, PR 703 open, draft, unmerged. Preserve [FLIGHT R01](DEBATE_NORP_FLIGHT_R01.md) and [SHUNT R02](DEBATE_NORP_SHUNT_R02.md) (R02 blob 5f8e77873ac44c923374bda80474a2a658679f9c). This record adds identifiers only, not a new execution protocol.

## Explicit mapping

| NORP SHUNT identifier | Role | BUS designation | Logical role |
| --- | --- | --- | --- |
| VISTA^4 | PURPLE | 1 XOR | XOR |
| VISTA^34 | PROXY | 2 XOR | XAND |
| VISTA^8 | ALIGATOR | 3 XOR | AND |
| VISTA^9 | CHILD | 4 XOR | OR |
| VISTA^2 | CROCODILE | 5 XOR | NOP |

The VISTA identifiers and role names are explicitly supplied by the operator; BUS and logical roles are carried from R02. Preserve exact spelling and order; do not interpret the superscript as an exponent, truth mask, decimal row address, instruction count or new computational operand without separate definition. For example, VISTA^8 names ALIGATOR; the numerical equality with the illustrative R02 AND mask 0x8 does not establish a general mapping rule. Scope is NORP SHUNT only; other historical VISTA namespaces remain intact. COREAO remains the named TOTAL/SUM join of ALIGATOR and CROCODILE. No sixth BUS inferred.

## Evidence and limits

Five distinct labels, five distinct named roles; textual mapping checked against R02 role sequence. No change to arithmetic B+(C-D), unresolved crosshair (3a) XOR (3b) vs a+b, decismile n=x, XAND implementation, R02 truth-mask counterexamples, frozen experiments or gate behavior. Native MSVC NOT_TESTED; CLEAN_FOLD equivalence and NEAT_FOLD performance not established. No code or new test population. Accessibility: text labels independent of color; actual assistive review pending. Full first-party root grant retained; independent PENCE pending. [AGENTS](../../AGENTS.md), [STANDARD/1](../STANDARD.md).

Entry workflow snapshot: 5 success, 3 failure, 3 unfinished; no review submissions, threads or comments. All previous POSH, GLONASS, HEXADI, OCTANE and independent-review HOLDs retained. No dependent lot advanced; 0/36 accepted; original 3 projects, 6 stations, 6 batches, 36 lots, 57 edges, 64 BLEEDING vectors, 24 NOP-CX vectors, research and attribution inventories unchanged. No new license, gate, policy or release. Failure never becomes policy. Chosen, never assumed.
