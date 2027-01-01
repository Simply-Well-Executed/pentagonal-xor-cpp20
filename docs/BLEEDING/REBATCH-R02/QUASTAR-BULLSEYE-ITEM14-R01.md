<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR TONAR BULLSEYE / ITEM14 author challenge R01

Entry PR #703 HEAD 15d4d15cd0a35ac22fba61ad1bd8d5706993518d, branch bleeding/universal-bleed-r01. User scope: preserve TARGETTING R12, exact signed residual classification, inclusive tolerance, overflow rejection, retention and BULLSEYE-only payload eligibility. BT02-04 author LAB only; no production changes or new acceptance gate.

## Frozen authority

TARGETTING TR04 R12 source 99bdf195ed857c6314acea2eaaa3701240e1bc55, notes 19a7eed19e90a4c823ca320532b8f73541c03ddb, test df0f9d68e287a2628909241e42f73a2fe345546a; PRECISE R13 source cd6127257cbb4dfec5d173a76ed35122adcec2f9, notes f4cbde1e9236bd5d050b49ead71a61d1db3fd44f. R12 actually exposes HIT/MISS and separate pending/UNOBSERVED/CANCELLED; R13 refines HIT into BULLSEYE and BULLHORN without changing R12. Preserve both. PROMIBARB R02 header a8d34c4234be04263aaa2a5c8219dd4891ff8c03, notes 235442f3abf0734c0c4da29cc8e61bc5f56cef31; HEXIBITE R01 1a11eb893267611e7f96d01c474be5b13adcd362; ITEM13 fixture 6eaa0be023b6627f3024534da56a57a912862875. Read at entry. ITEM14 is a local integer classifier regression, not a new R12 interval, statistical calibration or physical target model.

## Exact predicate and bounds

R02 accepts r in [-1000000000,1000000000], t in [0,1000000000]. BULLSEYE iff r=0; BULLHORN iff r!=0 and -t<=r<=t; MISS otherwise within domain. Reject out-of-domain before negation. Independent signed interval oracle never negates residual; negates tolerance only after range check. At t=0 all nonzero valid residuals MISS. R13 standalone rational predicate has distinct bounds (numerator +/-10^13, denominator 1..2000000, unsigned tolerance <=1000000). Compare only common integer subset d=1, t<=1000000; no implicit unit conversion, extrapolation or reinterpretation of absent observations as BULLSEYE. R12 HIT remains union of BULLSEYE and BULLHORN under refinement; TONAR eligibility is narrower, not a redefinition of HIT or BULLHORN.

Dense rectangle r=-128..128, t=0..128 yields 33153 pairs: 129 BULLSEYE, 16512 BULLHORN, 16512 MISS. Boundary rectangle 15 residuals x 11 tolerances (literal arrays in fixture) includes signed min/max, +/-10^9 and adjacent values, +/-10^6 transition, negative tolerance, zero tolerance and large valid tolerances. 165 pairs: 88 rejected, 7 BULLSEYE, 32 BULLHORN, 38 MISS. Four prior classifier output seeds: each valid verdict and invalid U64MAX tag. Each rejected call must retain exact prior enum; each admitted call must replace it. Direct R13 comparison once per common-domain case: 33153+44=33197. Explicit narrowing to unsigned only after verified common domain; static_assert width. Author-side BigInt enumeration confirmed counts; native code not run.

## Evidence retention and gate matrix

Direct admit boundary rectangle repeated with three seeds (empty, prior eligible, deliberately malformed/stale eligible). 495 calls; 231 structurally true, 264 false, 21 local eligible. Compare complete represented input and Admission fields including original signed residual/tolerance, metadata, levels, all frame words, all decoded slots, target, ratio flags and eligibility. On structural rejection preserve all prior fields; on structural success retain original request even for BULLHORN/MISS. No comparison of padding bytes. Comparison helpers carried forward from ITEM13 first-party source, not new production logic.

Integrated evaluate: seven signed r values -3..3 with t=2, five PROMIBARB conditions (above/equal/below threshold, overlapping signal/carrier, zero denominator), two frame forms (canonical E / wrong total), three integrity states, five logical reference states, three energy dispositions (balanced bonded REVIEW, balanced isolation HOLD, ESD STOP), three routes K/Ka N-G/Ka N-B and two balanced energy modes. 7*5*2*3*5*3*3*2=18900 structurally successful expected calls. Every combination checks full Admission fields and original reception, output gate flags, WEST alignment, one AIRGRAP and unknown physical timing. 18 local eligible, 6 final eligible, 4 modeled CAST, 6300 passive route cases and zero passive CAST. Only exact zero may become eligible, and only with the other gates met. Not a full invalid integrated Request matrix or bind() end-to-end test; full output retention on invalid numeric inputs is exercised at classify/admit, not claimed for every Witness member. Source declares integrity, no FCS implementation. No actual RF, transmission or physical thresholds.

| Runtime direct API | Calls | Expected true | Expected false |
|---|---:|---:|---:|
| R02 classify | 133272 | 132920 | 352 |
| R13 classify, common domain | 33197 | 33197 | 0 |
| R02 admit boundary | 495 | 231 | 264 |
| R02 evaluate gate matrix | 18900 | 18900 | 0 |
| Total | 185864 | 185248 | 616 |

These are authored API occurrences, not unique input counts or actual native results. Five overlapping constexpr gate anchors not counted; internal calls excluded. Dense and boundary overlap and prior items overlap; no global deduplication. Structural true does not mean payload eligibility, empirical accuracy or release. Prior R12/R13 native evidence remains unchanged.

## Separate exploratory lineage

User's COREAO proposal: first 7=CORE, S1=YANG, S2=YIN, second 7 shadow=AIRGAP for binary occupant. AIRGAP not automatically identical to historical AIRGRAP. ITEM13 expected structural acceptance 402=134*3 remains frozen; 412 is a prospective target, not a measured or enumerated result. 412 is not divisible by three, so the same seed-independent predicate across three equal matrices cannot alone produce it. New truth table/domain and approved protocol required. No physical airtime inferred. No CRC/FCS, HexiDeciBite, XYZ Z-CLINE, BOTH Duplex implementation or orientation mutation here.

## Qualification handoff

[Fixture](../../../tests/BIOFIZZ_QUASTAR_BULLSEYE_ITEM14_R01_test.cpp) MSVC-only Win32/AMD64 C++20 /Od and /O2; no new std headers, heap, CRT math, POSIX or networking; no build registration. WIDE64 bounds established for literal loops and signed comparisons, no negation of signed minimum, no arithmetic on malformed output fields. Exit 0 expected; 1 initial flags, 2 classifiers, 3 retention, 4 integrated matrix, 5 final flags. Native NOT_TESTED; compiler/linker/source/binary identities, CRE/STD/CRT/POSIX import/defaultlib/startup/ISA, actual 4 GiB aggregate and 4096-page admission, accessibility verification, independent PENCE pending. Text records and exit meanings provided. Canonical root 0BSD attribution reconciled by actual blob identity. Entry PR open/draft/unmerged; no reviews returned; two successful, two pending and one failed EXCITE workflow. No manual workflow dispatch/rerun. Preserve 37-item inventory, 18 core lots/36 gates/57 edges, four math lots, 15 SDC lots, six BT02 supplements and historical receipts. Item15 next. BR02-01/I and BR02-02/I HOLD. Chosen, never assumed. RELEASE HOLD.
