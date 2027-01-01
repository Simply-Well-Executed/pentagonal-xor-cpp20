<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR K / Ka operational separation / ITEM05 author challenge R01

Entry PR #703 HEAD 12b9d5266a4f3bb03ccdf97625ca4ef35be2afd5; bleeding/universal-bleed-r01. Explicit user scope: passive PROMISCIOUS LISTENING vs active BEACON, reject unauthorized modes/operands, preserve passive no-CAST, additive native MSVC C++20 regression preparation and attribution. BT02-04 author LAB; no new acceptance gate or physical RF activity. [R03 inventory](QUASTAR-ADDITIVE-INVENTORY-R03.md) remains frozen. The subsequent proposed KI/QK/HOMZ/AIRWIRETHINGNG/CASTRATIONS additions (38-42) are not adopted or persisted by this increment. Existing STANDARD/1 unchanged.

## Exact source authority

PROMIBARB R02 a8d34c4234be04263aaa2a5c8219dd4891ff8c03, R02 fixture c86a8081382d994650eae892752fc7e82c83e1db, R02 notes 235442f3abf0734c0c4da29cc8e61bc5f56cef31; HEXIBITE R01 1a11eb893267611e7f96d01c474be5b13adcd362. ITEM04 fixture 2f297508590cb7df151b883d8f96b20c67f30769 and notes cfecbc2281cf3f14a38307bf2761e859c9ac6731. All inspected or re-identified at entry. Scope is the existing local symbolic route/evaluate relation, not the physical K/Ka frequency bands or IEEE PHY operation.

| Operation | FROM / TO | Phase | TX intent | Modeled CAST |
|---|---|---|---|---|
| K passive | zero / zero | none, numeric undefined | false | always false on successful evaluation |
| Ka BEACON | N / G | A, numeric undefined | true | only when payload eligible |
| Ka BEACON | N / B | AC, numeric undefined | true | only when payload eligible |
| All other triples | any | reject | no new route | no new witness |

The frozen route predicate admits exactly these three triples over U64-backed enum inputs. This is a source inspection proof, not exhaustive 2^192 native testing. The evaluate predicate returns false before assigning output on invalid input; on success modeled_cast = intentional_tx_model AND payload_eligible. Therefore passive successful evaluation cannot CAST, even when payload eligible. Rejection retains the previous witness, which might itself carry a true CAST flag; that prior flag is not the result of the rejected request. No raw padding equality or concurrent transaction claim.

Operation mode is independent of RF ledger supply mode. Passive K can have powered receiver electronics. Existing source even permits a balanced passive supply ledger for a Ka logical BEACON, not evidence of a physically powered transmitter. Both are preserved as existing model behavior, not a proposed hardware policy. Synthetic hop remains required for both operations; no physical pulse, capture, probe, packet injection or key schedule implemented. Full historical bind is pending; source bind also gates existing modeled_cast by prior clean state.

## Challenge census

Six mode tokens (0,1,2,3,2^63,2^64-1); nine operand tokens (0,1,2,3,4,5,6,2^63,2^64-1). Literal three-row expected relation; 486 ordered triples (3 accept, 483 reject) independently enumerated in author reference. Four route output seeds: empty, canonical K, canonical AC, contradictory/unnamed tags and stale flags. Exact represented fields compared.

| Family | Calls | Expected success | Expected rejection |
|---|---:|---:|---:|
| route, four seeds | 1944 | 12 | 1932 |
| evaluate route-domain sweep | 486 | 3 | 483 |
| evaluate baseline preparations (one per mode token) | 6 | 6 | 0 |
| evaluate gate matrix | 126 | 126 | 0 |
| Total | 2562 | 147 | 2415 |

The gate matrix is 3 admitted routes x 2 ledger supply modes x 3 energy dispositions (REVIEW, HOLD with residual -1 uJ, STOP with reported ESD) x 7 reception cases (clean, BULLHORN, MISS, threshold equality, STUMPING, declared invalid integrity, malformed frame). All 126 are structurally evaluable; eligibility and CAST are separate. Author reference enumeration gives 6 eligible, 120 ineligible, 4 CAST and 122 no CAST, including 42 passive evaluations and zero passive CAST. The gate matrix starts with stale true CAST/eligibility flags and must replace them. Evaluate route-domain rejection checks selected retained fields and flags; no claim of full field-by-field comparison for the large Witness aggregate. Full rejection preservation follows separately from the frozen source final-assignment structure. Six baseline calls counted separately, not counted as distinct operand triples. No multiplication of counts by constexpr/runtime/architecture/optimization, no new qualification denominator.

Fixture uses literal A,F frame timing: A=5 units, F=9, gap=3, total=17. No production encoder used to construct the oracle. The energy and reception fixtures are synthetic, not calibration, real signal or authorization. No change to passive no-CAST, R12 TARGETTING, numeric phase undefined, R01 or R02.

## Handoff and bounds

[Fixture](../../../tests/BIOFIZZ_QUASTAR_K_KA_ITEM05_R01_test.cpp): no standard headers, heap or new external dependencies; U64 bounded array loops, unsigned shift 63, nonzero modulo 6, signed +1 mutations only on small fixture constants. No rounding or narrowing; 4 GiB aggregate and 4096-byte pages require actual host receipts. Static assertions for route and gate matrices, runtime traversal for all families; optimizer may fold cases. Native MSVC Win32/AMD64 /Od and /O2 on approved offline host; exit 0 expected, 1 qualification flags, 2 route, 3 evaluate route-domain, 4 gate matrix. Native NOT_TESTED, CRE/STD/CRT/POSIX imports/defaultlibs/startup and emitted ISA, exact build/receipt hashes and independent PENCE pending. Text tables and explicit flags/exit meanings; assistive checks NOT_TESTED. Canonical root 0BSD PENNYWORTH included; actual new blob identities appended. No production registration or workflow edits.

Entry PR open/draft/unmerged, no reviews returned; two successful, two pending, one failed EXCITE workflow at entry. No manual dispatch/rerun. Preserve failures and prior ITEM01-04 evidence. Existing 37-item inventory, 18 core lots /36 gates /57 edges, four math lots, 15 SDC lots and six BT02 supplemental lots unchanged. Next author item 06 GLINT/JUMP spectrum. BR02-01/I and BR02-02/I independent decisions HOLD. Chosen, never assumed. RELEASE HOLD.
