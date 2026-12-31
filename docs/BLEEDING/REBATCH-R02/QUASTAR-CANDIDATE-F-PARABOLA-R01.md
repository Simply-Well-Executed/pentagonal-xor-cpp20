<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# Candidate F / PENTAPI third expansion and parabolic unfolding R01

PR #703, entry HEAD cf3cd3a509edb70d0a7d7f764a2488e3ef71064c, branch bleeding/universal-bleed-r01. User requests five additional ligands and unfolding all onto a parabola in standard quadratic form. Scope: additive F-only author LAB. Retain [first five visual references](QUASTAR-CANDIDATE-F-INTEGRATION-R01.md) and [F1-F5](QUASTAR-CANDIDATE-F-LEAF-R01.md) unchanged. Interpret "all" as all fifteen visual ligands in upload order across three batches; slot is new layout metadata, not identity or a new score. Header [PARABOLA R01](../../../shared/BIOFIZZ_CANDIDATE_F_PARABOLA_R01.hpp) blob 736a7613dfaa22f7e392fa88fd76f572d996a9cf; [fixture](../../../tests/BIOFIZZ_CANDIDATE_F_PARABOLA_R01_test.cpp) blob e4643b13442fcf8b62957a6b13eddc26b5210a38. No production or protocol mutation.

## F6-F10: source observations and new bounded operations
Sampled frames at 12%,40%,70%,92% of each clip's frame interval. No audio reviewed; no external media copied into Git. SHA-256 of uploaded source bytes:

|Ligand|Source visual and mathematical development|SHA-256|
|---|---|---|
|F6|Digit-sum division examples 24/4=6, 72/8=9, 48/4=12, 27/3=9. A shortcut is valid only when 10a+b=d(a+b), equivalently (10-d)a=(d-1)b. E.g. 24/6=4, not 6. Guard before output.|8b163889d34adb9b358f152fdd3034a22da3d449a8d42e937deef132468bc8b6|
|F7|Physics quiz: rho density, mu friction coefficient, omega angular velocity, Delta change in quantity, F force, v velocity, lambda wavelength. Context-specific code-point tags, not universal meanings or interchangeable units; lambda answer inferred from displayed choices and conventional quiz context.|f3c393b908af02875f21117fac334c2c111014cc01271fe58dfbc087feb73b47|
|F8|Whiteboard 2*x^x=18*x; for x>0, x^(x-1)=9. x=3 satisfies; integer LAB domain 1..9, only 3 qualifies. Positive reals have another root approximately (author numerical bisection: 0.0895224340023471); not a general root solver. For x>0, derivative of (x-1)ln(x) is ln(x)+1-1/x, negative below 1 and positive above 1; limits at 0+ and infinity are +infinity. Exactly two positive real roots. Do not infer global uniqueness by matching exponents with different bases.|61d7fac5a81a59253a72866b629305e1f5ee0637a0f434997fbb2f2e72a7a792|
|F9|Bungee illustration includes force, gravity and elastic energy. Ideal linear spring E=k*d^2/2 and restoring force -kd for signed displacement; retain twice-energy exactly. Not a real bungee trajectory, safety calculation, or clinical model.|dd85c739d4ab2bce096fb3f595a99b28496301b09bc6754677467f4237d81c55|
|F10|633/3=211; digitwise division works here because each digit divides exactly. General long division carries prior remainder r, n=10r+digit, q=floor(n/d), r'=n-dq. Example 635/3=211 remainder 2; 624/3=208 with carry. Preserve remainder, reject zero divisor.|6a94f846b078808e99fdea61ef1b8f516f78504eaf2de4d1d9805e61b968e5b2|

## All fifteen on one parabola
Choose the design coordinate x=1..15 (upload order), vertex h=8, vertical scale 1, offset 0. These are author-proposed layout choices, not fitted measurements. Define t=x-8. The dimensionless ordinate y=t^2 gives standard expression y=x^2-16x+64, or x^2-16x+64-y=0 at a fixed ordinate. For an ideal spring only, normalize by E_ref=k*l_ref^2/2 at k>0 and l_ref>0, displacement d=l_ref*t; then E/E_ref=t^2. No other ligand is thereby a physical energy measurement or quadratic law.

|Slot x|Retained ligand reference|t|y|
|---:|---|---:|---:|
|1|Twins multiplication|-7|49|
|2|Function graphs|-6|36|
|3|Orbital geometry|-5|25|
|4|Wave-particle research boundary|-4|16|
|5|Base-ten powers|-3|9|
|6|F1 fraction cancellation|-2|4|
|7|F2 rational operations|-1|1|
|8|F3 rotational dynamics|0|0|
|9|F4 radical transformation|1|1|
|10|F5 exponential reversal|2|4|
|11|F6 guarded digit sum|3|9|
|12|F7 semantic symbol tags|4|16|
|13|F8 self-power integer witness|5|25|
|14|F9 elastic energy|6|36|
|15|F10 decimal remainder transport|7|49|

Exact checks: vertex (8,0), symmetry x and 16-x, first differences -13,-11,...,13, second differences +2, sum y=280. y alone aliases mirrored slots: 7 pairs and one vertex. Retain slot and source IDs; x can be recovered from the signed centered coordinate, not y alone. No averaging heterogeneous source quantities or mutating their witnesses. At any chosen ordinate Y>=0, x=8 +/- sqrt(Y), and delta=4Y; restrict to integer slots and domain for layout inverse. The 15-point layout is an embedding chosen by design, not a reduction of the fifteen distinct mathematical relations to an equivalent scalar.

## Regression and qualification
Header zero include directives; standalone fixture has only that project header. F6 810 domain calls (14 accepted, 796 rejected), plus five malformed controls. F7 7 accepted/3 rejected; F8 9 bounded inputs (one root)/2 invalid; F9 76 accepted/4 invalid; F10 2104 accepted/4 invalid (2100 step census, three literal example steps and one maximal control); geometry 16 accepted/3 invalid (one repeated vertex seed). 3043 authored API calls per full traversal, expected 2226 accepted and 817 rejected; these are counts of structural results, not number of roots, not native receipts. Author exact enumeration of F6 and geometry confirmed 14/796 and sum 280; other counts are loop derivations. All records check represented fields; no padding comparison. Bounded source proof: digit-sum product <=162, self-power <=9^8=43046721, spring intermediate magnitude <=10^18, division n<=9999999999, quotient digit <=9, remainder<d; layout centered magnitude <=7, square<=49. All arithmetic WIDE64 before evaluation. No rounding or external code. Native compile/link/run NOT_TESTED; MSVC constexpr limits, actual preprocessor/compiler helpers (including x86 division), defaultlibs, CRE/CRT/STD/POSIX, ISA, aggregate 4 GiB and 4096 pages remain unqualified. Textual table/labels provided; assistive review pending. Independent PENCE and native qualification HOLD. No workflows added, no production wiring, no merge, no release. Existing F leaf and prior evidence remain unchanged. Chosen, never assumed.
