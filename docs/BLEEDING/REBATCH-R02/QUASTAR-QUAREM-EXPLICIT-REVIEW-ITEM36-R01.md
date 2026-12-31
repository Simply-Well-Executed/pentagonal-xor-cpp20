<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR QUAREM explicit review and copyable record / ITEM36 author challenge R01

Entry PR #703 branch bleeding/universal-bleed-r01 HEAD 6d9e6c5a7fe59dd68fa85d0c9e99dbd3876bf302, tree 221754cda0bdf3dd06e51a053a1ae76af3bb5c23, parent b491fec6f04375c0768d545d10859ec999354d6d. User authorization: additive BT02-04 LAB ITEM36 only. Preserve ITEM01-35, SPRUNG nomenclature, inventory including ITEM37, frozen production and all 63 inherited attribution discrepancies. No new acceptance or release.

## Authority and boundaries

[Inventory R03 ITEM36](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be specifies local YES/PASS/DISSENT/TIME and no simulated votes or independent approval. [COREO ITEM34](QUASTAR-COREO-ACCESSIBLE-CONTROLS-ITEM34-R01.md) a2d2d57c699b722cda99e3031ec1a2c85efb8e02 and [PENTAPI ITEM35](QUASTAR-PENTAPI-FIVE-WITNESSES-ITEM35-R01.md) 2a358fb6778cb66b2dc4c59b06666c1c611d4f53 remain independent; no accessibility receipt or physical witness inferred. [SPRUNG nomenclature](QUASTAR-ITEM33-SPRUNG-NOMENCLATURE-R01.md) 58b9d0fd3924d5fdd18642c42103701f33f321f2 and all ITEM28-33 records unchanged. Inventory ITEM37 includes historical user YES to exploration, not native or independent approval; preserve that source untouched and do not import it as an ITEM36 event. Frozen PROMIBARB R02 a8d34c4234be04263aaa2a5c8219dd4891ff8c03; AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11; STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a; LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No applicable nested AGENTS; no external code copied.

QUAREM here is a scoped test-local data model, not the fictional circle itself, a real voting service, identity system, governance engine, full-circle procedure or authorization mechanism. Numeric subject/source tags are anonymous synthetic test controls, not people, offices, accounts, signatures or simulated votes. No participant is instantiated, contacted, impersonated, assumed to consent or assigned any choice. The only actual user authorization in this transaction is to author ITEM36. No inference of DOGMA change, QUAREN, quorum, HIGHLANDER selection, executive action, independent review, clinical or physical evidence, or release. Failure never becomes policy; Chosen, never assumed.

## Local choice and deterministic transition contract

| State | Meaning in this candidate |
|---|---|
| UNREVIEWED | Explicit absence of a recorded choice; not a vote |
| YES | Explicit affirmative event tag for the stated local scope only |
| PASS | Nonaffirmative pass; no consent |
| DISSENT | Nonaffirmative disagreement; retain original event reference |
| TIME | Nonaffirmative deferral/hold; no consent or automatic expiry |

[ITEM36 fixture](../../../tests/BIOFIZZ_QUASTAR_QUAREM_EXPLICIT_REVIEW_ITEM36_R01_test.cpp) blob db977a51cf6c9963c2742cbd3da42a6f2ada9e46. Test-local project36() receives a report with cycle, protocol, scope, anonymous subject, model-source and evidence-source IDs, prior sequence/event/choice, action, event ID and requested choice. All six context/source IDs nonzero; model and evidence source IDs distinct, other namespace/context aliases allowed. These IDs are local pointers only, not authentication or source hashes. Prior UNREVIEWED requires sequence=event=0; prior explicit choice requires nonzero sequence and event. Unknown or invalid tags are distinct from valid UNREVIEWED. INSPECT requires requested=UNREVIEWED and event=0; copies current state unchanged and records no event or affirmative choice even if prior was YES. RECORD requires explicitly selected YES/PASS/DISSENT/TIME, nonzero event distinct from immediate prior event and prior sequence below U64MAX. It produces one prospective successor with sequence+1 and the selected tag. No timer, default YES, implicit reset, majority rule or unreviewed event. A later choice does not erase prior dissent or imply resolution of it. Original prior and event fields retained in output; caller must keep earlier records if building a history. No durable append-only ledger, global event uniqueness, replay protection, cross-record scope binding, authentic identity, actual source-content validation, full history or consensus implemented. The supplied prior snapshot and scope are caller premises, not independently verified custody.

Successful projection sets event_recorded only for RECORD, local_yes_event only for explicit YES RECORD (not an approval flag); both independent_approval and release_authority remain false. Malformed input returns false and retains every represented prior output field including copy bytes and deliberately stale true flags; caller must honor return status rather than interpret retained flags as fresh evidence. Successful replacement clears stale flags. No padding comparison. Sequence MAX remains inspectable; MAX-1 may advance to MAX, never wrap. No personal identifiers or real evidence loaded. No production change.

## Canonical copyable evidence format

Fixed ASCII subset with LF line endings, 22 lines, a final LF, exactly 16 uppercase hexadecimal digits per unsigned numeric field, fixed labels/order, explicit choice/action text and status lines. No locale, case conversion, normalization, UI or clipboard dependency. Header marks every record SYNTHETIC-TEST-ONLY. Exact byte length excludes terminating NUL; all remaining bytes zero. Fields in order: header, cycle, protocol, scope, subject, model_source, evidence_source, prior_sequence, prior_event, prior_choice, action, event, requested, current_sequence, current_event, current_choice, event_recorded, local_yes_event, independent_approval, release_authority, native, release. Status trailer always FALSE/FALSE/NOT_TESTED/HOLD. Independent fixed-grammar readback compares all fields, exact end and zero tail against the represented witness; it is not a general parser or cryptographic integrity/authentication check. Copyable plaintext is source-level data, not proof of actual clipboard, renderer or accessibility operation. Preserve visible labels and complete text; do not rely on color or motion; actual clipboard byte-for-byte roundtrip, focus, keyboard and assistive verification remain NOT_TESTED. No free-text reason field; the evidence-source reference requires external custody to retain actual reasons/dissent. No real vote receipt exported.

WIDE64: U is unsigned 64-bit, sequence increment guarded by MAX; hex writer shifts 0..60 by multiples of four; reader consumes exactly 16 nibbles, intermediate <=60 bits before final shift. All digit indices <=15, bounded byte cursors, no signed negation, narrowing, floating point, runtime division or rounding. Fixed buffer capacity 640 including NUL, write guard CAP-1; longest permitted record 551 bytes (including final LF, excluding NUL), shortest 527 in selected legal corpus. Pre-commit independent format check caught an undersized provisional 512-byte buffer; corrected before creating the candidate tree. The provisional blob was never attached to the branch; no frozen record was modified. Exact literal UNREVIEWED inspection anchor 551 bytes; 551 single-position substitutions plus bad terminator and lengths zero/CAP: 554 expected rejection checks against the original witness, separate from project calls.

## Frozen finite corpus

Seven prior choice tags 0..5,U64MAX; six prior sequence/event shapes (0,0),(1,19),(0,19),(1,0),(MAX,19),(MAX-1,19); four action tags 0,1,2,MAX; seven request tags 0..5,MAX; four event tags 0,20,19,MAX; ten provenance patterns baseline, upper distinct, context aliases, six missing IDs, duplicate source; three seeds empty, valid, stale malformed. 7*6*4*7*4*10*3=141120 calls,801 true,140319 false. Independent author-side enumeration read the source shape tags, checked 4704 raw tuples, 89 legal (13 inspections,76 records,19 per explicit tag). Replicated expected 117 inspections and 684 records (171 per explicit tag). These are synthetic enum combinations, never participant counts or votes. Independent plaintext construction checked record lengths and literal anchor readback; not native execution.

Nine nine-call chains: inspect empty -> explicit DISSENT tag -> inspect -> reject missing choice -> TIME tag -> PASS tag -> YES tag -> reject duplicate immediate event -> DISSENT tag. 81 calls,63 true,18 false; final sequence 5, latest DISSENT, no independent approval. Nine two-call boundary chains: MAX-1 -> MAX valid explicit PASS tag, then reject further RECORD; 18 calls,9 true,9 false. Copy controls 2 project calls true and 554 separate expected false verify calls. Compile-time anchors excluded; other nested helper checks not counted. Finite selected corpus, not exhaustive all IDs, history, malformed bytes or replay.

| Test-local project36() | Calls | Expected true | Expected false |
|---|---:|---:|---:|
| State/event/provenance matrix |141120|801|140319|
| Retention chains |81|63|18|
| Sequence boundary chains |18|9|9|
| Copy anchor controls |2|2|0|
| Total |141221|875|140346|

Direct production API occurrences added 0; cumulative 2613948 unchanged. 36/37 inventory items authored. ITEM19-36 primary candidate occurrences 2143904+141221=2285125; ITEM27 inverse 5382 and ITEM29 inverse 156264 unchanged; combined selected top-level count 2446771. 554 byte/length rejection controls separately counted, not added to primary denominator. Native executions 0. Expected outcomes are not actual review or approval evidence.

## Attribution and qualification

Entry registry 3b98a1f53756a83f73ef40cfcf1e8476bd4a6a9d; 2392 latest-per-path entries checked, 74 scoped ITEM01-35/inventory/nomenclature rows match. All 63 inherited discrepancies (62 differing tracked blobs, one absent path) unchanged since ITEM35 parent tree, outside scope. Preserve historical prefix, registry self-hash exclusion and root-license sidecar. Append actual new blob identities only; full canonical notice on both new files. Independent PENCE HOLD.

Native Windows MSVC Win32/AMD64 C++20 /Od and /O2 intended. Exit 0 expected; 1 entry flags; 2 matrix; 3 retention; 4 limits; 5 copy controls; 6 final flags. No new standard headers, heap, CRT math, POSIX, runtime network, build registration or manual dispatch. Native NOT_TESTED; CRE/STD/CRT/POSIX binary closure, PE/COFF/defaultlib/imports/startup/ISA, aggregate 4GiB/4096-page admission, actual accessibility and copy verification outstanding. Entry QUADDI NI and DIAERY success, EXCITE and Checks failure, PR-PARITY in progress; no reviews or combined statuses. Core 18 lots/36 gates HOLD NOT_TESTED/57 edges; independent BR02-01/I and BR02-02/I HOLD; four math, 15 SDC and six supplements unchanged. No production edits, force push, merge or release. Reserve ITEM37 selected synthetic COIL64 negative winding witness for separate characterization, including historical exploration-only YES; never manufacture review or approval. RELEASE HOLD.
