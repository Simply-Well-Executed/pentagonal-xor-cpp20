<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# Operand vocabulary custody: stability and entropy

EXPLORATORY | RELEASE=HOLD | 2026-12-05

Preserve the original 14 operand identities, 3 conceptual modes, 42 slots and 24 exact spellings in shared/quantum_operand_lexicon.hpp. Gain (+), dispersion (-), stability (=) are project-local labels, not standard mathematical operator spellings. Gain is an output/input ratio with specified quantity and units; dispersion describes spread; stability describes response to perturbations in a specified dynamical system. Shannon entropy is expected uncertainty of a probability distribution, H = -sum p log2 p (bits, with zero terms defined by continuity). Neither entropy nor dispersion alone proves dynamical stability. A fixed fair-coin distribution has one bit of entropy per toss; a deterministic unstable trajectory can have zero uncertainty given exact initial conditions. Do not conflate entropy with thermodynamic entropy or an entropy rate.

The additive header reuses canonical mode and slot types and separately records a proposed entropy observation with domain undefined. No fourth mode, new glyph, numeric evaluator, rounding conversion, probability estimation, or physics claim is introduced. Four inferred shift spellings remain inferred; no invented authorization. Compile-time witnesses preserve counts and syntax provenance. Native MSVC /O2 execution and attribution ledger reconciliation remain HOLD; tests are authored, not executed. No workflow, original lexicon or historical evidence is modified.

Reference review, Wikipedia, 2026-12-05:
- https://en.wikipedia.org/wiki/Gain_(electronics)
- https://en.wikipedia.org/wiki/Statistical_dispersion
- https://en.wikipedia.org/wiki/Lyapunov_stability
- https://en.wikipedia.org/wiki/Entropy_(information_theory)
