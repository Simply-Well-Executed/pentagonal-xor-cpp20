<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

-->
# FOLDINGTOOLONG

FOLD and FOLDTOOLONGFRACTIONS extend the existing TOOLONGFRACTIONS distinct-leaf protocol (one through twelve leaves). Inspired by source-preserving DUTCH_FOLD and TriPi traversal, not a replacement for their algorithms.

Each receipt preserves the original tower and rank, and derives three catalog-index masks: numerator factors, denominator factors, and original nonzero obligations. For a division L/R, numerator = L.numerator OR R.denominator, denominator = L.denominator OR R.numerator. The nonzero mask retains both subtree obligations and every leaf in R. Distinct leaves are required; repeated factors are outside this protocol.

Example A/(B/C) folds to AC/B, but B and C must both be nonzero. Unknown bindings hold evaluation. A violated original division domain yields ZERO_DIVISOR. Exact rational arithmetic uses existing TOOLONG with its standard-library dependencies. No rounding, narrowing, or source deletion. Equal masks describe the same expression and domain for the same catalog bindings; coincidental numeric equality does not establish structural equivalence.

The fold visits each node of a selected binary tower once, apart from bounded rank-splitting and catalog lookup overhead. This does not enumerate all equivalence classes or establish P=NP. Source rank and parenthesization remain reconstructible. No native MSVC execution yet; regression source checks all structural ranks through four leaves and compares exact results through three leaves under four binding sets. Release HOLD.

- [Source](../shared/FOLDINGTOOLONG.hpp)
- [Regression](../tests/foldingtoolong_test.cpp)
- [TOOLONGFRACTIONS](TOOLONGFRACTIONS.md)
- [Engineering ethics](../CODE_OF_CONDUCT.md)
