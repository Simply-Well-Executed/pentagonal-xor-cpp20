<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# BM02-03 | Exact trigonometric inverse branch and endpoint ownership R01

Entry PR703 HEAD ca3ade78d8ae9da0e124e70d7b960e8dcc1f7a55, tree 00eea20bcc9a0a73d3cf001bb8977d9cb44d9ca6. Separate mathematical LAB author candidate; [frozen research source](MATH-LAB.md) f9d70974b31c9faba9cf06c5044ae4cec65129c7, original fixture unchanged. [Header](../../../shared/BIOFIZZ_BM02_03_INVERSE_BRANCH_R01.hpp), [native fixture](../../../tests/BIOFIZZ_BM02_03_INVERSE_BRANCH_R01_test.cpp). No adoption into TARGETTING, CRYSTAR, BIVOXUM or the core gates. No independent review recorded at entry.

## Proof and branch ownership

For f(theta)=2 sin^2(theta)+4 sin(theta)+3 cos(2theta), theta in [0,2pi), substitute x=sin(theta). Then f=4-4(x-1/2)^2. For exact target a=n/d, d>0, retain discriminant ratio (4d-n)/d, roots x=(1 +/- sqrt((4d-n)/d))/2 symbolically, and never evaluate the square root or round the target. Left x branch includes vertex x=1/2; right excludes it. The left branch spans f=-5 to 4, the right f=3 to below 4. Each interior sine value has two angular preimages, x=+/-1 has one. At a=3, x=0 and x=1 give three total. At a=4, the coincident roots x=1/2 give two, not four. Thus the exact four-solution interval is 3<a<4.

Use six monotone half-open arcs with endpoints 0, pi/6, pi/2, 5pi/6, pi, 3pi/2, 2pi. Endpoint f values 3,4,3,4,3,-5,3. Each arc owns its left endpoint, excludes its right; strict monotonicity follows from derivative 4 cos(theta)(1-2 sin(theta)). No endpoint counted twice, including 0 versus 2pi. Each admitted arc contains precisely one angular solution, not a computed angle. Stable arc IDs 0..5 are encoded by bits 0..5. Left and right masks are disjoint. The result retains n,d verbatim even when another ratio is equal.

| Target | Left mask decimal | Right mask decimal | Count |
| --- | ---: | ---: | ---: |
| Outside [-5,4] | 0 | 0 | 0 |
| -5 | 32 | 0 | 1 |
| (-5,3) | 48 | 0 | 2 |
| 3 | 17 | 4 | 3 |
| (3,4) | 9 | 6 | 4 |
| 4 | 10 | 0 | 2 |

Counterpoint: equality of counts alone cannot establish correct inverse branches. For example at a=4 the duplicate quadratic root must not be admitted through both branches; a=3 must include zero at theta=0 and pi, but not 2pi. The alternative monotonic arc oracle checks actual branch occupancy. No claim of general inverse trig, continuous numerical root estimation, phase tracking, or measured signal behavior.

## Bounds and evidence

Admit |n|<=1,000,000 and 1<=d<=1,000,000 before arithmetic; signed 64-bit products <=5,000,000, discriminant numerator magnitude <=5,000,000. No division, floating point, or irrational evaluation in solve. Runtime decimal parser's guarded integer division is transport only. No STD/POSIX, allocation, external libraries, I/O or new build registration. Inputs outside scope return invalid_domain (not no_solution) with untouched source and zero unevaluated derived fields. No automatic mutation or retry.

Executed same-author BigInt model, using monotonic interval endpoint comparisons instead of quadratic branch logic: 90944 rational representations (d=1..128, n=-6d..5d), 90944 doubled-scale invariance checks, 44 near-boundary cases at five denominators. Counts by number of angular solutions 0..4: 16512, 128, 66048, 128, 8128. Repeated representations of equal rationals are intentional, not independent physical samples. Zero mismatches. Native fixture authors these checks, eight invalid inputs, explicit branch endpoints, and externally supplied runtime challenges. With no args runs the authored census; with three canonical decimal args n d expected_mask compares a reviewer-supplied expectation. Example arguments 7 2 15 -> exit 0; 3 1 21 -> 0; 4 1 10 -> 0; -5 1 32 -> 0; 7 2 7 -> 20; 0 0 0 -> 12; malformed or out-of-transport range -> 11; wrong argc -> 10. Not native execution. Compile separately with approved offline MSVC C++20 x86/AMD64 pins and reviewer-owned runtime inputs. Actual aggregate 4GiB/4096-page admission, memory, accessibility, independent oracle and PENCE pending. Preserve original corpus and acceptance gates; release HOLD.
