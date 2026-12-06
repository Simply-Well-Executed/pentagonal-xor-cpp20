<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# Domain custody

EXPLORATORY | RELEASE=HOLD | 2026-12-05

[domain_custody.hpp](../shared/domain_custody.hpp) retains independent source and candidate admissibility and observation presence. GLINT here is a scoped finite-state comparison, not a replacement for GLINT13D. INSPECT refuses missing evidence, invalid source and invalid candidate; GLINT additionally distinguishes both-reject, expansion, contraction and both-admit. Both-reject is a matching per-input domain decision, not permission to evaluate an invalid operand. Both-admit does not prove equivalent numerical results.

All 32 Boolean combinations are enumerated in authored static assertions: 28 HOLD, one each of both-reject, expansion, contraction and both-admit. Aggregate inspection counts: 28 HOLD, 2 INVALID_SOURCE, 1 INVALID_CANDIDATE, 1 ADMISSIBLE. These are synthetic state fixtures, not all possible numerical inputs or repository declarations. Source and candidate observations must be obtained independently under the same frozen input, units, domain and protocol; caller must retain exact operand and revision. The existing DecaSigma nested domain exclusions remain unchanged. No proof of full domain equality, native execution, release or attribution reconciliation is claimed. No workflow or standard-library dependency introduced.
