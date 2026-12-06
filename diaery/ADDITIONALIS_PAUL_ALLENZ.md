# ADDITIONALIS PAUL ALLENZ

STATUS: EXPLORATORY / source inspection and manual mathematical witness / native execution HOLD.

Companion: [P versus NP verbosing](P_VS_NP_VERBOSING.md).

## Pyramid

~~~text
                  ATOMICTOOLONG
                Validate / Recover
               /                  \
       SLIDINGTOOLONG -------- FOLDINGTOOLONG
        Transport / Invert      Reduce / Preserve
               \                  /
                 SOURCE / TOOLONG
~~~

Compose. Preserve. Transport. Fold. Crosscheck. Recover. Compare. Reject.

The three vertices retain independent domains; the edges are proposed typed adapters, not existing equivalences.

| Vertex | Existing source | Contract |
|---|---|---|
| SLIDINGTOOLONG | [slidingtoolong.hpp](../shared/slidingtoolong.hpp) | PACK, PING, SLIDE, UNSLIDE, JOIN; reversible tagged 64-bit transport at 8, 16, 24 bits per 32-bit lane |
| FOLDINGTOOLONG | [FOLDINGTOOLONG.hpp](../shared/FOLDINGTOOLONG.hpp) | FOLDTOOLONGFRACTIONS, EQUIVALENT, REALIZATION; signed exponent masks plus nonzero constraints |
| ATOMICTOOLONG | [ATOMICTOOLONG.hpp](../shared/ATOMICTOOLONG.hpp) | OBSERVE, HUALAO, VALIDATE, TO_TOOLONG, FROM_TOOLONG; reconstruct four symbol lanes and verify source/key/display |

## Formalize

Let S_b denote a validated slide and F denote a fold, and A denote an atomic symbolic receipt.

$$
S_b^{-1}S_b(w,t)=(w,t),\qquad b\in\{8,16,24\}.
$$

$$
F(T)=(M_+,M_-,M_{\ne0}),\qquad
R(F(T),x)=\frac{\prod_{i\in M_+}x_i}{\prod_{i\in M_-}x_i}.
$$

$$
\forall i\in M_{\ne0}:x_i\ne0.
$$

$$
Q(A(k))=q_s\land q_f\land q_r\land q_c.
$$

Do not equate a numeric rational with a packed Unicode display. Transport the receipt fields, not an invented common numeric value. The atomic key must come from its own valid symbol domain, not from a fraction rank unless a separate mapping is defined and proved.

## Practise

Use the existing three-leaf fold fixtures:

$$
F(a/(b/c))=(5,2,6),\qquad F((a/b)/c)=(1,6,6).
$$

For a=12, b=3, c=2, both denominators are defined:

$$
12/(3/2)=8,\qquad (12/3)/2=2.
$$

The masks pack losslessly for this 12-leaf domain into a 36-bit word:

$$
W=M_++2^{12}M_-+2^{24}M_{\ne0}.
$$

$$
W_R=100671493,\qquad W_L=100687873.
$$

For the right fixture, low lane = 0x06002005, high lane = 0. Rotation by eight bits gives low lane 0x00200506; inverse rotation restores 0x06002005. For the left fixture the low lane is 0x06006001. The words remain distinct. This is manual arithmetic, not an executed C++ test; the real tagged transport also requires PING and tag recovery.

Independently observe ATOMICTOOLONG::EYESNORTH and check its existing display witness 0x0050004E22630050. Transport this display with a distinct tag, recover the exact word and reconstruct the source through its own receipt. Do not assign a fractional meaning to U+2263.

## Compose / Qualify

1. Observe a tower and retain its original rank, shape, keys and bindings.
2. Fold; reject invalid masks and missing bindings; enforce denominator constraints before cancellation.
3. Pack the three masks using separate 12-bit fields; retain the complete original receipt and a domain tag.
4. Slide and unslide at each supported width; verify PING, tag and exact reconstructed word.
5. Unpack and compare all masks against the original fold; evaluate against independent tree realization.
6. Observe an independent atomic symbol receipt; transport and recover its display with a distinct tag; crosscheck HUALAO.
7. Accept only if every stage qualifies. HOLD if a cross-domain mapping is absent or native execution is missing.

The XOR watchdog detects selected corruption, not all corruption and not malicious tampering. Do not substitute it for source comparison. Reject unsupported rotations, malformed masks, unknown bindings, zero denominators, forged symbol lanes, wrong tags and crossed source identities. Retain original records even when canonical masks match.

## Differentiate / Integrate

For the defined nonzero domain, rewrite repeated division as signed exponents, e_i in {-1,0,1}.

$$
r(x)=\prod_i x_i^{e_i},\qquad
\frac{\partial r}{\partial x_j}=e_j\frac{r}{x_j}\quad(x_j\ne0).
$$

For the right fixture:

$$
r(a,b,c)=ac/b,\quad
\nabla r=(c/b,-ac/b^2,a/b).
$$

