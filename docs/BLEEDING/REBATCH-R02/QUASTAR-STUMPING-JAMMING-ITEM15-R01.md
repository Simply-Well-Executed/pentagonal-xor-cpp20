<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR STUMPING x JAMMING / ITEM15 author challenge R01

Entry PR #703, bleeding/universal-bleed-r01, HEAD 8f1c6ba205c1c35f1862cdaf302d0e8d545b6727, parent 15d4d15cd0a35ac22fba61ad1bd8d5706993518d, tree 9d9fd31041630c02a1063c2b9d82529423a5218e. User authorized ITEM15 additive BT02-04 LAB work via R04 changeover. Preserve production, ITEM01-14 and frozen 37-item inventory; no new gate or acceptance. Entry attribution c4a757dc5874d46dade4affd22941cdc2319ab5c; all 31 prior ITEM01-14 inventory/fixture/record/review rows matched current recursive Git tree. Root AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11, STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a, LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693.

## Authority and counterpoint

Frozen [TONAR PROMIBARB R02](../../../shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp) a8d34c4234be04263aaa2a5c8219dd4891ff8c03; [HEXIBITE R01](../../../shared/BIOFIZZ_QUASTAR_TONAR_HEXIBITE_R01.hpp) 1a11eb893267611e7f96d01c474be5b13adcd362; [inventory R03](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be; [ITEM13 fixture](../../../tests/BIOFIZZ_QUASTAR_GROUND_SPIKE_ITEM13_R01_test.cpp) 6eaa0be023b6627f3024534da56a57a912862875; [ITEM14 fixture](../../../tests/BIOFIZZ_QUASTAR_BULLSEYE_ITEM14_R01_test.cpp) 8405926fc6624770b3fc34a65f7f10e95b010fdc. R02 notes 235442f3abf0734c0c4da29cc8e61bc5f56cef31. R13/R12 semantics unchanged. Comparison and literal reception helpers adapted from ITEM14 first-party work. Exact ratio type JIG_FREQUENCY_R01 874b7a18dcfbc82e169722c770557cd26a53381e has zero-initialized n,d; comparison helper separately named to avoid ADL with JIG's existing same(Ratio,Ratio).

STUMPING is the local description of excessive suppression; attenuation is reduced signal power, not proof of excessive suppression, and interference is a separate reported power component. JAMMING is the reported reference tag, not a physical determination of cause or intent. GROUND is the logical reference, not gain, and SPIKE is separate. Reference tags 1,2,3,4 are GROUND,SPIKE,STUMPING,JAMMING_REPORTED respectively; RF Ground and ESD are different namespaces. No physical jamming, RF emission, listening, receiver configuration or operational threshold optimization. Identical synthetic power tuples may accompany different reference tags; neither a low metric nor a nonzero residual diagnoses a report. Distinct IDs are declared provenance, not proof of independent physical measurements. Preserve original tags and values even when blocked.

## Corpus and arithmetic

Five signed residuals -3,-2,0,2,3 at t=2; literal target order MISS,BULLHORN,BULLSEYE,BULLHORN,MISS. Four reference tags above. All canonical E frames and declared-valid integrity. Synthetic linear power in pW; threshold 5/1 is the existing illustrative fixture value, not a new policy or hardware setting.

| Level case | Signal | Carrier | Noise | Interference | Raw ratio | Available | Strictly above |
|---|---:|---:|---:|---:|---|---|---|
| Baseline |60|30|10|5|90/15|yes|yes|
| Lower signal, equal |45|30|10|5|75/15|yes|no|
| Lower signal, below |40|30|10|5|70/15|yes|no|
| Separate interference term, equal |60|30|10|8|90/18|yes|no|
| Separate interference term, below |60|30|10|10|90/20|yes|no|
| Zero denominator |60|30|0|0|unavailable|no|no|
| Declared overlapping signal/carrier |60|30|10|5|unavailable|no|no|
| Zero numerator |0|0|10|5|0/15|yes|no|

Zero numerator is an available ratio, not a missing observation. Unavailable ratio retains zero-initialized raw pair, not a valid rational zero. R02 bound: each input <= 10^12 pW, sum <= 2*10^12; threshold fields <=10^6, cross-products <=2*10^18 signed WIDE64. Literal test sums <=90, denominator <=20 and products <=100; no divide, float, rounding, unit conversion or logarithm. Source comparison is exact raw fields. New loop indices are U64 bounded by literal corpus cardinalities; all signed energy adjustment arithmetic uses W64 literals, remainder -1,0,+1 and output 799..1101. No narrowing; source max ID is used as identity only, not in arithmetic.

Direct admit: 4 references x 5 residuals x 8 levels x 8 source cases x 2 output seeds = 2560. Source cases: baseline valid; alternate reference ID U64MAX valid; missing reference source; reference collides with primary; reference collides with integrity; missing declared integrity source; missing interference source; interference/noise source collision. All source-invalid cases reject structurally; both valid ID cases retain complete original Reception, target, raw metric, canonical decoded fields and eligibility. Seeds: prior eligible and deliberately malformed stale eligible. Reject preserves prior fields exactly (represented fields, not padding); no mutation of input. Expect 640 structural true, 1920 false, 4 local eligible. Each of STUMPING and JAMMING has 160 structurally true and zero eligible; neither is merged with the other.

Integrated evaluate: 4 x 5 x 8 x 6 energy scenarios x 3 routes x 2 energy modes = 5760 structurally true expected. Routes passive K, beacon Ka N-G, beacon Ka N-B; passive and powered energy modes remain independent of route. Six energy scenarios:

| Scenario | Signed residual (uJ) | Disposition |
|---|---:|---|
| Balanced bonding reported, no ESD reported |0|REVIEW|
| Balanced isolation reported |0|HOLD|
| Positive unaccounted |+1|HOLD|
| Negative unaccounted | -1|HOLD|
| Balanced ESD event |0|STOP|
| Isolation plus negative unaccounted plus ESD event |-1|STOP|

Synthetic incident 1000, auxiliary 0 or 300, base output 800 or 1100, other 50, heat 100, stored 50, adjusted output = base output - signed residual. Positive/negative residuals retained, STOP takes priority over imbalance/isolation. Expected 960 REVIEW, 2880 HOLD, 1920 STOP. 36 local eligible, 6 final eligible, 4 modeled CAST, 1920 passive routes and zero passive CAST. 2880 combined structurally accepted STUMPING/JAMMING cases (1440 each), zero local/final eligible or CAST. Compare every represented Request/Witness member including topology, signed Duplex, Hop, phase metadata, original Reception, decoded slots, exact levels, all energy source/ratio/flags and final gates; stale seed must be fully replaced on successful evaluate even for blocked payloads.

Integrated reject: four reference tags x eight mutations x two seeds = 64. Six invalid reception source cases above, duplicate energy term ID and mismatched Hop cycle. All expected false; compare all represented fields of retained output and unchanged input. Not exhaustive for all malformed integrated inputs or C::bind. Deliberately stale eligible output is a retention sentinel, never evidence of a fresh payload. Callers must respect the returned structural status. Full cross-record source namespace, global replay and actual FCS remain outside this item.

| Direct runtime API | Authored calls | Expected true | Expected false |
|---|---:|---:|---:|
| admit |2560|640|1920|
| evaluate, structural matrix |5760|5760|0|
| evaluate, rejected retention |64|0|64|
| Total |8384|6400|1984|

Counts independently enumerated in author-side integer model; no C++ execution. Prior 2471580 + 8384 = 2479964 authored API occurrences across 15/37 items, with overlap; these are not unique inputs, physical observations, instructions, native runs, accepted gates or empirical statistics. Overlap with ITEM13/14 intentional as reference/source and target/route controls; new Cartesian product includes separate power-component changes, signed energy imbalance and invalid integrated retention. No deduplicated global corpus claimed. Static flags excluded from counts. No policy migration; CLEAN_FOLD/NEAT_FOLD not an optimization claim.

## Qualification and handoff

[ITEM15 fixture](../../../tests/BIOFIZZ_QUASTAR_STUMPING_JAMMING_ITEM15_R01_test.cpp), blob 1c0c2e950e066076aaf5e55243a0011d97682fef. MSVC-only Win32/AMD64 C++20 /Od and /O2 intended; no new standard headers, allocation, CRT math, POSIX or networking, no new registration or workflow. Exit 0 expected; 1 entry flags, 2 direct matrix, 3 integrated matrix, 4 reject retention, 5 final flags. Text table and exit meanings for accessible review; native accessibility checks pending. Native NOT_TESTED, executed count 0, no actual source closure/binary/CRE/STD/CRT/POSIX/defaultlib/startup/ISA/4GiB aggregate/4096 page admission receipts. Independent PENCE HOLD; root exact 0BSD notice preserved and registry append-only. Explicit user authorization covers author work only. Existing QUADDI NI and DIAERY success, EXCITE and Checks failure, PR-PARITY in progress at entry; combined status list empty, no submitted reviews returned. No manual dispatch/rerun, release, merge, force push or main changes. Core 18 lots/36 HOLD NOT_TESTED gates/57 edges; independent BR02-01/I and BR02-02/I HOLD. Other four math, 15 SDC and six supplemental lots unchanged. Next ITEM16 PROMIBARB local metric characterization; ITEM17 raw dBi markers, ITEM18 exact linear ratio remain separately scoped. R04 exploratory BOTH Duplex, CRC, AIRGAP, 412, XYZ, NORP NULL remain unadopted here. RELEASE HOLD.
