<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# Custody integration and outstanding review register

EXPLORATORY | RELEASE=HOLD | 2026-12-05

Source baseline b32514d6d142489326bd21a39677b9ca0d8467ca. Canonical [nullRPC](../shared/nullrpc.hpp) reused unchanged. Sixteen existing custody headers expose distinct LOCAL_ORG / LOCAL_INT and LOCAL aliases, with domain-specific constexpr verification fixtures. [DEKTANA](../shared/dektana_custody.hpp) and [reduction custody](../shared/reduction_custody.hpp) add two more local contracts. Deleted REMOTE entry is an interface property only, not evidence of transitive source, link or runtime network isolation. No new external dependency or workflow.

DEKTANA retains ten domain-indexed receipts for Boolean, arithmetic, constants, memory, registers, loops, branches, duplication, dependencies and consistency. Every receipt must match discovery, baseline, candidate and scope keys. Keys are caller-issued nonzero handles, not hashes or authenticated Git identities; retain the full revision and scope in the external record. Fresh discoveries reset the count without mutating the old cycle. Explicit review, ordered CLEAN/NEAT and positive conformance are independently required for aggregate PASS. Expected-negative conformance never qualifies failed optimization. Duplicate slot/domain identity and stale records HOLD. Fixtures are synthetic, not performed reviews. This model is distinct from the unrelated four-field FORMULIUM DEKATANA.

| Outstanding intuition | Disposition |
| --- | --- |
| nullRPC across current custody headers | Local aliases and scoped assertions authored; native compile/link/runtime review HOLD |
| DEKTANA / optimization / conformance | Ten-domain composition authored; actual source-bound receipts HOLD |
| Reduction scale | LCD-backed reconstruction implemented; native verification HOLD |
| VISTA powers / RAW / 9x9 | Existing adapters retained; actual execution and independent exact verification HOLD |
| SYMBOLIC / GammaGamma / LONGA / JEWEL / SEAL / arbitrary symbols | Generic observer contract exists; concrete caller migration and lifetime review HOLD |
| Residual / domain / conformance | Existing composition retained; exhaustive real operand coverage HOLD |
| Transactional occupancy | Preflight only; allocation, atomic publication and concurrency integration HOLD |
| Rounding | Existing bounded exact-remainder adapter retained; caller migration HOLD |
| SECURITY | Review requirements documented; actual source, dependency and runtime review HOLD |
| Declaration-wide initialization | No complete semantic declaration census or corrective sweep established; HOLD |
| Native MSVC C++20 /O2 | No compiler or CTest execution in this session; HOLD |
| Attribution | Reconcile ledger against actual tree separately; no legal qualification inferred |
| Historical Markdown audit | Provisional occurrence counts need deduplication and persistent reconciliation |

Do not aggregate these holds into a passing qualification. No merge, release, external execution, blanket rewrite or automatic admission.
