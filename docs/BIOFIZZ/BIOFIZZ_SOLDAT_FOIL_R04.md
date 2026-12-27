<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# SOLDAT FOIL R04 | exploratory symbolic and signed-frame witness
RELEASE HOLD. Parent eb4bfdd0dc96e302bb45a805d53ea475915c542b; PR #458. Additive LAB only. User corrects self-expansion over XYZ in shared 2D plane, 3^2 ordered terms and dimension-indexed fractions. Preserve R01-R03 and the prior frozen orientation protocols. No bridge migration or changed acceptance.

For S=X+Y+Z, S*S contains nine ordered words XX XY XZ YX YY YZ ZX ZY ZZ. Scalar commutativity reduces these to six distinct monomials, but preserve ordered witnesses. Specific right-factor cancellation subtracts X*S, Y*S, Z*S; quotient S, remainder zero. Scalar evaluation of S*S/S requires S nonzero. This is generalized distributivity, not a general polynomial-division engine. Plane rotations act in two-coordinate subspaces, but their quarter-turn size does not define ambient dimension.

Binary sign cells in d dimensions number 2^d; equal cell weights are 1/2^d by model choice. User's 1/1 for 1D is a whole-domain normalization separate from the standard 1/2 for two 1D sign cells. The 1/4,1/8,1/16 sequence agrees with equal binary cell weights for d=2,3,4, not universal angular increments.

Distinct ordered off-diagonal pairs number 3*2=6; permutations of XYZ also number 3!=6. These are different sets with equal cardinality. Signed permutations have 6*8=48 states, of which determinant +1 gives 24 proper rotational symmetries and determinant -1 gives 24 improper symmetries. Six states have all positive signs. Rank 0..47 is divided by 8 using R03 decimal long division; quotient selects a proposed permutation order, remainder selects binary signs. Last state +X,+Y,+Z by explicitly chosen enumeration, not discovered first-return period. No continuous trajectory, no claim 48 full physical turns are needed, no absolute-value sign removal. The order is exploratory; no historical operator or canonical route replaced.

Research: Van Loan, The ubiquitous Kronecker product, JCAM (2000), https://doi.org/10.1016/S0377-0427(00)00393-9 ; Givens, Computation of Plain Unitary Rotations Transforming a General Matrix to Triangular Form (1958), https://doi.org/10.1137/0106004 ; Induced Cycle Structures of the Hyperoctahedral Group, SIAM J Discrete Math (1993), https://doi.org/10.1137/0406028 ; All hyperbolic Coxeter n-cubes, JCTA, https://www.sciencedirect.com/science/article/pii/S0097316518300542 . These support related established mathematics, not the entire proposed postulate or 48-revolution period.

Authored fixtures NOT_TESTED: nine ordered terms, all residuals, all 48 distinct states, 24/24 determinant partition, six positive states, endpoint and tamper checks. No native execution, no independent PENCE, no new workflow. S03 integration and OCTANE blockers remain open.
