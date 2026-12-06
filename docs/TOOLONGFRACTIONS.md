<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

-->
# TOOLONGFRACTIONS

The twelve visible YEAGERFWA/OPM keys form a canonical ascending-key catalog. A tower of length n (1 through 12) selects distinct keys without replacement and assigns a full binary division tree. Order and shape ranks are separate; a combined rank reconstructs both on demand. Original OPM token identities remain reconstructible from the original catalog source. No source records are deleted.

ORDERS(n) = 12!/(12-n)!
SHAPES(n) = Catalan(n-1)
COUNT(n) = ORDERS(n)*SHAPES(n)

Length 12 has 28158588057600 towers. The sum over lengths 1 through 12 is 37491632258664. These are structural counts, not counts of distinct numerical values. Repeated leaves and unbounded depths are outside this initial finite protocol; those require a new explicit bound or enumeration protocol.

FRACTIONIZER splits a rank into left subtree size and two child ranks. REALIZATION uses existing signed exact toolong_ratio arithmetic and explicit caller-supplied leaf bindings. Unbound leaves yield HOLD, zero divisors yield ZERO_DIVISOR. Resource failures can propagate as exceptions; no rounding or silent narrowing is permitted. The existing TOOLONG dependency uses the standard library; this adapter is not STD-free. No semantic value is inferred from rearranged P=NP glyphs. This is not a proof of P=NP.

Example: with three leaves all bound to 2, A/(B/C)=2, while (A/B)/C=1/2. Distinct structures can coincide numerically for other bindings; do not discard source ranks.

Native MSVC test registration added; execution NOT TESTED. No exhaustive traversal or evaluation of trillions of records has been performed.

- [Source](../shared/TOOLONGFRACTIONS.hpp)
- [Regression](../tests/toolongfractions_test.cpp)
- [YEAGERFWA](YEAGERFWA.md)
- [TOOLONG](TOOLONG.md)
- [Engineering ethics](../CODE_OF_CONDUCT.md)

## Bounded fold

[FOLDINGTOOLONG](FOLDINGTOOLONG.md) flattens selected towers to exact factor masks while preserving original nonzero obligations and source rank.
