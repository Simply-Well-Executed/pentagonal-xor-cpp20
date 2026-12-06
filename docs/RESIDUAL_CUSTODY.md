<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# Residual custody

EXPLORATORY | RELEASE=HOLD | 2026-12-05

[residual_custody.hpp](../shared/residual_custody.hpp) classifies supplied unsigned exact residual records. It is inspired by [COREAO](COREAO.md), but does not replace the existing binary64 normalized residual algorithm in shared/coreao.hpp. No conversion or rounding of COREAO output is introduced.

Presence, admissibility, maximum, tolerance, tolerance presence and comparability are distinct. Missing observations HOLD; inadmissible observations INVALID; missing tolerance or unestablished comparability HOLD; only a present admissible comparable maximum at or below an explicitly present tolerance passes the structural comparison. Zero tolerance is valid when explicitly supplied. Default zero is not evidence. All original fields remain unchanged.

The caller must retain exact unit and scale, comparison protocol, source revision, all individual residuals and independent evidence of coverage and maximum computation. Supplied flags do not authenticate evidence. This header neither computes the maximum nor establishes source authenticity, native qualification, performance or authorization. Eleven static assertions cover default state, invalid input, missing tolerance, incompatible units/protocol, exact zero, boundary equality and maximum unsigned values. Native MSVC compilation, integration and attribution reconciliation remain HOLD. No standard-library headers or new runtime dependencies.
