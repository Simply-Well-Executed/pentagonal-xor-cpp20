<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR COREO accessible controls / ITEM34 author challenge R01

Entry PR #703, branch bleeding/universal-bleed-r01, actual HEAD c6eab430ce618c121275a9ee6ea1815e77ab6f79, tree 5690d60cf78871bccc488bac0ce7ae2249075d56. Requested checkpoint d1f9dbed34553b5b138bbb368dfd77d393cb6422 (tree b7b1df706a9c5922082e6b902882123a2cadebe8) is its direct parent. Entry tree comparison confirmed the intervening authorized SPRUNG nomenclature record and attribution append only. Preserve that delta, all ITEM01-33, inventory including ITEM37, frozen production and all 63 inherited attribution discrepancies. User authorization: additive BT02-04 LAB ITEM34 only. No new acceptance or release.

## Authority and boundaries

[Inventory R03 ITEM34](QUASTAR-ADDITIVE-INVENTORY-R03.md) blob 5a5833fedc15ee160ac01b381c5e913505b9b4be specifies stationary preview, labels, numerical readouts, view and winding. [ITEM28](QUASTAR-UZUMAKI-SPRINGCOIL-ITEM28-R01.md) dce791061b4c332bee1dc87c73c5ea52010f4d40 is the independent geometric candidate. [ITEM29](QUASTAR-COIL-DIMENSIONS-ITEM29-R01.md) d63c9a4a3b4885a9f015ee7e270b984953b41a40, [ITEM30](QUASTAR-TURNED-CURLED-W-ITEM30-R01.md) 489a25f87cd51abeae5fe14675dd53dd6ec1af22, [ITEM31](QUASTAR-COIL-FOIL-SENSITIVITY-ITEM31-R01.md) fa4bfd462851b51fde697552860f75ebb4805139, [ITEM32](QUASTAR-XX-FOLD-ROMBUS-DIAMOND-ITEM32-R01.md) dba8881d4311136046b1ec2059182509f7e9f8f5, [ITEM33](QUASTAR-ABSTRACT-TACTILE-ITEM33-R01.md) a6211a77217640fdf60550f70b5bb28674b845b6 and [SPRUNG nomenclature](QUASTAR-ITEM33-SPRUNG-NOMENCLATURE-R01.md) 58b9d0fd3924d5fdd18642c42103701f33f321f2 remain independent and unchanged. Frozen PROMIBARB R02 a8d34c4234be04263aaa2a5c8219dd4891ff8c03; AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11; STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a; LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No applicable nested AGENTS or copied external code.

COREO is the inventory spelling; do not silently substitute COREAO or infer an operator. This candidate is an author-selected semantic control model, not a graphical application, OS input handler, accessibility API, screen-reader implementation or physical simulator. A textual label or successful abstract keyboard route alone cannot establish accessibility. No actual geometry is rendered, no movement, timing, physical mechanism, measurement, biological sensation, W coefficient or SPRUNGCOIL dynamic response inferred. PENTAPI five witnesses reserved for ITEM35; ITEM36 review and ITEM37 selected synthetic COIL64 record untouched.

## Deterministic state contract

[ITEM34 fixture](../../../tests/BIOFIZZ_QUASTAR_COREO_ACCESSIBLE_CONTROLS_ITEM34_R01_test.cpp) blob e8ded66dee2355f191bd7b1597a41b80cd0e8696. Test-local project34() takes explicit prior view (0 unknown, 1 front, 2 top), prior winding (0 unknown, 1 positive, 2 negative), command, argument and declared origin. These tag assignments and view choices are local author controls; no projection frame or physical clockwise convention established here. Winding readout +1 or -1 refers only to the selected sign; unknown retains an unavailable flag and internal zero placeholder, not numeric zero winding. A preview is available only when both selections known; stationary is a source-level requirement even when preview unavailable. No automatic animation, time-driven state or hidden defaults.

| Command | Argument | Origin | Result |
|---|---|---|---|
| Inspect | 0 | none | Preserve both selections |
| Select view | 1 front or 2 top | keyboard or pointer | Change view only |
| Select winding | 1 positive or 2 negative | keyboard or pointer | Change winding only |
| Reset selections | 0 | keyboard or pointer | Explicitly clear both to unknown |

All other combinations malformed, including keyboard or pointer tagged inspect, none-origin change, unknown selection as a select argument, out-of-range tags and nonzero reset argument. Repeated valid selections are idempotent in resulting state, while original event identity and route remain represented. No inference of consent from inspection, unknown state, silence or absence. Both routes share the same transition, but source and declared origin are not proof of actual device interaction. Reset is a selection reset only, not deletion of evidence.

Output includes original report, view, winding, sign, sign availability, preview availability, stationary requirement and false renderer/assistive verification flags. Nonzero cycle/protocol/control-source/event-source; distinct control and event source IDs, context aliases allowed. A valid call replaces the represented witness and clears stale verification. False retains all prior fields even if stale flags were true; caller must respect structural status. No padding comparisons, source authentication, physical independence or new production admission.

Text readouts are fixed internal NUL-terminated ASCII literals: Front view / Top view / View unavailable; Positive winding / Negative winding / Winding unavailable; +1 / -1 / Unavailable; Stationary preview / Preview unavailable. Control labels Geometric view, Winding direction, Reset selections. Exact literal comparisons bounded to 40 characters; no external string parsing or rendering. No color-only meaning. All numeric fields are bounded U/W WIDE64 tags or sign -1/0/+1; indices checked before use, provenance constant offsets at most 3 and corpus counts bounded by 90342. No multiplication, division, floating point, rounding, narrowing or unchecked numeric conversion in candidate. No heap, standard headers, CRT math, POSIX or runtime network added.

