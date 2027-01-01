<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# MATH R01 — final four visual ligands / Candidate F name transition

PR #703, branch bleeding/universal-bleed-r01, entry HEAD ddaa2d19bd6c153db248b080e680066ae579c54b. User-selected forward-facing name: math (source namespace MATH_R01). Candidate F remains the historical identifier, not a second competing candidate. Preserve old files, source identities, fifteen-slot geometry, aperture and frozen regression denominators. Final four refers to the four uploads in this request; this closes the requested visual-input batch, not qualification or the entire STD-remediation project. New [standalone header](../../../shared/BIOFIZZ_MATH_R01.hpp) blob ff4a305ea75134fcdc079412bc84643d350a2e74, [fixture](../../../tests/BIOFIZZ_MATH_R01_test.cpp) blob 54c7753bc95a8d84f8fc4b864cc8c4c799f8db25. No production replacement or rename of prior paths.

## Four visual sources
Five sampled frames per upload at 12%,35%,60%,85%,97% of frame index; SHA-256 verified on bytes; no audio transcription, media copying or rights conversion. F11–F14 are author-assigned continuation labels, not source titles. No new coordinates assigned to the frozen fifteen-slot parabola.

| Label | Observed content and exact mathematical development | SHA-256 |
|---|---|---|
| F11 | Chalkboard 705 × 206 = 145230; cross products for numbers with zero tens digits. Extend to all 0..999 by retaining all five convolution coefficients, including tens cross terms and carries. | 348dcf32c274395924f113742e954f34647150a1701aa83dea971e305d8a81c8 |
| F12 | Unit-circle identity sin²(A)+cos²(A)=1, illustrated in multiple quadrants. Preserve signed coordinates as exact integer numerators over a common positive radius. Validate x²+y²=r², not a generic angle-to-trig function. | 5761c29fb3627df7ed640ee5edec163ac9634ce1e595007a89411d781a399bfe |
| F13 | Square/cube-root examples: sqrt(81)=9, sqrt(2025)=45, sqrt(64)=8, sqrt(25)=5, cbrt(343)=7, cbrt(4096)=16 (last example posed in sampled frame; answer derived). Digit shortcuts are not general root algorithms. Use bounded monotone binary search, return floor and residual, not a rounded real approximation. | 8de897671d48f3efc7dcaf2a68077d4f88fc71bef5612eff3ff401e4912bc5f8 |
| F14 | Divide multiples of ten by five: 80→16, 130→26, 150→30, 560→112 (last answer derived). Generalize to all U64 with exact quotient and remainder, without overflowing by doubling the dividend. | ec10a1f3a41e94dc6dc2c7a8ac2a57208f45d812c52804a479a03a389715d281 |

## Exact contracts and bounds
F11: expand (100a+10b+c)(100d+10e+f). Coefficients by descending power of ten are ad, ae+bd, af+be+cd, bf+ce, cf. Horner evaluation preserves carries without treating a coefficient as a single digit. All nonnegative terms; result <=998001, every intermediate <= that result or zero. Reject operands >999 without changing represented fields. This is bounded source arithmetic, not a measured improvement over hardware multiplication.

F12: signed x,y in [-1000000,1000000], radius 1..1000000. Sum of squares <=2*10^12, radius²<=10^12. On-circle classification is not structural admission: off-circle points retain their full witness. The project may express cosine=x/r and sine=y/r for a valid geometric point. A rational parametrization (1-t²,2t)/(1+t²) for rational t is a separate possible extension; no real sine/cosine implementation or loss of quadrant signs. Invalid radius or coordinate rejected without mutation.

F13: input 0..10^18, degree 2 or 3. Search upper bound 10^9 or 10^6 respectively. Monotone nonnegative powers, each <=10^18. Upper midpoint strictly advances lo when admitted; otherwise hi decreases, never below lo. At exit floor^degree<=n, and (floor+1)^degree>n mathematically, except the representable maximum floor where the next power also exceeds the domain. Residual n-floor^degree retained, exact iff zero. Integer floor is not LONGA rounding; no negative cube roots or general real-domain roots claimed. Reject invalid degree/domain without mutation.

F14: n=10b+t with b=floor(n/10), 0<=t<=9. q=2b+[t>=5], r=t-5[t>=5]; thus n=5q+r and 0<=r<5. b<=1844674407370955161, 2b+1<=3689348814741910323, b*10<=n. Full unsigned domain, no overflow. U64 max divided by 5 gives 3689348814741910323 remainder 0. Native x86 division helpers may still be emitted.

## Regression corpus
| Function | Valid | Malformed | Total |
|---|---:|---:|---:|
| multiply3 (9×9 literal operands) |81|2|83|
| circle (5 radii, 11×11 coordinates) |605|4|609|
| root (two degrees × 257, six visual examples, four endpoints) |524|3|527|
| divide5 (0..999 plus three U64 endpoints) |1003|0|1003|
| Total |2213|9|2222|

Circle oracle expects 28 on-circle and 577 off-circle valid cases; author-side independent integer enumeration agrees. Author-side BigInt endpoint residuals for 10^18-1 are 1999999998 (degree 2) and 2999997000000 (degree 3); fixture contains exact literals. The fixture uses independent bounded product/quotient and linear root oracles, literal square table and known circle tuples, plus retained-field rejection controls. Counts are authored API calls per full successful traversal, not actual native execution receipts. No claim of complete all-U64 testing; proof and finite regression are distinct. Static assertions and volatile runtime entry authored; compiler may fold computations.

## STD-free scope and closure
MATH R01 header contains no include directives; standalone fixture includes only that header. No explicit std::, standard headers, CRT/POSIX API, heap or external dependency in these new files. Source-level independence is not a native binary qualification. Earlier [QH-01](QUASTAR-STD-FREE-DEPENDENCY-REMEDIATION-REVIEW-R01.md) documents transitive STD dependencies through toolong/toolong_ratio and unresolved semantic boundary work; this new module does not remove or replace those consumers, arbitrary-precision arithmetic, legacy exceptions or all standard-library functionality. Do not infer universal equivalence or speedup from this additive module.

STANDARD/1: Native MSVC x86 and AMD64 /Od and /O2 preprocessing, compile/link/run, import/defaultlib/helper/ISA audit (notably 64-bit division), 4GiB aggregate and page evidence, CRE/CRT/STD/POSIX binary qualification, independent PENCE/POSH and accessibility testing remain NOT_TESTED or pending. Explicit textual names, domains and tables support review. User chose name and final four inputs; integer bounds, separate namespace and algorithms are author design choices. No native environment or independent receipt obtained. Preserve earlier evidence and all release gates; no production wiring, workflow dispatch, merge or release. RELEASE HOLD. Chosen, never assumed.
