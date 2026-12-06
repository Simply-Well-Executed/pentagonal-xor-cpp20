<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# CROSSBIND exact cross-model identity and scope

Baseline a665e2ffb8cd86622eba16393e22d55c1a8622c5; PR #395. EXPLORATORY; native NOT_TESTED; release HOLD.

[Implementation](../shared/crossbind.hpp) preserves nine nonzero coordinates: mechanism, revision, protocol, discovery, baseline, candidate, scope, qualified history-head reference, custody generation. Exact equality uses a nine-bit diagnostic mismatch mask, not a hash or similarity score. Four domain-tagged receipt records require distinct source and review IDs across the bundle, distinct author and reviewer within each record, and explicit review. These are structural constraints, not authentication.

## Source crosswalk

- WINKLE: select the exact mechanism/revision/protocol from the existing registry; compare selected source and review receipts. The source receipt is a snapshot reference, not a replay-verified append-only history head.
- DEKTANA: reconstruct discovery/baseline/candidate/scope from the canonical key; check actual cycle key and inspect domain receipts. Requested scope must be nonempty and contained in the pass mask; the existing full ten-domain PASS rule remains mandatory.
- SCAFFOLD: explicit exploratory mapping claim_id=candidate, revision_id=mechanism revision, protocol_id=protocol. Recompute REVIEW from module and demonstrated prerequisites; independent practice required. This mapping requires independent semantic approval.
- INTEGRITY: compare observation and discovery keys to DEKTANA key; recompute INSPECT; compare receipt to INTEGRITY source receipt and WINKLE checkpoint receipt, and WINKLE generation to canonical generation. The checkpoint/INTEGRITY receipt equality is a proposed common-ID convention, not an established universal mapping.

inspect reports structural MATCH only. bind checks available source fields and retains source_hold and source_mismatch masks separately from receipt diagnostics. It cannot promote beyond HOLD or CONFLICT: fields not represented in original records require reviewed crosswalks, authenticated provenance and chain replay. No retry or execution authorization. No durable storage or automatic mechanism selection. No alteration of prior records. Actual independent review, source authentication, binding of all domain receipts to source bytes, and native MSVC execution remain HOLD.

## Nine source regression fixtures

X01 exact structural equality; X02 each of nine single-coordinate mismatches; X03 missing identity; X04 wrong namespace; X05 stale history reference against actual selected WINKLE registry; X06 stale generation against LANDING; X07 scope containment including empty/out-of-range input; X08 duplicate receipt and self-review rejection; X09 structural match cannot authorize execution or promote unverified source binding. Distinct constexpr functions and static assertions; not compiled in this session.

No external dependencies or workflows. Existing mathematical models, parent PR #394 and custody records unchanged.
