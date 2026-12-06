# P = NP?

## Establish

- Define. Encode. Count. Decide. Verify. Reduce. Prove.
- Distinguish. Quantify. Bound. Separate.
- Conjecture. Investigate. Withhold.

$$
P\subseteq NP\subseteq PSPACE\subseteq EXP
$$

$$
P\subsetneq EXP,\qquad P\stackrel{?}{=}NP
$$

## Define

$$
P=\bigcup_{k\ge1}\mathrm{DTIME}(n^k)
$$

$$
NP=\bigcup_{k\ge1}\mathrm{NTIME}(n^k)
$$

$$
L\in NP\iff\exists V\in P,\exists q\in\mathrm{poly}:\forall x,\quad x\in L\iff\exists w,\ |w|\le q(|x|)\land V(x,w)=1
$$

- Encode. Measure. Bound. Halt.
- Decide. Verify. Distinguish.
- Accept. Reject. Terminate.
- Quantify. Uniformize. Generalize.

## Reduce

$$
A\le_m^p B\iff\exists f\in FP:\forall x,\ x\in A\iff f(x)\in B
$$

$$
\forall A\in NP:\ A\le_m^p SAT
$$

$$
SAT\in NP,\quad SAT\in P\iff P=NP
$$

$$
3SAT\in P\iff CLIQUE\in P\iff P=NP
$$

- Transform. Preserve. Compose. Verify.
- Reduce. Solve. Recover.
- Distinguish. Approximate. Optimize.
- Never conflate.

## Search

$$
F:\{0,1\}^n\to\{0,1\}
$$

$$
SAT(F)=\bigvee_{x\in\{0,1\}^n}F(x)
$$

$$
\sum_{x\in\{0,1\}^n}1=2^n
$$

- Enumerate. Evaluate. Short-circuit.
- Branch. Prune. Backtrack. Memoize.
- Restrict. Query. Reconstruct. Verify.

$$
SAT(F)=SAT(F|_{x_1=0})\lor SAT(F|_{x_1=1})
$$

$$
P=NP\Rightarrow FP=FNP
$$

- Decide. Recover. Bound.
- Never generalize.

## Differentiate

$$
f(t)=t^k,\quad g(t)=2^t,\quad k\ge1,\ t>0
$$

$$
f'(t)=kt^{k-1},\quad g'(t)=\ln(2)\,2^t
$$

$$
f''(t)=k(k-1)t^{k-2},\quad g''(t)=(\ln2)^2\,2^t
$$

$$
\frac{f'(t)}{f(t)}=\frac{k}{t},\quad
\frac{g'(t)}{g(t)}=\ln2
$$

- Extend. Differentiate. Compare.
- Illustrate. Never prove.

## Integrate

$$
\int_0^N t^k\,dt=\frac{N^{k+1}}{k+1}
$$

$$
\int_0^N 2^t\,dt=\frac{2^N-1}{\ln2}
$$

$$
\sum_{i=0}^{N}2^i=2^{N+1}-1
$$

- Accumulate. Integrate. Sum. Distinguish.
- Preserve. Bound. Compare.

## Limit

$$
\forall k\ge0:\quad \lim_{n\to\infty}\frac{n^k}{2^n}=0
$$

$$
\lim_{n\to\infty}\frac{\ln n}{n}=0
$$

$$
\lim_{t\to\infty}\ln\left(\frac{2^t}{t^k}\right)=+\infty
$$

- Dominate. Compare. Extrapolate cautiously.
- Never infer.

## Relax

$$
x_i\in\{0,1\}\ \longrightarrow\ x_i\in[0,1]
$$

$$
\max_{x\in\{0,1\}^n}h(x)\le\max_{x\in[0,1]^n}h(x)
$$

$$
h(x)=x(1-x),\quad h'(x)=1-2x,\quad h''(x)=-2
$$

$$
\max_{x\in[0,1]}h(x)=\frac14,\quad
\max_{x\in\{0,1\}}h(x)=0
$$

- Relax. Differentiate. Optimize. Compare.
- Round. Verify. Reject.
- Never equate.

## Complement

$$
coNP=\{L:\overline L\in NP\}
$$

$$
P=coP,\quad P\subseteq NP\cap coNP
$$

$$
P=NP\Rightarrow NP=coNP\land PH=P
$$

$$
NP\ne coNP\Rightarrow P\ne NP
$$

- Complement. Alternate. Quantify.
- Distinguish. Withhold.

## Separate

- Relativize. Diagonalize. Encounter.
- Naturalize. Assume. Encounter.
- Algebrize. Extend. Encounter.
- Bypass. Prove. Verify.

$$
\exists A:\ P^A=NP^A,\qquad \exists B:\ P^B\ne NP^B
$$

- Distinguish. Condition. Cite.
- Never conclude.

## Resolve

$$
P=NP\iff SAT\in P
$$

$$
P\ne NP\iff \exists L\in NP:\ L\notin P
$$

- Construct. Prove. Bound. Generalize.
- Alternatively, separate.
- Quantify. Refute. Recheck.
- Never substitute. Never assume.
- Benchmark. Reproduce. Preserve.
- Distinguish. Publish. Invite. Correct.

## Cite

- [Consult](https://www.claymath.org/millennium/p-vs-np/).
- [Define](https://www.claymath.org/library/monographs/MPPc.pdf#page=84).
- [Reduce](https://introtcs.org/public/lec_13_Cook_Levin.html).
- [Survey](https://www.scottaaronson.com/papers/pnp.pdf).
- [Algebrize](https://eccc.weizmann.ac.il/eccc-reports/2008/TR08-005/).
- [Complement](https://www.cs.uic.edu/~block/courses/cs505-spring2025/lecture-06.html).

## Withhold

$$
P\stackrel{?}{=}NP
$$

- Investigate. Experiment. Differentiate. Integrate. Verify.
- Never proclaim.
