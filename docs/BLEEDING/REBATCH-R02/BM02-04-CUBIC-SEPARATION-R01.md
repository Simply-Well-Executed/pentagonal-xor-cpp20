<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# BM02-04 | Cubic root separation and derivative invariants R01

Entry PR703 HEAD c4ede63bfaad0b2cd9da3c09d37927c60367d6d7, tree 01e714b107c65cc72e952d62299e466e58160f28. User requests the final R02-F mathematical lot. Frozen [MATH-LAB](MATH-LAB.md) f9d70974b31c9faba9cf06c5044ae4cec65129c7 remains unchanged. [Header](../../../shared/BIOFIZZ_BM02_04_CUBIC_SEPARATION_R01.hpp), [fixture](../../../tests/BIOFIZZ_BM02_04_CUBIC_SEPARATION_R01_test.cpp). Same-author LAB candidate only; not a production root solver or physical model. No independent review at entry, no core or SDC gates changed.

## Continuous proof

For f(x)=x^3-3x+k, f'(-1)=f'(1)=0, f(-1)=k+2 and f(1)=k-2. Strict monotonicity on the three intervals gives three distinct real roots exactly for -2<k<2; endpoints give one double root and one simple root, outside gives one real root. For the three-distinct case, sign changes at -2,-1,1,2 put alpha in (-2,-1), beta in (-1,1), gamma in (1,2). Vieta gives sum=0, pairwise product sum=-3, product=-k, and sum of squares=6.

Set beta=p/d with d>0, |p|<d; then k=3 beta-beta^3. This map is strictly increasing on (-1,1) and covers (-2,2). The rational middle-root grid samples a subset of that continuous interval, not every rational k. Factor f=(x-beta)(x^2+beta x+beta^2-3). Define R=12d^2-3p^2. The ordered exact root numerators over 2d are -p-sqrt(R), 2p, -p+sqrt(R). Root gaps have numerators 3p+sqrt(R), -3p+sqrt(R), 2sqrt(R). Since R>9p^2 in the open domain, gaps are strictly positive. No evaluation of a square root is required. Preserve the same radical even when it is a perfect square; coefficient equality is a sufficient formal identity, not a complete numeric equality algorithm for arbitrary radical encodings.

Differentiate or use f'(root)=product of its two signed root differences. The outer derivatives are positive; middle derivative is negative. Sum of signed derivatives is 3*(6-3)=9. Sum of absolute derivatives S=15-6 beta^2, hence 9<S<=15, equality at beta=0 only. Endpoints beta=+-1 are explicitly marked repeated and return S=9 only as a sum over three root slots with multiplicity, not as a three-distinct result. Discriminant Delta=(beta-alpha)^2(gamma-beta)^2(gamma-alpha)^2=27(4-k^2)=27(1-beta^2)^2(4-beta^2). Also (beta-alpha)(gamma-beta)=3(1-beta^2)=-f'(beta). Thus Delta collapses to zero at coalescence; proximity is not identity. Under reflection beta -> -beta, k changes sign and alpha/gamma interchange with negation; S and Delta remain invariant. This is an algebraic relation, not an irreversible mechanical process or empirical physics result.

## Exact domains and custody

Separate admits 1<=d<=512 and -d<=p<=d before arithmetic, preserves p,d even when reducible; invalid returns no derived witness. Classify separately accepts rational k with 1<=den<=512^3, |num|<=3*512^3, comparing against +-2den; does not solve roots for arbitrary k. Store each root/gap as (a+b sqrt(R))/(2d), derivatives over 2d^2, k over d^3, S over d^2 and Delta over d^6. All fractions unfinished, no rounding, no floating point, allocation, STD/POSIX, external dependency or new build target. Largest derived numerator Delta<=108*512^6=1945555039024054272<2^63; d^6<=18014398509481984. Products in the polynomial/Vieta oracle bounded by conservative 1024*d^3; square and derivative comparisons by 128*d^2. Direct discriminant oracle multiplies at most 27*4*d^6, within W64. All arithmetic after admission; no negative value narrowed. Counterpoint: the derivative sum alone cannot establish all three root identities. Check original cubic, Vieta, gaps and discriminant separately. No optimization claim.

## Author evidence

Executed same-author BigInt ring model over d=1..256, p=-d..d: 65536 interior representations, 512 repeated endpoint controls, 66048 doubled-scale comparisons, 198144 cleared polynomial identities, 198144 Vieta/square-sum identities, 198144 derivative identities, 264192 gap identities, 66048 discriminant comparisons. Zero mismatches. Equal rationals repeat by design; these are not independent samples. The C++ fixture authors the same full grid plus exact checks for doubled representations, invalid extreme values, direct k classifications and a runtime decimal transport. Example args: 1 2 3 -> 0; -1 1 2 -> 0; 1 1 3 -> 20; 2 1 3 -> 12; wrong argc -> 10; malformed transport -> 11. Reviewer can supply fresh expected class after build; not independent approval. Native NOT_TESTED; actual MSVC x86/AMD64 pins, aggregate 4GiB and 4096-byte admission, accessibility, independent proof review and PENCE remain pending. No source/corpus mutation. RELEASE HOLD.
