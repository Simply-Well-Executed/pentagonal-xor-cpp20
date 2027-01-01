<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR raw dBi markers / ITEM17 author challenge R01

Entry PR #703 branch bleeding/universal-bleed-r01 HEAD 5ff44e912306d477a4b90e41febafa907c44d4c0, tree a6bbde63b09d9e8bd52c3b42b72f1d9d05c789f0, parent 6514234165856cedebd97b6fc8c4f17809941048. User explicitly authorized ITEM17 additive BT02-04 LAB only; preserve ITEM01-16 and historical discrepancy records. No production changes, gate adoption, calibration or release.

## Source authority and raw records

Frozen [PROMIBARB R02 header](../../../shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp) a8d34c4234be04263aaa2a5c8219dd4891ff8c03, lines 97-103 at entry; [R02 record](QUASTAR-TONAR-PROMIBARB-R02.md) 235442f3abf0734c0c4da29cc8e61bc5f56cef31; [inventory R03](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be; [ITEM16 fixture](../../../tests/BIOFIZZ_QUASTAR_PROMIBARB_ITEM16_R01_test.cpp) 4231e0941ea0c13e51da4082d8a79d0b7f15f4d0; [ITEM16 record](QUASTAR-PROMIBARB-ITEM16-R01.md) 33df3548eb72edd5f654f09fff4b7ac7b7e73fc4. Root AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11, STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a, LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No applicable nested AGENTS found in full recursive tree.

| Source constant | Raw stored value | Unit | Evidence | Sign known |
|---|---:|---|---|---|
| BULLHORN_REPORTED_MAGNITUDE_DBI |87|dBi|Reported magnitude|No|
| BULLSEYE_REPORTED_DBI |-58|dBi|Reported signed marker|Yes, negative|
| HYPOTHETICAL_HORN_RSSI_DBM |-87|dBm|Hypothetical RSSI only|Yes, negative|
| HYPOTHETICAL_EYE_RSSI_DBM |-58|dBm|Hypothetical RSSI only|Yes, negative|

BULLHORN_REPORTED_SIGN_CONFIRMED=false; XP_SETTINGS_VERIFIED=false. A positive stored magnitude is not a confirmed positive signed gain. The explicitly negative eye marker is a reported value, not a calibrated measurement. Hypothetical sign known describes the example literal, not confirmation of a physical measurement. Identical printed values across units do not establish identity. Negative hypothetical RSSI does not resolve the unknown sign of the gain magnitude.

dBi denotes relative antenna gain referenced to an isotropic radiator; dBm denotes power referenced to 1 mW; dB denotes a logarithmic ratio. A gain marker is not an absolute power measurement. No gain-to-power conversion, path-loss/link-budget model, measurement plane calibration, hardware configuration, XP settings, superiority or receiver threshold inference is authorized. Prior R02 documentation cites Microsoft legacy NDIS RSSI and WLAN_AVAILABLE_NETWORK documentation and ITU-T K.91; these references are inherited, not newly externally verified by this increment. No external code copied.

## Exact symbolic contrasts and counterpoint

For the hypothetical same-unit RSSI pair only, eye minus horn = -58 - (-87) = 29 dB. This is subtraction of two dBm examples, not a dBi-to-dBm conversion, measured improvement or operational threshold. No exponentiation or linear-power conversion executed. For the unresolved horn gain sign, the two symbolic alternatives produce eye minus horn = -58 - (+87) = -145 dB, or -58 - (-87) = 29 dB. Neither alternative selected. Even the matching 29 dB difference in one hypothetical branch does not equate gain and power. Actual relative gain comparison would require comparable reference conditions; no such evidence is supplied. WIDE64 signed literal bounds established before subtraction and negation; all operands in [-87,87], differences in [-145,29]; no narrow arithmetic, unsigned reinterpretation, overflow, rounding or floating point.

The frozen header declares these six marker/flag constants once and does not use them elsewhere in that header. classify() accepts residual/tolerance, while prominence() receives a separate PromibarbInput with linear picowatts and rational threshold. This source-local finding is not a repository-wide caller inventory or a binary independence proof. No connection to BULLSEYE/BULLHORN classification, payload eligibility or PROMIBARB threshold adopted. The existing metric/strict comparison, ITEM15 reference blocker corpus and ITEM16 semantic corpus remain unchanged. ITEM18 full exact linear ratio and invalid numeric boundary corpus is reserved.

## Regression accounting

[ITEM17 fixture](../../../tests/BIOFIZZ_QUASTAR_RAW_DBI_ITEM17_R01_test.cpp) blob d7d0336bc71930c58c9da9754d3af213a5c0f595. Test-only snapshot stores four distinct role/unit/evidence/raw/sign records plus the XP verification flag, projected from the frozen constants. Independent literal expected snapshot checks all represented fields; compile-time type assertions require signed W64 for four numerical constants and bool for two flags. Runtime entry repeats exact snapshot, cross-unit distinction, sign ambiguity and symbolic contrast checks. Three compile-time predicate anchors (exact, separation, flags) plus six constant type assertions and one width/signedness assertion; none constitutes a compilation receipt. No new production marker API or test of a nonexistent configuration API. Unit/evidence tags are test-local metadata derived from source names/record, not a proposed serialization or production provenance type.

Direct production function occurrences: 0. Four numerical and two metadata/verification constant fields characterized; three symbolic subtraction expectations; no inflated API count from constant reads, test-local comparisons, assertions, or repeated compiler evaluation. Cumulative direct authored production API occurrences remain 2481910; inventory author progress 17/37. Actual native calls/compiles/runs: 0. Author-side arithmetic independently checked the three signed differences; no C++ execution.

## Attribution and qualification

Entry registry d768b93ac9b61ef3ace4b5d67e497387fe24c43c; 2353 latest-per-path entries checked, all 35 ITEM01-16 rows match current tree. The 63 inherited unresolved discrepancies (62 existing differing blobs, one absent path) are unchanged from ITEM15 tree and outside scoped QUASTAR/TONAR, core gates and root policy/notice paths. The registry self-hash is separately excluded by convention; sidecar matches root LICENSE. Preserve all inherited rows, append only the two new actual blob identities; do not silently refresh unrelated rights. No repository-wide reconciliation or independent PENCE conclusion. See ITEM16 record for historical custody gap.

MSVC-only Windows Win32/AMD64 C++20 /Od /O2 intended. No new std headers, CRT math, heap, POSIX, runtime network or registration. Exit 0 expected; 1 initial flags; 2 raw snapshot mismatch; 3 semantic contrast failure; 4 final flags. Text labels and exit meanings for accessibility; native accessibility pending. Native NOT_TESTED: source closure, PE/COFF, CRE/STD/CRT/POSIX, defaultlib/imports/startup/ISA, aggregate 4 GiB/4096-page admission and independent PENCE remain HOLD. Entry EXCITE failure, QUADDI NI and DIAERY success, Checks and PR-PARITY pending; no submitted reviews, empty combined status list. No manual dispatch/rerun, merge, force push or release. 18 core lots/36 gates HOLD NOT_TESTED/57 edges; four math, 15 SDC and six supplements unchanged. BR02-01/I and BR02-02/I HOLD. No optimization or policy mutation. Next ITEM18 exact linear ratio corpus, preserving strict threshold, raw fields, source validation, unavailable states, WIDE64 and overflow boundaries. Failure never becomes policy. RELEASE HOLD.
