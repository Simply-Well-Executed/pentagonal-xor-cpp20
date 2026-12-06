<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# BOOLEANSTAR: accessible static operator atlas

Status: EXPLORATORY; native MSVC/CTest NOT_RUN; RELEASE HOLD.
Baseline: 6e4f7f1feb40036e2c2e521508f240db881304e5.
Source: shared/BOOLEANSTAR.hpp. This is an additive PENTASTAR erratum, not replacement of the frozen geometry.

## Start here

A Boolean is one of two values: false (0) or true (1). An operand is an input value; an operator is the rule that combines inputs. A truth table lists the result for every possible input. A and B are two independent switches. In BOOLEANSTAR, A controls the five outer projected vertices and B controls the five inner projected vertices. The original geometry, vertex identifiers and edge records remain unchanged. Projection radius zero collapses a group to the center; it is not a physical hinge or an edge-length-preserving fold.

The canonical source uses R=1000000 and r=999999 (maximum arithmetic boundary). The exact source squared-edge expression is a+b*phi, with a=1999998000001, b=-999999000000, phi=(1+sqrt(5))/2. These coefficients are NOT independent Boolean switches: setting a to zero alone would make the squared length negative. The switches control a derived projection instead.

| State | A | B | Meaning |
|---|---:|---:|---|
| 00 | 0 | 0 | Both groups projected to center |
| 10 | 1 | 0 | Outer group extended |
| 11 | 1 | 1 | Both groups extended; original nondegenerate geometry |
| 01 | 0 | 1 | Inner group extended |

UNFOLD maps (A,B) to (NOT B,A); FOLD maps (A,B) to (B,NOT A). Each reverses the other; four forward steps return to the original state. The sequence 00,10,11,01 changes one switch at each transition (Gray code).

## VISTA: observe before combining

Source references: shared/NETWORK_PRIME.hpp, shared/vista_symbolic_custody.hpp, shared/pentagonal_vista_9x9.hpp. VISTA::POWER uses coordinate endpoint semantics: level zero returns RAW (the original coordinate); any positive level complements both bits. Levels 1,2,23 therefore have identical endpoints, not identical executed workloads. WORD is the analogous eight-bit endpoint. WALK is a separate bounded execution (levels 0..5), not interchangeable with POWER. The older 9x9 VISTA observer records capture, verify and synthesize after each six-gate loop; it has 54 gate ticks and 27 reporting ticks, not 81 distinct Boolean evaluations. BOOLEANSTAR implements only the two-bit endpoint reference, avoiding the older standard-library dependency. A matching endpoint is not authenticated provenance.

## Complete binary truth atlas

Input order here is 00,01,10,11 (binary index 2*A+B). Each result is one bit. Mask is the decimal integer whose bit at that index is the output. The Gray-cycle display order differs; do not confuse the two.

| Mask | Name | Plain-language meaning | 00 | 01 | 10 | 11 |
|---:|---|---|---:|---:|---:|---:|
| 0 | FALSE | Always false | 0 | 0 | 0 | 0 |
| 1 | NOR | Neither input is true | 1 | 0 | 0 | 0 |
| 2 | B AND NOT A | Only B is true | 0 | 1 | 0 | 0 |
| 3 | NOT A | A is false | 1 | 1 | 0 | 0 |
| 4 | A AND NOT B | Only A is true | 0 | 0 | 1 | 0 |
| 5 | NOT B | B is false | 1 | 0 | 1 | 0 |
| 6 | XOR | Exactly one input is true | 0 | 1 | 1 | 0 |
| 7 | NAND | Not both inputs are true | 1 | 1 | 1 | 0 |
| 8 | AND | Both inputs are true | 0 | 0 | 0 | 1 |
| 9 | XNOR | Inputs agree | 1 | 0 | 0 | 1 |
| 10 | B | Return B | 0 | 1 | 0 | 1 |
| 11 | A implies B | False only when A is true and B is false | 1 | 1 | 0 | 1 |
| 12 | A | Return A | 0 | 0 | 1 | 1 |
| 13 | B implies A | False only when B is true and A is false | 1 | 0 | 1 | 1 |
| 14 | OR | At least one input is true | 0 | 1 | 1 | 1 |
| 15 | TRUE | Always true | 1 | 1 | 1 | 1 |

## Project-specific names and boundaries

- XAND: the current pinned shared/XAND.hpp explicitly proposes equivalence (XNOR), with true identity. BOOLEANSTAR calls that implementation, not a new definition. Older STARYA uses an injected XAND policy; its historical semantics are not silently changed.
- XOR: exclusive OR; identity false. AND identity true. OR identity false. Identity means a starting value that leaves the other input unchanged under that operator.
- NOP: explicit no operation. Preserve the accumulator, including its value false. A missing operand is not NOP and is not false. The AIRGAP distinction in shared/XAND_AIRGAP.hpp also separates missing, observed and sample values. This atlas is synthetic and does not implement TPM or receipt authentication.
- XORP: no exact source definition established in the inspected material. HOLD; no guessed truth table.
- QUARAN: earlier exploratory operator composition; exact ordered stage list unresolved. HOLD.
- QUARAM: earlier proposed syntactic derivation from QUARAN by replacing XOR stages with AND; ordered composition provenance must be retained. Not algebraically equivalent by default. HOLD until the original chain and policy are explicitly supplied.
- QUAREN: governance-only freeze/cloture/review safeguard in the fictional shared design world, not a Boolean operation. HOLD if supplied as a computational operator. Do not conflate with QUARAM or QUAREM.

## Nine-stage explicit chain

The accumulator is the current result. Each stage takes the previous accumulator and one explicitly present right operand, except NOP. The order is left-to-right; parentheses are equivalent to nesting each preceding result as the left operand. The original input and each before/after value remain in the trace. Nine is the selected bounded interface, not a mathematical limit on Boolean logic. Ten stages are rejected before reading any stage. Missing right input or unresolved operator stops the chain; no later stage executes. An explicit false operand is different from a missing input.

| Step | Before | Operator | Right input | After | Explanation |
|---:|---:|---|---|---:|---|
| 1 | 0 | XAND | 1 | 0 | Inputs disagree |
| 2 | 0 | XOR | 1 | 1 | Exactly one true |
| 3 | 1 | OR | 0 | 1 | At least one true |
| 4 | 1 | AND | 1 | 1 | Both true |
| 5 | 1 | NOP | absent | 1 | Explicitly preserve accumulator |
| 6 | 1 | XNOR | 0 | 0 | Inputs disagree |
| 7 | 0 | XOR | 1 | 1 | Exactly one true |
| 8 | 1 | AND | 1 | 1 | Both true |
| 9 | 1 | XAND | 0 | 0 | Inputs disagree |

A result of false is a valid READY outcome, not an error. HOLD means the required information is absent or undefined; INVALID means malformed input. Neither may become READY by default. Boolean reduction is generally many-to-one: the final bit cannot reconstruct both original inputs. Only the separate two-bit fold/unfold state transition is reversible; original operands and intermediate trace must be retained for audit.

## Acceptance

Compile-time checks cover 64 truth-table observations, all four fold inverses, VISTA raw and positive endpoints, and the nine-stage trace. Additional negative fixtures cover missing input, ten-stage chains and unresolved operator names. Tests are synthetic only. Native MSVC execution, physical hinge geometry, custom operator definitions and production custody remain HOLD. No historical files or legal references are altered by this atlas. No measured performance claim.

Chosen, never assumed.