## Renderer and assistive-technology qualification plan

The following are proposed requirements and future manual test cases, not observed compliance or adoption of an external standard. All renderer and assistive checks NOT_TESTED.

| Requirement | Required observed evidence |
|---|---|
| Stationary preview | No automatic animation, flashing or motion on load, selection or reset; text available without the image |
| Text labels and roles | Each actual control exposes its visible name, appropriate role, current value/selection and enabled state through native accessibility APIs |
| Keyboard navigation | Tab and Shift+Tab reach controls in logical order and leave the control group in both directions; visible focus; no keyboard trap |
| Keyboard activation | Native control-appropriate keys (e.g. arrows for a radio group, Space/Enter as appropriate) dispatch the same semantic selection/reset as pointer; no pointer-only operation or timed gesture |
| Readout equivalence | View, winding sign and preview availability readable as text, not inferred from color, arrow shape or animation; unknown never announced as numeric zero |
| Focus and announcement | Selection changes retain logical focus; reset clears state without surprise navigation; changed readout communicated without requiring focus change; no repeated unsolicited announcements |
| Visual presentation | Verify actual contrast, legibility, zoom/text scaling, unclipped labels and focus indicators with renderer settings recorded |
| Rejection retention | Malformed events leave current displayed selection/readouts and focus intact; provide understandable error feedback without falsely announcing success |
| Assistive technology | Test actual keyboard-only and screen-reader operation, inspect names/roles/values and record version, OS, renderer, assistive tool, action, expected/observed result and source/binary hashes |

Native platform key bindings, focus management, error announcements, preview drawings, contrast and actual screen-reader behavior are intentionally not implemented here. Source-level literal and route tests do not replace any of the above receipts. No accessibility certification or claimed conformance.

## Frozen finite corpus

Five prior view tags, five prior winding tags, six action tags, five argument tags, five origin tags, eight provenance patterns (baseline, upper distinct, context aliases, four missing IDs, duplicate sources), three seeds (empty, prior valid, malformed stale). State/argument/origin tags 0,1,2,3,U64MAX; action tags additionally 4. 5*5*6*5*5*8*3=90000 calls. Exact independent 11-command relation; nine valid prior states x11 commands=99 raw legal tuples, x3 valid provenance x3 seeds=891 structurally true; 89109 false. Among true cases, 468 preview available, 594 winding sign available. No observed physical or accessibility result.

Keyboard/pointer parity: nine prior states x five mutation commands x three provenance patterns x two routes=270 true calls; compare resulting state and text with provenance retained. Nine eight-call chains: inspect unknown -> keyboard front -> malformed winding argument reject -> pointer negative winding -> inspect -> keyboard top -> keyboard reset -> malformed reset origin reject. 72 calls,54 true,18 false. Check every represented field and fixed readout labels on success, full previous witness on rejection. Independent author-side command-table readback enumeration checked 11 distinct legal command triples, 99 raw legal transitions, 52 preview-ready and 66 winding-known raw transitions, 45 keyboard/pointer raw pairs. No native execution.

| Test-local project34() | Calls | Expected true | Expected false |
|---|---:|---:|---:|
| State/command/provenance matrix |90000|891|89109|
| Semantic keyboard/pointer parity |270|270|0|
| Retention chains |72|54|18|
| Total |90342|1215|89127|

Compile-time anchors excluded; nested helper calls not counted. Direct production API occurrences added 0; cumulative 2613948 unchanged. 34/37 inventory items authored. ITEM19-34 primary candidate occurrences 1921187+90342=2011529; separately counted ITEM27 inverse 5382 and ITEM29 inverse 156264 unchanged, combined selected top-level count 2173175. Native executions 0. Finite selected expected outcomes, not empirical probabilities, native or renderer receipts.

## Attribution and qualification

Entry registry 17e53766e7534157d1698faf87f87637485129c0; 2388 latest-per-path entries checked; 70 scoped ITEM01-33/inventory/nomenclature rows match. All 63 inherited discrepancies (62 differing tracked blobs, one absent path) unchanged relative to requested checkpoint, outside this scope. Historical prefix verified; registry self-hash exclusion retained; sidecar matches root LICENSE. Append actual new blob identities only with full canonical notice; independent PENCE HOLD.

Native Windows MSVC Win32/AMD64 C++20 /Od and /O2 intended. Exit 0 expected; 1 entry flags; 2 control label check; 3 matrix; 4 parity; 5 retention; 6 final flags. Native NOT_TESTED; CRE/STD/CRT/POSIX binary closure, PE/COFF/defaultlib/imports/startup/ISA, memory admission (4GiB/4096 pages), renderer and assistive verification all outstanding. Entry QUADDI NI and DIAERY success, EXCITE failure, Checks in progress, PR-PARITY pending; no reviews and combined statuses empty. Core 18 lots/36 gates HOLD NOT_TESTED/57 edges; independent BR02-01/I and BR02-02/I HOLD; four math, 15 SDC and six supplements unchanged. No production edits, build registration, manual dispatch, force push, merge or release. Next ITEM35 PENTAPI five related witnesses, no assumption of independent measurements. Failure never becomes policy. RELEASE HOLD.
