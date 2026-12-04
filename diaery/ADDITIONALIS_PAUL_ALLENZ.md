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
