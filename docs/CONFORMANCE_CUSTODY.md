<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# Conformance custody and observer composition

EXPLORATORY | RELEASE=HOLD | 2026-12-05

[Conformance custody](../shared/conformance_custody.hpp) retains expected and observed raw outcomes independently of protocol agreement. All 18 declared combinations are asserted (14 HOLD, 2 FAIL, 2 PASS), plus two unknown-enum controls. An expected fault can pass conformance without becoming a successful execution. Protocol match requires independently established exact expected fault identity, conditions and source revision, not just matching exit bits.

[Observer composition](../shared/conformance_observer.hpp) reuses the existing SYMBOLIC, optimization, domain and residual classifiers without modifying them. Each record retains its original witness and classification, then derives a separate criterion outcome and conformance decision. These criterion outcomes are not process exit codes. SYMBOLIC criterion is exact evaluation; unevaluated symbolic results HOLD for that criterion, not a mathematical failure. Domain criterion is agreement of admission decisions, including both-reject, not permission to evaluate. Optimization criterion is ordered FOLD, residual criterion is valid tolerance comparison. Invalid or contradictory source evidence remains visible even if the expected-negative test passes. The borrowed symbolic payload and metadata remain retained with caller-managed lifetime.

No conformance PASS substitutes for domain admission, numerical exactness, CLEAN/NEAT qualification, native tests, authorization or source authenticity. Sixteen composition assertions are authored. No workflow, standard-library header, execution or release introduced. Native MSVC compilation, build integration, existing caller migration and attribution reconciliation remain HOLD.
