<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# Optimization custody

EXPLORATORY | RELEASE=HOLD | 2026-12-05

[optimization_custody.hpp](../shared/optimization_custody.hpp) is an additive structural classifier for the CLEAN_FOLD / NEAT_FOLD policy in [AGENTS.md](../AGENTS.md). Both evidence states default to HOLD. CLEAN failure blocks; CLEAN missing or invalid holds; only CLEAN PASS permits consideration of NEAT. Unknown enum values hold. All nine declared state pairs and two invalid-enum controls are covered by authored static assertions.

The caller must independently establish equivalence across the declared domain, precision, invalid-input behavior, rights, provenance and regression evidence before supplying CLEAN PASS. NEAT requires a justified reduction of work or complexity; measured speed claims require comparable execution evidence. This classifier neither runs tests nor authenticates supplied statuses, changes source, proves performance, authorizes release or replaces the original algorithm. If CLEAN has not passed, NEAT is not evaluated for the aggregate decision, but its supplied record is not erased. Native MSVC compilation, integration and attribution reconciliation remain HOLD. No standard-library headers, network dependency or workflow introduced.
