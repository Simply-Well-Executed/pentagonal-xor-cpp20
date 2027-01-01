<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR N/B/G / ITEM03 exact rational author challenge R01

Entry PR #703 HEAD c4a1e9012f8ad4c9e421f7f07c8cab7b41b0f941; branch bleeding/universal-bleed-r01. User explicitly authorized additive native MSVC C++20 regression preparation, exact rational proof and attribution reconciliation. BT02-04 author LAB only. [R03 inventory](QUASTAR-ADDITIVE-INVENTORY-R03.md), [R02](QUASTAR-TONAR-PROMIBARB-R02.md) and [ITEM02](QUASTAR-SENSORY-ITEM02-R01.md) retained. No gate accepted, no new denominator or source policy.

## Source lineage and scope

R02 STARSTAR lookup a8d34c4234be04263aaa2a5c8219dd4891ff8c03 obtains a coefficient from TONAR HEXIBITE R01 1a11eb893267611e7f96d01c474be5b13adcd362, then sets ARC separately via profile switch. N and G coefficient constants are from ARCTANGENTAL COREAO R03 5cd34455f1b650f1de7e653b40d99d04acb4fdb7; B is R01 ACCELERATED. All read at entry revision. R02 fixture c86a8081382d994650eae892752fc7e82c83e1db and ITEM01/02 fixtures 4e66be729cb0f0da14e9b71ae2f92af23985082d / 62068cd2227465dbd2ef5d37b756eec869b2bd52 are frozen.

| Profile | Exact reduced coefficient n/d | 100 times coefficient X | ARC E (J, symbolic marker) |
|---|---|---:|---:|
| N | 1337/100 | 1337 | 666 |
| B | 4444/25 | 17776 | 999 |
| G | 1111/25 | 4444 | 1388 |

Coefficient is a project-local scalar, not a physical frequency or energy conversion. ARC labels are symbolic. Taste stays provisional. Separation means distinct stored fields and source assignments, not probabilistic independence or permission to admit arbitrary pairs. For the three admitted profiles both fields are determined by profile; a lookup mapping exists in either direction on these three distinct values. No general conversion is established.

## PENNYWORTH exact proof

All denominators divide 100; gcd of each numerator and denominator is 1. Hence X=n*(100/d) is exact, without floating point or rounding. B=4*G because 4444=4*1111 with equal denominator. But E_B=999 < E_G=1388. Thus coefficient order N<G<B and ARC order N<B<G differ; no increasing mapping fits the data. N->G shows increasing X and E, so no decreasing mapping fits either. No monotonic map in either direction between X and E fits all three records.

For ordered pair i,j use D(i,j)=X_i*E_j-X_j*E_i. A common proportional E=k*X would require D=0 for all pairs, but:

| i/j | N | B | G |
|---|---:|---:|---:|
| N | 0 | -10503153 | -1103948 |
| B | 10503153 | 0 | 20233532 |
| G | 1103948 | -20233532 | 0 |

D is antisymmetric with zero diagonal. Even a common affine E=a*X+b fails the collinearity requirement:
(17776-1337)*(1388-666)-(4444-1337)*(999-666)
=16439*722-3107*333=10834327, nonzero.
This rejects common proportional and affine models for these exact points, not every possible nonlinear function or statistical dependence.

For n,d>0 and k in 1..128, (kn)*d=n*(kd); adding one to only the scaled numerator changes the cross product by d; adding one to only the scaled denominator changes it by n. These are mathematical reference controls, not an existing production normalization API. Raw n/d representation is preserved.

## WIDE64 bound and challenge census

Canonical fields checked against literals before arithmetic. Signed W64 products: n<=4444, d<=100, k<=128, scaled n<=568832 and d<=12800; even a deliberately broad mutated cross-product bound 568833*12801=7281631233 fits signed 64-bit. X<=17776, E<=1388; pair and affine product magnitude <=24673088 each (difference <=49346176). No division by zero, narrowing, rounding or source mutation. gcd uses positive bounded canonical operands.

| Challenge family | Authored count per traversal |
|---|---:|
| Direct coefficient valid / invalid | 3 / 15 |
| Fresh STARSTAR valid | 3 |
| Crossed seeds (profile x coefficient x energy) | 27 seeds |
| Seed overwrite valid / invalid | 81 / 135 |
| Total lookup calls | 237 (87 positive / 150 negative) |
| Reduced-fraction and centi conversion | 3 each |
| Exact rescaling equivalence / single-field perturbation | 384 / 768 |
| Ordered pair witnesses | 9 triples (delta X, delta E, determinant) |
| B/G scaling and rank reversal | 1 combined assertion |
| Affine residual | 1 |

Author-side exact integer reference arithmetic enumerated 384 scale equivalences, 768 non-equivalences and the 27-seed cardinalities; pair tables and affine residual computed independently of C++ lookup. No native code executed. The C++ fixture expects valid lookups to replace both numerical fields canonically, invalid lookup to preserve every represented field (not raw padding). Crossed seeds are not production inputs to a new setter. The test does not prove arbitrary numerical pairs admissible or all possible corruption detectable. Existing ITEM01 and ITEM02 counts remain separate.

Fixture: [BIOFIZZ_QUASTAR_NBG_ITEM03_R01_test.cpp](../../../tests/BIOFIZZ_QUASTAR_NBG_ITEM03_R01_test.cpp). Static assertions and main; exit 0 expected, 1 qualification flags, 2 canonical/math, 3 seed controls. Native Windows MSVC C++20 only; /Od and /O2 on approved Win32 and AMD64 offline host. No new standard headers, third-party dependencies, runtime network, production registration or workflow modification. Optimizer may fold constexpr cases; source counts are not emitted-call evidence. Native NOT_TESTED; compiler/linker/source/binary hashes, actual imports/defaultlibs/startup/ISA/CRE/STD/CRT/POSIX and aggregate 4 GiB /4096-byte page evidence pending. Textual tables and exit meanings provided; assistive verification NOT_TESTED. Full root 0BSD PENNYWORTH, append actual Git blob identities; independent PENCE pending.

Entry PR open/draft/unmerged; reviews none returned; existing workflows two success, two pending, one failure (EXCITE), not this fixture's native receipt. No manual dispatch or rerun. Preserve 37 conversation items, 18 core lots /36 gates /57 edges, four math lots, 15 SDC lots, six BT02 supplement lots. Next author item 04 ordered PHASE-SHIFT-KEYSVINLINE; numeric transform undefined. BR02-01/I and BR02-02/I independent decisions remain HOLD. Chosen, never assumed. RELEASE HOLD.
