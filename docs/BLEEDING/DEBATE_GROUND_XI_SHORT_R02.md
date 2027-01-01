<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# GROUND XI SHORT R02: operator terminology and prospective grounding route

Operator correction, scoped to the GROUND XI local evidence lifecycle. Entry HEAD 36f1e94e765245844ba815b3915b2c1eb9104acf, tree e568d57c86d71875586baad95d8a8b0b2d4a9374; PR 703 open, draft, unmerged. [Qualification R01](DEBATE_GROUND_XI_QUALIFICATION_R01.md) blob c6ee8059eeb3b23b06e5bcf4c997912c1835094d and [R01 standalone fixture](../../tests/BIOFIZZ_DEBATE_GROUND_XI_R01_test.cpp) blob 287a637594b9eeb4f99d6206e84e43279e4dcc0e remain unchanged.

## Explicit correction

In this context use SHORT instead of local HOLD. A SHORT's sole forward handling route is GROUNDING. The operator describes this as GROUND finding a Wu even if GROUND was not thought available. Preserve exact spelling Wu, without assigning it an invented formula, physical mechanism, identity or automatic retry semantics. This is project-local terminology and routing intent, not a claim that every physical electrical short reaches earth ground; real faults can occur between other conductors and must not be intentionally grounded to test this analogy.

## Prospective interpretation (author proposal, not frozen)

| R01 local situation | Prospective local display | Sole handling route |
| --- | --- | --- |
| Missing ticket or content | SHORT / MISSING | GROUNDING |
| Observation or current tick outside allowed interval | SHORT / TIME | GROUNDING |
| Uncertain commit/readback or recovery state | SHORT / UNCERTAIN | GROUNDING |
| Capacity exhausted or trusted anchor unavailable | SHORT / RESOURCE or TRUST | GROUNDING |

GROUNDING means dispatch the original reason, source binding, presence, expected/observed witnesses and prior-state evidence to GROUND XI custody for reconciliation or explicit unresolved quarantine. Do not force arithmetic cancellation, invent a missing ground witness, reconstruct absent input, consume a ticket, republish a receipt, choose a new generation, or bypass independent review. If the grounding destination cannot be verified, keep SHORT active, retain the original evidence and record grounding unavailable; the route obligation remains GROUNDING, not a successful grounding event. No new twelfth position or additional logical gate. Wu semantics and any actual state machine still require explicit definition and qualification.

R01 REJECT reasons (malformed, binding, replay, reserved, content) and CANDIDATE ONLY remain distinct. Do not change precedence or translate every REJECT into SHORT. Historical HOLD records and the repository-wide release and qualification HOLD under [AGENTS](../../AGENTS.md) and [STANDARD/1](../STANDARD.md) remain literal and effective. A local SHORT label never weakens a HOLD gate, grants authority, or changes any test result. No executable source or prior packet changed; no new cases or native execution.

Entry workflow snapshot: 5 success, 3 failure, 3 unfinished; reviews, threads and discussion empty. Preserve all 36 lots, 64 BLEEDING vectors, 24 NOP-CX vectors, R01 33 receipt cases and 63,170 coordinated challenges, all prior unresolved gates and independent acceptance 0/36. Native MSVC NOT_TESTED, independent PENCE and durable recovery pending. Full first-party root grant applies to this original supplement. No merge, release, self-approval or new protocol freeze. Failure never becomes policy. Chosen, never assumed.
