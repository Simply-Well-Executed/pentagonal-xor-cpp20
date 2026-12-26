<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# CRADLE R17: FATHOM / HYPERNOVA / THAGHTCHER
SPDX-License-Identifier: 0BSD
RELEASE HOLD. Initial verified PR454 HEAD f42631802c4ed117992e7aa96242ce7bd93da7ce, R16 design blob 8d51bf03e660864e5f445e710d56e0a154faac12; branch milletstoned/application-r01, open draft unmerged. Parent PR metadata 2026-12-24T09:16:08+00:00 UTC ZULU, not test time.

## FATHOM and HYPERNOVA candidate
User requests BASE1..10, two paired triangle regions BASE2-3 and BASE3-5, recover BASE1/4 by pulling a fathom, then HYPERNOVA and mirror. Triangle vertex/length/area data, the precise HYPERNOVA operator and general reverse reconstruction rule remain unspecified. Base indices here are logical station labels, not numerical radices or measured radii. Assistant-selected affine candidate only: given finite rational B2,B3,B5, d=B3-B2, B1=B2-d, B4=(2B3+2B5)/4. Check B4=B3+d and B5=B4+d before commit; non-affine triples reject without overwriting prior output. The midpoint is not equivalent to the original quadratic formula. Extend B6=B5+d, then reflect B(k) into B(11-k)=B5+B6-B(k) for k=1..5. Synthetic input 2,3,5 gives B1..10=1..10. Retain separate supplied (22) and derived (1001) masks; supplied means caller supplied, not independently observed. Does not validate triangle geometry or infer missing empirical data. FATHOM_HOLE separately retains original quadratic law Pwhole=sum(n_i^2)/4, candidate squared residual 4*Pwhole-known_squared; signs +/-9 both match fixture Pwhole=155/4, known sum=74. Failed candidate remains a candidate, negative residual rejects. No hazard clear. THAILONGA historical ordered pair (shared/THAILONGA.hpp blob 40de6d32fd5254ab75a108789ec7a431585f570a) unchanged; no identity inference.

## Signed ThetaGammaSigma, ARC and fifth face
Signed parameter s ranges over finite rational values within selected limb capacity and explicitly tagged +/-infinity limits, not floating point saturation. Geometric radius r=|s|, sign retained in source. Finite sphere area coefficient 4r^2 multiplied by symbolic mathematical pi; zero is degenerate. Both signed infinite limits give positive infinite area, no finite geometry or finite ARC inferred. Reject malformed or capacity-limited requests transactionally; unbounded physical memory not promised. Existing INFINITI_RATIONAL blob ead50a84c9a5d5fdd7b264cbca36709cc20d0d10 reused. 3^64 exact positive radius synthetic coefficient 47160738310954332686083491445650074662712846369103364436387844. No 20-unit model ceiling. FASTPI unresolved, no approximation claim.
THAGHTCHER is user-named fifth face, a project-local reverse-calculus candidate. Square pyramid closure comprises four triangular lateral faces and a square base; a mathematical reverse-witness role is a separate analogy. Candidate cap integral: A_upper'(c)=-2*pi*r, A_upper(r)=0, integrate back to A_upper(c)=2*pi*r*(r-c). Separate direct/factored and expanded boundary calculation check symbolic coefficient, plus conservation upper+lower=whole and rho^2=r^2-c^2. These share inputs and are not independently observed evidence. Reject |c|>r, malformed or inconsistent sphere, and infinite ARC; no actual raster clipping or general inverse calculus. Wilcox reverse-calculus method not recovered. No biographical or sexual-orientation claims about real people are part of the model. R16 directional labels, JEWLAS routing labels and established quartic/quintic math retained.

## Source readback and qualification
| Artifact | Commit | Exact blob |
|---|---|---|
| FATHOM header initial | 7dacf9e89e22dfda5b7ed31dcc9e6a5f0b5e659e | ba1aabc83fd81b8e1f2943cc086a3c15e5f1c899 |
| Initial fixture | 1458b0c17df1acb60bfe6598d6e2b649fc8da58f | 07875c5a5f3503686b74ceaf000fea56e8daf45a |
| Quadratic residual supplement | b1ace6c6143e764f7bddb70bb20ecadbaf5ccf33 | ce1f27df6f47e8a82398b55ff9c66149d8b02a26 |
| Residual fixtures | 973b072f1e2760003933e9f731a74074fdc71aa9 | bef32361c39cacec8700ca94ee526dadfe54972c |
| CMake append | f27b09fe8f7ffbfbf170c1eb542a27ef66962efe | ea461f53c5bb5dd2679bae4ba05d78808ec2aea9 |

22 numbered authored failure conditions, including non-affine rejection, signed fractional bases, exact cap, tangent/zero, both infinity limits, large radius, invalid source, capacity and quadratic candidate sign ambiguity. Exact source readback; native MSVC/CTest NOT_TESTED. Run milletstoned_cradle_fathom_r17 with earlier fixtures in approved offline MSVC C++20 pinned CMake/CTest 3.30.0. No alternate compiler or remote workflow. New code embeds root LICENSE, PENCE and independent review pending. Source-level exact arithmetic and fixed local objects do not prove runtime aggregate 4 GiB cap or absence of compiler-emitted CRT imports. Accessibility: equations and textual station labels, no color-only evidence. Preserve all R01-R16, LOT41-44, PR453, HYPERNION denominator, GOLDENLOCK 68%, HAODA, HAZARD and CRADLE 0/6 accepted. RELEASE HOLD.
