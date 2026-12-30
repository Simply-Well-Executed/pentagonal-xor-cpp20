<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# BIOFIZZ TEMPERATURE integration R02 / ARC trace and lot register

Entry PR703 6e3dc04b23cad47e9fd088531436cb7b4dd6bf2f; [R01](TEMPERATURE-REVORIE-CALANDER-R01.md) header blob 72090fd326a952a1c750c88c3b17fa9c87f70e7d, preserved. User authorized further lots and actual GitHub integration. Additive LAB supplement, no release or independent acceptance. The 18 core lots, 4 earlier mathematics lots and 15 SDC lots retain their original IDs, prerequisites and dispositions. The following six new lots are a separate denominator, each requiring independently accepted implementation and validation. Source preparation may proceed without claiming any gate has passed.

| Lot | Station | Dependencies | Deliverable / exit evidence | Disposition |
| --- | --- | --- | --- | --- |
| BT02-01 | ARC integration | R01 source | Exact signed segment integral, duration binding, negative and malformed controls; independent oracle | Author source prepared / HOLD |
| BT02-02 | CALANDER / REVORIE | BT02-01 | Retain trace alongside record, verify prior prefix, successor continuity and untouched failures; independent source and replay review | Author source prepared / HOLD |
| BT02-03 | THETA / TERSILE | R02 OMEGA-THETA source | Exact signed display projection and upward 100 W design quantum; independent boundary oracle | Author source prepared / HOLD |
| BT02-04 | Physical modeling | BT02-01, BT02-02 | Independently calibrated thermal capacity, loss, signed energy, ARCTANGENTAL 1337/100 numerical method/error; separately define BiDi/PiPi states and equivalence before EPHESCIENT cost claim | BLOCKED |
| BT02-05 | Durable custody | BT02-02, SDC01 through SDC15 applicable accepted gates | Versioned wire record, SILVERTHREAD transport, UNBLOCKEDNCHANGE seal, restart/replay receipts; no automatic persistence | BLOCKED |
| BT02-06 | Native and disposition | BT02-01 through BT02-05 accepted | MSVC Win32/AMD64 O2/Od, transitive source and binary CRT/CRE/STD/POSIX audit, 4 GiB aggregate/4096-byte page admission, independent PENCE and accessible rendering | BLOCKED |

0 of 6 accepted. Dependencies express acceptance prerequisites, not a change to prior lot graphs. BT02-04 and BT02-05 may progress independently after their prerequisites. No workflow changes, no build registration, no merge or physical hardware authority.

## Exact ARC trace

For declared piecewise-constant power, ARC = sum(P_i * dt_i), where P_i is signed integer milliwatts and dt_i positive integer milliseconds. Their product is exact microjoules. Retain order and source ID per segment and aggregate trace source ID. 1..16 segments, total 1..1,000,000 ms, |P_i| <=10,000,000 mW, total signed energy <=1e12 uJ in magnitude for R01 compatibility. Absolute sum of products <=1e13 uJ, all WIDE64. Unused segments must be all zero. Compare logical timestamps via existing CONCERTO; seconds difference <=1001 before casting, valid femtosecond fields <1e15, signed difference fits WIDE64, exact millisecond difference required (fractional remainder rejected, no rounding). Trace duration must equal the opening/closing timestamp interval. No implied UTC precision or sampled-power interpolation; piecewise constant assumption is explicit. Non-ms ARC (including a single ideal 60 Hz period) is not representable in this profile; separate rational time lot required, no approximate substitution. An input ARC that is present must exactly match source and energy; explicit absence can be filled only by this trace adapter. It is derived model energy, not independently measured energy. Temperature observations remain independent. Do not infer causality from matching source IDs.

## Journal and consistency

Use existing CALANDER and R01 chronological append. Retain original ordered trace beside each record. Before new append, rederive temperature projections, signed DELTA, candidate and calendar views, replay all retained inputs through R01 chronology, and verify each trace against its stored ARC. Invalid prefix or append leaves caller journal unchanged. No heap in new code; fixed capacity 8 and 128 note bytes inherited. Replay scratch adds bounded storage but actual stack/compiler helpers/aggregate admission NOT_TESTED. Caller-owned mutable structs are not authenticated, and coordinated alteration of both source and derived values may pass; independently retained originals and SDC seals remain mandatory. No byte serialization, no filesystem, no network, no concurrency. Source ID is not a seal. Existing raw R01 API unchanged; use R02 entry point for trace-backed journals.

## THETA and TERSILE DISTANCE

Observation-only display adapter checks existing R02 bounds; absent observation rejects. Canonical signed rational mA retained in full. |n|>4000*d switches display to A as exact n/(1000*d); exactly +/-4000 mA remains mA. Bound d<=1e6 means threshold product <=4e9 and display denominator <=1e9. No conversion of dimensionless electrical model numbers to measured current. TERSILE DISTANCE operates on explicitly supplied integer mW, 0..10,000,000; target = ceil(mW/100000)*100000, residual target-actual. This is upward design quantization, not ties-to-odd rendering, not a tested nameplate rating. Nonintegral mW values require a separate exact rational profile; never silently truncate. Example 1,227,789 mW -> 1,300,000 mW, residual 72,211 mW (fixture, not the earlier exact fractional result).

## Regression and qualification

[Source](../../../shared/BIOFIZZ_TEMPERATURE_ARC_INTEGRATION_R02.hpp), [fixture](../../../tests/BIOFIZZ_TEMPERATURE_ARC_INTEGRATION_R02_test.cpp). Author-side BigInt arithmetic census: 32001 current cases (half-mA grid +/-8000 mA), 10031 design-quantization cases (stride 997 mW), 3969 two-segment signed integral identity cases (small dimensionless integer fixture). Total 46001 same-author arithmetic comparisons, not C++ execution or independent proof. Fixture also checks 1 ms rollover, sub-ms rejection, explicit sign and duration, source mismatch, unused segment, malformed prefix, mutated trace, exact boundary, preserved prior entry. Synthetic example 333000 -> 348000 mK with 750 ms at 1300 W and 250 ms at -100 W, net ARC 950 J; this does NOT establish that 950 J causes 15 K rise. Temperature observations are synthetic independent inputs. R01 and prior receipts untouched. Native qualification NOT_TESTED, including static_assert compilation; no compiler invocation or binary obtained. Source dependency audit and PENCE independent review pending. Textual labels retained; assistive validation pending. User authorized preparation, not independent release approval. RELEASE HOLD.
