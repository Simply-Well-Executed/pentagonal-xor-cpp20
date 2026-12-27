<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->

# Operation ZERO R01: INCEPTION source reconciliation

Base: `980250a2021166c976aeafadf9259e9c8025f1b8`. Issues #424, #457, #472, #700, #701. Release HOLD; native NOT_TESTED; independent review pending.

## Root cause and custody

The historical Checks attempts linked to all five issues were rerun after acknowledgments. The gate requires the original PR to remain open with matching head/base identity; PRs #414, #454 and #458 are merged. The latest job logs terminate with `INCEPTION-GATE: PR changed before review.` before evaluating acknowledgments. Do not alter or reopen historical PRs, weaken that guard, or represent those attempts as passing. Use a new revision and its own Checks.

## Scope and assumptions

- PRParity: change the explicit JSON read depth from 8 to the policy-required 9. Review the CTest inventory schema and reject unsupported inputs; a higher read limit is not proof of valid inventory.
- SILVERTHREAD and TRENDING: use literal depth 9 and stop on warnings for serialization; do not suppress a warning or drop fields.
- NUTMEG ANENA R01/R02, LRTRL4326 R01, WSXS R01, TALON R01–R06: use literal depth 9 and stop on warnings for the ELF header receipt. The old ANENA R02 syntax locations differ on current main; parse the whole revised script. This does not authorize Clang, execute the experimental compiler, change target admission, or establish native qualification.
- FLEC R08: restore the two anchored regex expressions that contain duplicated receipt/finally blocks inside string literals. Preserve the one final receipt path, record execution binding as selected path and before/after hash only, and keep actual-image authentication pending.
- Existing artifact bytes, source pins, tool hashes, build settings, output paths, independent review requirements and release HOLD remain unchanged. Revised source identities require fresh evidence, not reuse of historical receipts.

Counterpoint: correcting literal JSON options and apparent syntax corruption is not proof of exact round-trip data preservation, complete source provenance or native behavior. Do not close engineering findings solely on static edits.

## Acceptance checklist

1. Parse every revised script with the approved PowerShell version; require zero parser errors. Test malformed-script canary.
2. Verify literal JSON depth 9 and WarningAction Stop at every reported serialization site; exercise shallow, depth-limit and over-depth samples. Verify no truncated receipt is published as accepted; compare round-trip field values and types where the receipt contract requires them.
3. Check FLEC test-name rejection, exactly one executable, duplicate path rejection, escaped anchored CTest selection, before/after hash mismatch HOLD, and final receipt/manifest preservation. Never replace prior evidence.
4. Verify current ANENA R02 syntax independently. No experimental tool execution is authorized by this correction. Existing pinned-source and tool-admission failures remain HOLD.
5. Run existing Checks on the new PR; preserve failures. Independent native MSVC qualification and attribution/PENCE review remain required. No merge or release is implied.
6. Reconcile all historical finding locations against current source and close tracking issues only with recorded evidence. Consider future stale-notice lifecycle separately, without changing the revision-bound acknowledgment guard.

## Attribution sidecar

The canonical root license above accompanies the first-party corrections in this revision, including the ten NUTMEG scripts whose existing SPDX notices are retained. It does not relicense uncertain pre-existing content or certify ownership. Independent PENCE review is pending. The attribution ledger records the new blob identities while previous versions remain in Git history.
