<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR / GIGA-to-KiBi WATTAGE projection R02

Entry PR703 4efd1c02bb3a8c1b770d7406d8db1f5185495f3d. User explicitly approved the preceding GIGA-to-KiBi projection and requested BIOFIZZ integration. Project-local display coordinate labelled W, not calibrated SI power. Preserve prior [JIG R01](QUASTAR-JIG-FREQUENCY-R01.md) header blob 874b7a18dcfbc82e169722c770557cd26a53381e and [PLANQUE bridge R02](BINOMIALPHASINGQUASTAR-PLANQUE-BRIDGE-R02.md) header blob d51ace1389273601d86e07a474544a51d10137b3. BT02-04 author supplement; no new lots or independent acceptance.

## Formula and exact custody

f=n/d Hz, base=59997/1000 Hz. DELTA=f-base. Display W=DELTA*1000000000/1024=DELTA*1953125/2. Decimal GIGA, binary KiBi. Numerical scaling only, not conversion of Hz or bytes to SI watts. Keep negative, zero and positive values; no rounding, saturation or truncation of frequency. On the 0.0001 Hz grid f=k/10000, W=(k-599970)*3125/32. Examples 60.0054 Hz (last selected synthetic UI value) -> 8203.125 W display; 60.0074 -> 10156.25; 60 -> 2929.6875; 59.997 -> 0; 59.9969 -> -97.65625. These are synthetic numerical examples, not instrument observations. Nonterminating fractions remain rational.

Use WIDE64 without flattening a potentially overflowing numerator. Let r=R01 residual numerator, d=R01 denominator, D=2*d; q=r/D, rem=r%D with C++ truncation toward zero; s=rem*1953125. Whole=q*1953125+s/D, tail=s%D; exact result whole+tail/D. D<=2e12, |s|<3.90625e18, |q|<=500000030 for R01 input domain, whole magnitude <1e15. All intermediates fit signed 64 bits. No float, CRT math, approximation or narrowing. Tail may be negative including when whole=0. Verification rederives from original frequency; recovery returns original unreduced source only after exact check, not reconstruction from display alone. Source IDs do not authenticate inputs.

## Integrated entry point

Retain CALANDER trace journal, REVORIE, four-founder QUASTAR assembly, 48:1 PLANQS/PLANQUE, historical FAECALCULATOR, TERSILE, CHARACTERISTIC, DECIBELLES and VOLTOHMS as distinct evidence. New evaluate requires same closing cycle for frequency, three matching supplied inverse JIG witnesses, and both route projections (positive energy and volumes plus independent voltage). Reuse existing route evaluator twice with explicit route tags; preserve original input. Deliberately stricter combined admission than individual route APIs. Does not execute mathematical JIG inverse, actual PiPi/BiDi transport, acoustic log rendering or physical power calibration. No durable journal append, no hardware operation. Standalone exact project remains usable without supplied consensus but cannot claim integrated acceptance. Reconciliation or missing route evidence rejects without output mutation. No averaging.

## Evidence

[Source](../../../shared/BIOFIZZ_QUASTAR_WATTAGE_PROJECTION_R02.hpp), [MSVC fixture](../../../tests/BIOFIZZ_QUASTAR_WATTAGE_PROJECTION_R02_test.cpp). Author-side BigInt oracle checked 8461 cases (201 grid, 36 boundary/fraction pairs, 8224 small rational pairs), exact reconstruction identity and signed bounds; not C++ execution or independent evidence. Fixture includes positive/negative/zero, domain bounds, mutated output, exact original recovery, integrated same-cycle two routes, disagreement and absent voltage. Native MSVC x86/AMD64 O2/Od, actual transitive CRT/CRE/STD/POSIX imports, aggregate 4 GiB/4096 pages, independent PENCE, accessibility and physical calibration remain NOT_TESTED. No build or workflow changes; prior source untouched. RELEASE HOLD.
