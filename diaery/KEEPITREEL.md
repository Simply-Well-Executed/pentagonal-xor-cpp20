# KEEPITREEL / FINPNP

Status: exploratory synthesis; finite mathematical checks; native MSVC HOLD. P versus NP remains open.

## Stack

- [P versus NP verbosing](P_VS_NP_VERBOSING.md): definitions, reductions, growth, calculus, barriers.
- [ADDITIONALIS PAUL ALLENZ / AFTER PAUL ALLEN COMES STAR](ADDITIONALIS_PAUL_ALLENZ.md): canonical residuals, TOOLONG pyramid, reverse MINZA.
- [EXACTTOOLONG / DRYWETLAB](../shared/EXACTTOOLONG.hpp): tagged transport, rational fold, independent symbol validation.
- [POLLYLONG / FINPNP](../shared/POLLYLONG.hpp): exact quadratic evaluation, derivatives, coordinate recovery and supplied-witness comparison.

## Graph / solve / stop

For y=m1*x+b1 and y=m2*x+b2, subtract:

$$
(m_1-m_2)x=b_2-b_1.
$$

If slopes differ, divide exactly and substitute. If slopes agree, unequal intercepts certify inconsistency; equal intercepts give infinitely many solutions over the reals.

Example: y=2x+1 and y=-x+7 intersect at (2,5). Parallel example: y=2x+1 and y=2x+7 gives 0=6, hence no solution. Coincident example: y=2x+1 twice gives 0=0. A rational intersection need not satisfy a Boolean or integer domain.

For several linear constraints, eliminate with exact row operations. Every pivot reduces the number of remaining columns eligible for pivoting. A zero coefficient row with nonzero right-hand side certifies no solution; otherwise recover a particular solution and free variables. Retain row operations and verify against original equations.

For a quadratic p(Q), the tangent is y=p(q)+p'(q)(Q-q). Its zero gives Newton's update q_next=q-p(q)/p'(q) if the derivative is nonzero. This is not a complete decision procedure. Example p(q)=q^2-2 has roots but starting at q=0 gives zero derivative. Example p(q)=q^2+1 has no real roots; its negative discriminant certifies that fact, not failure of iteration. Use discriminant and exact symbolic roots for degree two; retain the linear and constant cases. Q denotes model time, not a computation budget or oracle.

## Boolean bridge

Represent each Boolean variable by x_i in {0,1}. A clause with literals L_j is satisfied iff sum L_j >= 1. This gives a linear integer feasibility formulation of CNF SAT. Relaxing x_i to [0,1] changes the domain: e.g. all four clauses (x OR y), (NOT x OR y), (x OR NOT y), (NOT x OR NOT y) are jointly unsatisfiable over Boolean assignments, but x=y=1/2 satisfies all four relaxed inequalities. Thus a real intersection is not sufficient.

### Known polynomial cases

XOR-SAT: eliminate over GF(2). Use XOR row additions rather than real arithmetic. Example x XOR y=1, y XOR z=0, x XOR z=1; the third row is the XOR of the first two. Solutions (1,0,0) and (0,1,1). Replace third right-hand side by 0 and obtain contradiction 0=1. Check both cases against all eight assignments manually: first has two satisfying assignments, second none.

2-SAT: build implication edges NOT a -> b and NOT b -> a for each clause (a OR b). A variable and its complement in the same strongly connected component certify UNSAT; otherwise SAT. Linear graph traversal in vertices plus edges decides this subclass. This does not extend the same criterion to arbitrary 3-SAT.

General SAT: restrict, normalize, merge exactly identical residual decisions, retain both incoming provenance edges. Example (x OR y) AND (NOT x OR y) reduces to y under either assignment of x. The four Boolean assignments give truth values 0,1,0,1. Count two satisfying assignments. For decision, solve y once; for counting, preserve multiplicities.

## Terminate

Use SAT only with a verified assignment; UNSAT only with a complete sound contradiction or exhausted finite search; HOLD for unsupported input, a resource limit or unqualified computation. A deterministic exhaustive Boolean search terminates after at most 2^n assignments, but that bound is exponential. Memoization may reduce repeated work; no universal polynomial bound follows. Exact bit complexity and storage count.

## Assess

Established: P is contained in NP; general SAT is NP-complete; 2-SAT and XOR-SAT are in P. P=NP iff SAT is in P. Equality is symmetric. Source-level composition and a finite demonstration are not proof of general complexity. The project now has an explicit testable research architecture and known positive and negative controls. No measured speedup, new general theorem, or evidence of a solution to P versus NP. Progress is in problem formulation and falsifiability, not demonstrated proximity to a resolution.

Next qualification: freeze small CNF and XOR fixtures; implement exact Gaussian elimination over GF(2) and implication graph SCC as baselines; compare STAR and exhaustive search; record distinct states, transitions, bit operations, peak memory and native results. Preserve counterexamples. Do not equate polynomial equations with polynomial-time algorithms.

## Sources

- Wikipedia: [P versus NP problem](https://en.wikipedia.org/wiki/P_versus_NP_problem), [Computational complexity theory](https://en.wikipedia.org/wiki/Computational_complexity_theory)
- Wikipedia: [XOR-SAT](https://en.wikipedia.org/wiki/XOR-SAT), [2-satisfiability](https://en.wikipedia.org/wiki/2-satisfiability), [Implication graph](https://en.wikipedia.org/wiki/Implication_graph)
- Clay Mathematics Institute: [P versus NP](https://www.claymath.org/millennium/p-vs-np/)

KEEPITREEL: solve, verify, contradict, or hold. Never convert a stalled search into a proof.