$$
\int_{1}^{2}r(a,3,2)\,da=1.
$$

Calculus describes a continuous extension on its declared domain. Bit rotations and symbolic validation remain discrete operations; they are not differentiation.

## Compare / P versus NP

For an explicitly represented tree of n leaves, a traversal can visit O(n) nodes. The current implementation also performs source-key lookups and shape/rank decoding; do not claim an overall linear bound without accounting for those operations and exact arithmetic bit complexity. The fixed 12-leaf implementation does not establish an asymptotic bound for unbounded n.

Enumerating ordered distinct leaves from a catalogue of m and all full binary shapes yields:

$$
N(m,n)=\frac{m!}{(m-n)!}C_{n-1},\qquad
C_j=\frac{1}{j+1}\binom{2j}{j}.
$$

Folding may identify equivalent exponent masks and nonzero constraints, but equivalence of receipts does not erase provenance. A reduction of repeated work in this domain does not prove polynomial-time SAT or separate P from NP.

## Preserve

- Keep exact integers and rational values; no truncation. Round only at an explicitly requested finite-width rendering boundary using the repository's round-first, ties-to-odd policy.
- Do not mutate the three existing implementations or frozen witnesses.
- Proposed integration and native MSVC regression remain HOLD; no new C++ implementation, benchmark, or P versus NP solution is claimed.


# Appendix: AFTER PAUL ALLEN COMES STAR

STATUS: EXPLORATORY / mathematical finite witness; native execution HOLD.

Observe. Slide. Fold. Atomize. Reconcile. Restrict. Branch. Memoize. Verify.

## Reconcile the laboratory

[EXACTTOOLONG / DRYWETLAB](../shared/EXACTTOOLONG.hpp) now supplies a concrete composite receipt. Its OBSERVE checks fold validity, atomic reconstruction, tagged packing and reversible slide fixtures; REALIZE compares folded and tree evaluations using exact rational arithmetic. This supersedes the earlier implementation-pending statement only for these implemented interfaces. It does not supply SAT adapters, general receipt authentication, native qualification, or an unbounded complexity bound.

Retain independent domains. A reversible encoding cannot by itself eliminate search. A canonical fold can eliminate redundant work only when its equivalence preserves the decision being computed.

## STAR / proposed experiment

Let STAR denote the proposed residual-state reconciliation experiment, not an established complexity class.

For a Boolean CNF formula F with clauses C and Boolean assignment x, define literal truth L_i(x) as x_i or 1-x_i, as appropriate.

$$
U_F(x)=\sum_{C\in F}\prod_{i\in C}(1-L_i(x)),\qquad
SAT(F)\iff\min_{x\in\{0,1\}^n}U_F(x)=0.
$$

Normalize clause order and literal order, remove repeated literals and clauses, remove tautological clauses, preserve empty clauses, and retain source identifiers. Restrict by a chosen variable: discard satisfied clauses, remove falsified literals, and preserve the resulting contradiction if an empty clause appears. Do not discard a clause merely because its current partial assignment is unknown.

$$
D(F)=D(F|_{x=0})\lor D(F|_{x=1}).
$$

An empty conjunction returns true; a conjunction containing an empty clause returns false.

DRY: derive exact canonical residuals, compare complete keys, memoize decisions, transport receipt words in separate domains, validate reconstruction.
WET: supply finite explicit Boolean fixtures, compare the STAR result with independently enumerated truth assignments, retain all discrepancies. Neither is a physical experiment.

## Execute a finite mathematical witness

$$
F=(x\lor y)\land(\neg x\lor y).
$$

Restrict x=0: obtain y. Restrict x=1: obtain y. Merge the two identical residual decisions without merging their source histories.

$$
D(F)=D(y)\lor D(y)=D(y)=1.
$$

Enumerate all assignments in order (00,01,10,11):

$$
F(x,y)=(0,1,0,1).
$$

The exact unsatisfied-clause polynomial is

$$
U_F(x,y)=(1-x)(1-y)+x(1-y)=1-y.
$$

$$
\nabla U_F=(0,-1),\qquad \int_0^1\int_0^1 U_F(x,y)\,dx\,dy=\frac12.
$$

One distinct nonterminal residual y replaces two occurrences. The two original branch edges remain. This is an algebraic and exhaustive two-variable check, not native C++ execution or a runtime benchmark.

Countercheck an unsatisfiable instance G=(x) AND (NOT x): both restrictions produce an empty clause; return false. Unknown or malformed input returns HOLD, never false.

## Bound

Let N be encoded input length, n variable count, M(F) distinct residual keys explored under a fixed variable order, and p(N) a proved polynomial bound for one restriction, normalization, exact key comparison and bookkeeping step. For a straightforward deterministic balanced-tree memo table, a conditional bound is

$$
T(F)=O(M(F)\,p(N)\log(M(F)+1)).
$$

