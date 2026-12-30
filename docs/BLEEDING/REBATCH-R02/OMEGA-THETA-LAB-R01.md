<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# GLASSCANON preparation: OMEGA / THETA_LOCAL R01

EXPLORATORY LAB supplement, not a new numbered core or math lot. Entry PR703 HEAD 4e9d61627ce37d850f0913c932705fc87f7965e4. User authorizes an additive candidate for omega and Turned W, not final GLASSCANON, independent acceptance, hardware use or release. Original four BM02 lots, dependency graph and all historical records unchanged.

## Historical source custody

- [Inverse-square symbolic omega](../../../shared/euler_pi_inverse_square.hpp), blob 84e1d36c55cfc0e7727222ddafa407869c3128f0: symbolic intensity (P*e^(-alpha*omega))/(SigmaPi*omega*omega); explicitly not numerically defined in that symbolic substitution. Its numeric radius witnesses are separate.
- [Geometry omega](../../../shared/sigma_form_geometry.hpp), blob 8581825f8d3be798de4a3f92f7658299719b4a45: damped wave and inverse-square intensity. No resistance identity.
- [FLEC physical omega](../../../shared/BIOFIZZ_FLEC_R08_PHYSICS.hpp), blob 25920426964b6fcf9db9927851ca26be22aa1f55: angular-frequency convention.
- [Statistical Omega](../../../shared/sigma_penta_ping.hpp), blob c20f031e5565ccceb7f7bed72eb07129114ff3af: mode/range/frequency/tie, not electrical resistance.

Do not overwrite or conflate these meanings. New independent namespace in [header](../../../shared/BIOFIZZ_OMEGA_THETA_LAB_R01.hpp) and [fixture](../../../tests/BIOFIZZ_OMEGA_THETA_LAB_R01_test.cpp).

## Source formulation and unresolved parsing

User wording: passive y=mx+mx+b^2 f(x):inverted inverse square law; active y=mxC=PASSIVE RESISTANCE/mx+mx+b^2; C also described as Turned W or passive resistance. Two mx roles equally weighted, stored separately, each m*x. Project-local PARADE versus PARABOLA is not conventional conic terminology. OMEGA is lowercase omega U+03C9 (UTF-8 CF 89); THETA_LOCAL is Turned W U+028D (UTF-8 CA 8D). Greek theta U+03B8, SI ohm U+03A9 and mho U+2127 are distinct and not accepted aliases. Numeric codepoint identity, not glyph resemblance.

Explicit test profile, not assumed source semantics: all inputs dimensionless signed integers |m|,|x|,|b|<=64, x!=0; f(x)=x^2, as the reciprocal of the unit inverse-square 1/x^2 on its nonzero domain. Group multiplication of the entire sum, D=mx_left+mx_right+b^2, P=D*f(x). Parentheses are not explicit in the user wording. This is one candidate, not a frozen interpretation; the alternate passive grouping mx+mx+b^2*f(x) is not implemented. If f has physical units, a scale or different operator, a new reviewed profile is needed.

Three active-side witnesses intentionally coexist, no default:
1. Grouped C=P/D, A=mx*C; D!=0. Exact value C=x^2, A=m*x^3 on this domain only. D=0 is undefined even where cancellation would yield a value.
2. Literal C=P, A=mx*P. This honors the separate statement C equals passive resistance.
3. Conventional RHS precedence P/(mx)+mx+b^2, mx!=0. This is not assumed equal to either active expression.

Example m=2,x=3,b=4: D=28, f=9, P=252. Grouped C=9, A=54; literal C=252, A=1512; RHS=64. Counterexample disproves general equivalence. No physical energy or ohm unit assigned; for ordinary fixed m,b the unweighted sum D=2mx+b^2 is affine, not a parabola. With the selected factor P is generally cubic. SI electrical resistance has unit V/A (ohm), conductance A/V (siemens), energy joules; no accepted physical mapping follows from these equations. NIST SP811 section 4 SI units table: https://www.nist.gov/pml/special-publication-811/nist-guide-si-chapter-4-two-classes-si-units-and-si-prefixes . Never use this LAB to select circuit protection, rate hardware, determine electrical safety or replace validated circuit analysis.

## Bounds, testing and acceptance

ALONZ WIDE64: |mx|<=4096, |D|<=12288, f<=4096, |P|<=50331648, |mx*P|<=206158430208, |P+(mx+b^2)*mx|<=83886080; all fit signed 64 bits before evaluation. Cross-products in fixture bounded below signed-64 limit (RHS comparison <=343597383680). No division except conceptual exact ratios; retain numerator/positive denominator, no rounding; zero denominator represented as unavailable and never selected. Rejected evaluations and selections leave caller output unchanged. No heap, external headers, I/O, network, OS API or standard-library dependency in new source; fixture uses main and may have compiler/CRT startup dependencies, binary audit mandatory. Fixed-size source does not certify 4GiB aggregate containment. No CI registration, no changed toolchain.

Author-side exact BigInt orchestration model enumerated 4,913 inputs, 4624 admitted, 289 zero-x rejected, 56 zero-base and 272 zero-mx controls (overlap permitted); 13488 exact arithmetic comparisons, not native C++ or an independent oracle. Fixture includes matching census, sign/boundary/malformed-profile and glyph controls, explicit counterexample and rejection without output mutation. Native MSVC x86/x64 /O2 and /Od, independently frozen external vectors, binary imports/ISA/CRT checks, actual aggregate 4GiB admission with 4096-byte pages, independent PENCE and assistive review NOT_TESTED. Source-level only. Native and electrical qualification HOLD; no release, no change to any gate or historical formula. User to resolve passive grouping, f semantics and which active witness is canonical before GLASSCANON. Textual codepoints and status preserved. Failure never becomes policy.
