<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# Equal cardinality, distinct topology (audit witness)

EXPLORATORY | RELEASE=HOLD | 2026-12-05

The additive header [audit_topology.hpp](../shared/audit_topology.hpp) preserves the original operand registry. Its MATRIX template stores both extents and explicit axis identities. OPERANDS uses the canonical 14 operand identities and 3 mode slots; DOCUMENTS uses the historical seven common Markdown blobs across six PR routes (#97 through #102). Both have cardinality 42. Equal cardinality alone establishes neither axis identity nor structural/topological equivalence. Even equal extents do not establish equal axis semantics.

The audit fixture is a complete Cartesian product, with each occurrence weighted equally for this illustrative probability model. H(content)=log2(7), H(route)=log2(6), H(content,route)=log2(42). The route uncertainty conditional on content is log2(6). These are Shannon entropy statements for this fixture, not measured storage requirements or stability. The code does not evaluate logarithms, assign probability models to other inventories, or reconstruct Git history. Reconstruction additionally requires exact occurrence records, paths and revisions. Preserve every route, including failed evidence.

Compile-time assertions check both totals, different extents, different axes, and equal-extent/different-axis negative controls. Native MSVC execution has not been performed; no standard-library or network calls are introduced. No workflow or prior lexicon is modified. Full attribution and release qualification remain HOLD pending verification.
