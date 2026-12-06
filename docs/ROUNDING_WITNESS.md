<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# Exact remainder custody

EXPLORATORY | RELEASE=HOLD | 2026-12-05

The [rounding witness](../shared/rounding_witness.hpp) implements a bounded nonnegative head/tail/denominator adapter for [ROUND-FIRST](../shared/precision_rounding_policy_001.hpp). Its caller supplies an exact decomposition H+T/D, with D>0 and T<D. It uses the existing nearest_odd_up decision once. It retains all three source fields, signed residual (sign plus magnitude), validity and overflow status independently from the derived integer. A valid zero is not an invalid placeholder. No truncation or wrap is accepted as a rounded result.

Historical PR #103 EULER_NATIVE.md at a81376baf169eaeaeddb1d2ae0339e7bb7de93d0 describes Q64 e/4, ties-to-even, and a compiler-specific 128-bit extension. That experiment remains historical evidence; this adapter does not replace it or qualify a Q64 source multiplication. Canonical Q62 and arbitrary-width rational conversions retain their own source and scale contracts. For signed or arbitrary-width inputs use the existing exact rational adapter, not this unsigned bounded witness. Callers must retain upstream source word, scale and revision.

Static assertions cover odd/even midpoint heads, non-midpoints, valid zero, zero denominator, invalid remainder, maximum-head overflow and exact residual sign. Authored assertions are not executed tests. Native MSVC compilation, build integration and attribution reconciliation remain HOLD. No standard-library headers, network calls or workflow changes.
