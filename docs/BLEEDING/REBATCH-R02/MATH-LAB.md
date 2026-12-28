<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# R02-F-MATH: four exploratory mathematical lots

Separate LAB batch under [R02 rebatch](PLAN.md). Entry HEAD c6800f791a086416d9023a37d30bd8512adac1c6. Six user-provided images are interpreted as four topics; original image bytes remain outside the repository. Hashes identify the received files only, not copyright clearance or external authorship. No source image, handwriting, external book text, or personal data is redistributed. Formulas and original derivations below are the limited research inputs. Neither image nor mathematical analogy is native qualification. Four LAB lots OPEN, 0 accepted; independent review and MSVC NOT_TESTED. No edges to the 36 core gates or SDC.

| New lot | Source image(s), upload order | Author evidence | Next exit evidence |
| --- | --- | --- | --- |
| BM02-01 | 1,2: recurrence problem 70 and handwritten work | Exact bound, factorial transform and induction | Independently reviewed proof, native bounded fixture and overflow admission |
| BM02-02 | 3: two-qubit amplitude notes | Exact joint probabilities and determinant witnesses | Independent phase-aware validation, explicit mathematical vs physical scope |
| BM02-03 | 4: trigonometric equation solution counts | Domain and inverse multiplicity | Independent endpoint/branch oracle and native fixture |
| BM02-04 | 5,6: cubic problem 56 and handwritten work | Three root intervals and derivative-sum range | Independent root/endpoint proof and native bounded fixture |

## BM02-01: recurrence and contraction

Given (n+2)(n+1)a[n+2]+4(n+1)a[n+1]+3a[n]=0 for n>=1, a[1]=-2,a[2]=4. The handwritten induction approach is sound with the signed base values corrected/confirmed: a[3]=-13/3, a[4]=10/3. Let b[n]=n! a[n]. Then b[n+2]+4b[n+1]+3b[n]=0, b[1]=-2,b[2]=8, so b[n]=(-3)^n-(-1)^n. Thus a[n]=((-3)^n-(-1)^n)/n!. For n>=3, if the preceding two magnitudes are <=13/3 then the next is <=(13/3)(4/(n+2)+3/((n+2)(n+1))) <=(13/3)(19/20)<13/3. First four verified directly, proving the bound for every positive n; equality at n=3. The closed form and induction are distinct mathematical witnesses, not an authorization to compute unbounded powers or factorials in fixed width. The native fixture is bounded to n<=12; 12! fits signed 64-bit, the largest tested power 531441, and 13*12! fits. Exact model verified 12 terms, equality only at 3.

## BM02-02: tensor and ordered identity

Use basis |00>,|01>,|10>,|11>. The napkin example appears to be (1/2,1/2,1/sqrt(2),0); the displayed book singlet is (0,1/sqrt(2),-1/sqrt(2),0). First joint probabilities (1/4,1/4,1/2,0), second (0,1/2,1/2,0). Both normalized. First A=1 probability 1/2 and B=1 probability 1/4; joint both 1 is zero. A pure two-qubit state is separable iff the 2x2 amplitude matrix has rank one; determinant squared magnitudes here 1/8 and 1/4. The negative phase matters to the singlet, even though computational-basis probabilities cannot identify it. For these specific zero-supported matrices the determinant has one nonzero product, so squared magnitude can be calculated exactly from squared weights; never use a probability-only test as a general entanglement oracle. No physical preparation, Bell violation, spin experiment or quantum hardware claim. Two exact normalization and determinant-square witnesses checked.

## BM02-03: trigonometric inverse multiplicity

For f(theta)=2 sin^2(theta)+4 sin(theta)+3 cos(2theta), 0<=theta<2pi, set x=sin(theta), x in [-1,1]. Then g(x)=-4x^2+4x+3=4-4(x-1/2)^2. Maximum 4 at theta=pi/6,5pi/6; minimum -5 at theta=3pi/2. Interior x has two preimages in the specified half-open theta interval, endpoints x=+-1 have one. Left x branch [-1,1/2] includes vertex; right (1/2,1] excludes vertex. Hence counts: a<-5 or a>4:0; a=-5:1; -5<a<3:2; a=3:3; 3<a<4:4; a=4:2. A four-solution target requires strictly 3<a<4. The half-open angular interval prevents endpoint duplication. Exact integer quarter-grid 45 cases, q=-24..20, branch model matched range table; finite census is not the proof for continuous a.

## BM02-04: cubic range and derivative invariant

For f(x)=x^3-3x+k, three distinct real roots alpha<beta<gamma iff -2<k<2. Derivative 3(x^2-1) has turning points -1,1; signs at -2,-1,1,2 are -, +, -, + in this k range. Thus -2<alpha<-1, -1<beta<1, 1<gamma<2. Vieta gives alpha+beta+gamma=0, alpha beta+beta gamma+gamma alpha=-3, hence alpha^2+beta^2+gamma^2=6. Because f'(beta)<0 and outer derivatives positive, S=|f'(alpha)|+|f'(beta)|+|f'(gamma)|=15-6 beta^2. The attainable range is 9<S<=15, upper endpoint beta=0,k=0, lower endpoint approached not attained. Every beta in (-1,1) corresponds to k=3 beta-beta^3 in (-2,2). Exact rational beta=p/100, p=-99..99, 199 sampled cases verified sign/range bounds. Finite sampling does not replace the continuous proof. No floating-point roots, statistical inference or TARGETTING tolerance change.

## Native fixture and provenance

[Isolated C++20 fixture](../../../tests/BIOFIZZ_BLEEDING_REBATCH_MATH_R02_test.cpp) contains the bounded checks above, MSVC/Windows x86 or AMD64 only; no standard library, dynamic allocation, external dependency, I/O or build registration. Integer magnitudes, shifts (none), denominators and array indices are bounded; cubic |p|<=99, |k numerator|<2000000, S numerator<=150000. Fixed corpus may constant-fold; actual runtime-varying and independent native tests remain separate. Author-side arithmetic model executed in orchestration runtime, not C++; no performance, measured memory or PENCE qualification. Source hashes in upload order:

1. de35075a2dd562ffd88967bda47d2065addcb54a1f210f6ac6ca9869ab059794
2. 7c149d56156929f7189ba517f606359bac1a6552e58b60459d6ddb99394e03be
3. 8e70e820a5e63622b9d80306cd375a821460be3fc06fa7209ea4dd0022165047
4. 65eb5182544b734e7153f0f1bd089df07d42ddcae361eb68f4c12db5c8064cad
5. 0a1bec87c3bcea439d808b9ed3cc99a8ece35543452a447a224210ff05bcb5d2
6. 9279bfada377769bbd3164591ac241059d6b16b7f42b31dc8cc5b41cd41369dc

Do not interpret proof or shared math structure as role identity or approval. Author preparation delivered; independent review, actual MSVC, aggregate admission and release HOLD. New protocol/run identity for revisions. Textual statuses; assistive review pending.