Include bit complexity, allocation, key storage and recursion in the implementation analysis. A fixed-width hash or XOR watchdog cannot establish residual equality; use complete key comparison. Distinct residuals can grow exponentially; the generic branching tree has at most 2^(n+1)-1 nodes. No polynomial bound on M(F) for all inputs has been established here.

Polynomial-size witnesses for SAT verification are already known. The unresolved obligation is a deterministic polynomial-time decision procedure for every SAT instance, including unsatisfiable instances, or a proof that no such procedure exists.

$$
P=NP\iff NP=P\iff SAT\in P.
$$

Reversing the equality does not weaken the obligation.

## Qualify

Freeze corpus, encoding, variable order, canonicalization and operation accounting. Compare exhaustive enumeration and memoized restriction on finite small instances; include satisfiable and unsatisfiable cases, duplicate/tautological/empty clauses and adversarial residual growth. Count unique residuals, transitions, exact comparisons, peak stored bits and native execution separately. Preserve counterexamples.

Generalize only after proving correctness, termination, and polynomial resource bounds on arbitrary input lengths. A fixed 12-leaf molecule, finite fixtures, derivative, integral, or observed speedup cannot settle P versus NP. STAR is a proposed bridge to known SAT memoization techniques, not a claimed new theorem.

RELEASE: HOLD. P versus NP: unresolved.


# FINPNP / POLLYLONG / Reverse MINZA

STATUS: EXPLORATORY. Source added; native MSVC execution HOLD.

~~~text
                         FINPNP
                  reconcile / qualify
                   /               \
          POLLYLONG                 STAR
        reverse / move       restrict / memoize
             /                         \
      EXACTTOOLONG ----------------- DRYWETLAB
      preserve / transport       observe / realize
                         Q
                   parameterize time
~~~

Source: [POLLYLONG.hpp](../shared/POLLYLONG.hpp). Foundation: [P versus NP](P_VS_NP_VERBOSING.md), [EXACTTOOLONG](../shared/EXACTTOOLONG.hpp), [FORMULIUM](../docs/PHYSICS_LAB_FORMULIUM.md). Preserve all earlier witnesses.

## Reverse fold

Define POLLYLONG as a degree-at-most-two polynomial over exact TOOLONG rationals, not a new arithmetic primitive. Use Q as an explicit caller-supplied model time, not a clock reading. MINZA antithesis here means solving a declared relation backward, not automatically undoing an information-losing transformation.

$$
p(Q)=aQ^2+bQ+c,\quad p'(Q)=2aQ+b,\quad p''(Q)=2a.
$$

$$
\mathbf r(Q)=(X(Q),Y(Q),Z(Q)).
$$

For an explicitly supplied constraint,

$$
\alpha X+\beta Y+\gamma Z=E(Q),\quad
Z=\frac{E(Q)-\alpha X-\beta Y}{\gamma}\quad(\gamma\ne0).
$$

When gamma=0, a zero residual is underdetermined and a nonzero residual is inconsistent. Neither authorizes inventing Z. Adding time alone does not determine a missing coordinate.

## Practise

Choose dimensionless illustrative coefficients X=Q, Y=Q^2, E=2Q^2+Q+1, alpha=beta=gamma=1. Reverse folding gives Z=Q^2+1. At Q=2, (X,Y,Z)=(2,4,5), E=11. At Q=3, (X,Y,Z)=(3,9,10), E=22. Velocity=(1,2Q,2Q), acceleration=(0,2,2). The relation holds identically. These are hand-derived examples, not executed native tests or empirical motion.

If the mismatch is instead in time, solve p(Q)=0 with discriminant D=b^2-4ac. For a nonzero, Q=(-b +/- sqrt(D))/(2a). Preserve both roots, the linear case a=0, the constant cases, the no-real-root case, and the chosen time domain. Irrational roots require a symbolic radical or qualified interval; do not truncate them into exact rationals. Current code computes D but does not implement root extraction.

## FINPNP

Combine residual canonicalization (STAR), exact transport (SLIDINGTOOLONG), rational normalization (FOLDINGTOOLONG), independent symbolic checks (ATOMICTOOLONG), and explicit coordinate constraints (POLLYLONG). FINPNP::RECONCILE compares an exact recovered coordinate with a supplied expected value. It does not find arbitrary SAT witnesses.

Counterexample: the Boolean constraint X AND NOT X cannot be satisfied by introducing a free real Z unless the original semantics are changed. A valid reduction must preserve satisfiability in both directions, account for the encoding of coefficients and time, and bound the size and cost of all intermediate states. A polynomial equation is not necessarily polynomial-time solvable.

$$
F\in SAT\iff R(F)\in L_{\rm target}.
$$

Prove a polynomial-time construction R and a polynomial-time decision algorithm for the target on arbitrary input sizes before claiming P=NP. Exact rational bit complexity, potentially exponential state counts, and irrational root representation remain independent obligations.

FINPNP: finite qualification only. P versus NP remains unresolved. No new physical laws or empirical time model asserted.
