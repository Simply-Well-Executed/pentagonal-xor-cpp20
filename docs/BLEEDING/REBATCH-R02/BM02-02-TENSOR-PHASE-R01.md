<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# BM02-02 tensor ordering and phase qualification candidate R01

Entry PR703 170e101cd1f917b7556759065f9cee11a5ee1729, tree dd78ce8ac9bc96fde38995b3ec08ff933af92287. Scope: separate [mathematical LAB](MATH-LAB.md), not VOXUM CAT replacement, physical experiment, PE selection, or storage/transport adoption. No independent reviewer submission at entry. [Prior CAT qualification](../DEBATE_VOXUM_CAT_QUALIFICATION_R02.md) remains unchanged and covers a different restricted state family. [Header](../../../shared/BIOFIZZ_BM02_02_TENSOR_PHASE_R01.hpp), [fixture](../../../tests/BIOFIZZ_BM02_02_TENSOR_PHASE_R01_test.cpp). No core dependency, build or workflow change.

## Exact representation and bounds

Store four complex numerators z in ordered basis 00,01,10,11, with real/imag each a+b sqrt(2), signed integer a,b in [-2,2]. Amplitude z/sqrt(D) with integer 1<=D<=96. Require sum |z|^2=(D,0) in the quadratic ring; irrational terms must cancel exactly, not be discarded. sqrt(2) irrational makes coefficient equality exact. Not a general complex-state representation. No floating point or rounding. Multiplication (a,b)(c,d)=(ac+2bd,ad+bc). Complex product coefficient magnitudes <=24 real coefficient and <=16 radical coefficient; determinant difference <=48 and <=32. Norm(det) coefficient bounds 8704 and 6144 respectively. Joint matrix entries <=24 and <=16 per component, XX/XY <=96 and <=64; D^2<=9216. All admitted operations fit signed W64; all raw fields guarded before arithmetic or negation, unknown extreme fields fail closed. Output staged; no storage atomicity. Source is copied, and verifier compares every field to recomputation from externally supplied expected source; same-author/shared implementation, not independent oracle or authentication. Co-corruption remains possible. Representation equality is not physical equivalence: global phase or alternate scale can represent the same physical ray.

## Phase witnesses

rho[i,j]=z[i]conj(z[j])/D. det_squared=|z0 z3-z1 z2|^2/D^2; for normalized pure states separability iff determinant zero. XX=2 Re(rho03+rho12), XY=2 Im(rho12-rho03), with Pauli convention Y|0>=i|1>, Y|1>=-i|0>. Signed phase witness cannot be replaced by computational-basis probabilities.

| Case | D | det numerator (a,b) | XX numerator | XY numerator |
| --- | --- | --- | --- | --- |
| napkin | 4 | (2,0) | (0,2) | (0,0) |
| singlet | 2 | (1,0) | (-2,0) | (0,0) |
| triplet | 2 | (1,0) | (2,0) | (0,0) |
| product | 4 | (0,0) | (4,0) | (0,0) |
| phase_flip | 4 | (4,0) | (0,0) | (0,0) |
| imag_plus | 2 | (1,0) | (0,0) | (2,0) |
| imag_minus | 2 | (1,0) | (0,0) | (-2,0) |
| radical_cancel | 6 | (0,0) | (0,0) | (0,0) |
| bound96 | 96 | (0,0) | (-32,0) | (0,0) |

Napkin state retains 1/2,1/2,sqrt(2)/2,0; determinant squared 2/16=1/8. Singlet and triplet share diagonal weights and determinant squared 1/4 but XX differs -1 versus +1. Uniform product and sign-flipped state share four probabilities 1/4; determinant squared changes 0 to 1/4. Imaginary plus/minus Bell-like states share weights; XY changes sign. A radical-cancellation control and maximal D=96 case admit; a lone 1+sqrt(2) numerator over sqrt(3) fails normalization. These are mathematical statements for pure states, not Bell-test or spin measurement evidence. XX/XY are selected witnesses, not universal tomography; full complex joint is retained.

## Author-model and native fixture

Executed same-author exact BigInt model over all 6,561 Gaussian coefficient tuples (each real/imag in [-1,1], D derived): 6560 admitted, 1 zero tuple rejected, 672 separable and 5888 entangled. Verified 104960 Hermitian cell comparisons, 13120 phase comparisons against direct Pauli action, and 6560 reduced determinant identities. Nine named valid states, one invalid irrational norm, and 16 signed real/imag radical cases checked by model; populations overlap. Native fixture authored Gaussian enumeration with separately expressed scalar determinant and phase formulas, named cases, 3 phase substitution pairs (including changed metadata and co-copied source control), 576 single-component matrix mutations, 45 other witness mutations, 64 extreme component probes, five denominator extremes and three normalization rejects. These fixture challenges are NOT native executions. No physical preparation or hardware claim.

Independent reviewer must freeze expected values and post-build cases, inspect source and actual MSVC x86/AMD64 /O2 receipts under approved offline tools and aggregate 4GiB / 4096-page admission. Fixed named checks may constant-fold; Gaussian loop is authored runtime but not proof of runtime-varying input. Actual peak/ISA/import/helper and independent PENCE evidence pending. No new dependencies, STD/POSIX, CUDA, physical quantum resources, build registration or optimization claim. Textual status; assistive review pending. Preserve historical runs. BM02-02 author candidate delivered, acceptance HOLD, native NOT_TESTED, release HOLD. Chosen, never assumed.
