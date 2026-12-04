<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

-->
# YEAGERFWA = OPM

Exploratory fixed four-token experiment. Source alphabet identities are P1, equals, N, P2. Both P identities render as P. Four independently selected identities in four positions yield 256 records; retaining each identity exactly once yields 24 permutations; rendering the two P identities identically yields 12 visible strings, each with multiplicity two.

R retains source identity before CLIPPING; F forwards the selected view. The 232 excluded assignments remain reconstructible from their source IDs. No semantic validity or physical significance is inferred from clipping.

COREAOING compares forward and backward admitted-ID masks and visible-key masks using FORMULIUM SILVERHAND_JUSTICE::COREAO with core and envelope zero. XOR shell equality verifies agreement, not independence or completeness by itself. The regression separately checks source-ID reconstruction, counts, multiplicities and malformed witnesses.

## Why this is not a P versus NP solution

P is the class of decision problems solvable by deterministic polynomial-time algorithms. NP is the class of decision problems with polynomial-time verifiable certificates, equivalently nondeterministic polynomial-time decidability. NP is one class name, not N multiplied by P. P is contained in NP. The unresolved question is whether the reverse inclusion holds.

Reordering letters in P=NP does not transform a decision problem or its language. The fixed-size 256-record search has no growing problem-instance input. A generalized n-position enumeration with n possible tokens per position has n^n assignments; n distinct token permutations have n! arrangements. Removing duplicate renderings does not provide a polynomial-time algorithm for arbitrary SAT or another NP-complete decision problem.

A proof of P=NP would require a correct polynomial-time algorithm for an NP-complete problem or equivalent rigorous proof. A proof of P!=NP would require a separation argument. No such proof follows from this experiment. Exact integer counting and COREAO reconciliation are useful evidence for the stated finite experiment only.

## Qualification

Source and regression committed; native MSVC execution NOT TESTED. SURRENDER and engineering ethics apply. No flight behavior, targeting, physical model or release authorization is implied.

- [Source](../shared/YEAGERFWA.hpp)
- [Regression](../tests/yeagerfwa_test.cpp)
- [Laboratory guide](PHYSICS_LAB_FORMULIUM.md)
- [Engineering ethics](../CODE_OF_CONDUCT.md)
- [Repository home](../README.md)

## Tower expansion

[TOOLONGFRACTIONS](TOOLONGFRACTIONS.md) enumerates distinct-leaf order and binary fraction shape by rank; numeric evaluation requires explicit bindings.
