<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# MATH OMEGA R01 / BIOFIZZ orientation bridge

PR #703, entry HEAD d316e692832f3c8e944bc8edc77b8c291f44bf2e, branch bleeding/universal-bleed-r01. User explicitly selected Working OMEGA (theta U+03B8) and Resting OMEGA (omega U+03C9), with omega=pi/4 (QUART), and requested integration into MATH C++20 and BIOFIZZ. In standard mathematics these letters are theta and omega; omega here is a reference angle, not angular velocity. This is additive author LAB, no mutation of prior records or production ABI. Source authority: [MATH R01](QUASTAR-MATH-R01.md); [aperture R01](QUASTAR-CANDIDATE-F-APERTURE-R01.md); isolated Candidate F leaf blob 7dad8f5d9fd8008aa646e5f83ad8c087033dc5f2. No numerical phase inferred from symbolic N/G -> A or N/B -> AC.

|New artifact|Exact Git blob|
|---|---|
|[MATH OMEGA kernel](../../../shared/BIOFIZZ_MATH_OMEGA_R01.hpp)|07532468170b45e923490c96da039453d4e85f63|
|[BIOFIZZ OMEGA bridge](../../../shared/BIOFIZZ_OMEGA_BRIDGE_R01.hpp)|d08b5f04c2b9999d69cc8e1c43f447d2c2830147|
|[Regression](../../../tests/BIOFIZZ_MATH_OMEGA_R01_test.cpp)|83680bd3d44bc84ee087094cc4fb979135a8ff8d|

## Exact representation

Working OMEGA theta=q*omega=q*pi/4, with q=D/45 for a degree input D; equivalently theta=(D/180)*pi. Accept signed rational source n/d, |n|<=10^12, 1<=d<=10^9, with unit degrees, pi_multiple or quart. Preserve original n,d and tag; separately reduce converted ratios to positive denominator. No numeric approximation of pi. Unwrapped degrees, multiplier of pi and quarts retained even at closure. Distinguish geometric closure modulo 8 QUART (2*pi) from optional double-cycle closure modulo 16 QUART (4*pi). These are two different periodic representations, not a claim that ordinary circles require 4*pi, and not a spinor model. Negative angles reduce using a nonnegative Euclidean remainder. A QUART is 45 degrees, an eighth of an ordinary circle; name is project-local.

|Degrees|pi multiplier|QUART|phase modulo 8|phase modulo 16|
|---:|---:|---:|---:|---:|
|-45|-1/4|-1|7|15|
|22.5|1/8|1/2|1/2|1/2|
|45|1/4|1|1|1|
|90|1/2|2|2|2|
|360|2|8|0|8|
|720|4|16|0|0|

All multiplications in signed WIDE64, max absolute numerator <=180*10^12, max converted denominator <=180*10^9; quart denominator <=45*10^9, phase modulus <=16*45*10^9. gcd has nonzero positive result for validated inputs; negation of bounded numerators safe. Internal helpers reduced/phase have validated-input preconditions and are not standalone arbitrary-input APIs. Invalid unit/domain preserves previous represented output. Canonical output may exceed input cap when changing units (e.g. max pi multiple to degrees); exact representations retained but re-input outside admitted domain rejects. Do not claim all cross-unit roundtrips at bounds. No rounding.

## Exact trig on the QUART grid

Use eight unit-circle positions modulo 8. Sine/cosine have symbolic forms 0, signed 1, signed sqrt(2)/2; tangent exactly 0 or +/-1 when defined, pole when cosine zero. Fractional QUART accepts angle representation but trig state is off_grid, not a zero or mathematical undefined value. Tangent at a pole has placeholder storage zero, never numeric evidence. No general trig, inverse trig, floating point or physical phase. Counterpoint: this symbolic lattice cannot replace arbitrary-angle trig without separate exact/approximation contract.

## BIOFIZZ upgrade

New route_orientation adapter preserves independently supplied nonzero distinct route/angle source IDs, canonical ordered symbolic route, explicit angle and trig witness. Symbolic numeric_defined remains false even when external angle is known. No route-to-angle inference, CAST authorization, measured RF or invented phase. Layout adapter uses existing frozen aperture classifier, maps its signed centered coordinate t=x-8 to q=t by explicitly chosen layout convention (one QUART per slot); preserves signed coordinates, original aperture margin and inside classification. Same geometric phase does not erase slot identity; e.g. 4pi vs 0 retain distinct unwrapped angles. No new score, no modified historical fifteen-slot parabola. Source-only dependency chain includes only new MATH OMEGA, existing isolated F leaf and aperture/parabola headers; no legacy STD path introduced. No production integration or claim of speedup.

## Regression evidence

Authored fixture: runtime 1441 integer degree values -720..720, three conversion calls per value (4323); 33 QUART-grid trig calls; 11 control conversions and 3 trig controls; 5 route calls and 123 layout calls (120 regular + seed + 2 invalid). Total 4498 top-level authored API calls per successful runtime traversal, excluding nested adapter calls and compile-time repeated assertions. Tests retain full represented MATH fields on invalid conversions; selected bridge fields tested, not complete nested field equivalence. Independent author-side exact BigInt rational arithmetic checked 1441 integer degree conversion identities (not execution of C++); layout enumeration 64 inside, 56 outside. On integer-degree oracle, 25 defined grid tangent positions, 8 grid poles, 1408 off-grid. The latter census is analytical, not a separate native test corpus. Native MSVC x86/AMD64 /Od and /O2, compile/link/run, constexpr compiler limits, preprocessing/import/defaultlib/ISA/helper audit (64-bit division/remainder on x86), 4GiB aggregate/pages, CRE/CRT/STD/POSIX, independent PENCE/POSH and accessibility review NOT_TESTED or pending. Textual names and exact tables provided. User approved author implementation, not independent release. Author chose bounded rational domain and layout projection; no external code or workflows. Existing STD remediation remains open. RELEASE HOLD. Chosen, never assumed.
