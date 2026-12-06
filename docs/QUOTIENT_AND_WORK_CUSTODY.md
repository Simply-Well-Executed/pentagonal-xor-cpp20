<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# Quotient and work custody

EXPLORATORY | RELEASE=HOLD | 2026-12-05

[Quotient custody](../shared/quotient_custody.hpp) and [work custody](../shared/work_custody.hpp) apply the CONTRIBUTING requirement to initialized records. Presence defaults false; an explicit zero is not missing evidence. Both preserve original operands and reuse the existing LCD and REDUX algorithms. The quotient adapter distinguishes missing input, valid zero, nonzero divided by zero, and explicit 0/0 (undefined as a quotient; indeterminate form in limit contexts). Invalid derived fields are placeholders, not numerical results. The work adapter distinguishes undefined baseline, unchanged, reduced, expanded and eliminated work. Elimination is not measured infinite speedup. The caller must establish comparable workloads, units, metric and source provenance; presence is not proof of comparability or authority.

23 static assertions authored across the two headers. No native execution, build integration, release approval or attribution reconciliation is claimed. No existing algorithm or historical record modified. No new standard-library headers, workflow or network dependency.
