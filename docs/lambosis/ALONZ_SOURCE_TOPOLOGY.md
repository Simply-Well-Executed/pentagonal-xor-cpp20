<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# GLONASS-038 ALONZ source topology

Baseline: `560b525bc22f49602bd5c15a2e02229a3084e795`. Source inventory and relationship registry are derived
from GLONASS-037 literal include inspection at this exact revision, reconciled
against its attribution ledger. No model source was modified.

* 10 original root IDs retained; 77 additional source identities numbered 11–87
  in prior traversal discovery order. IDs are local to this registry.
* 87 unique paths; 107 directed consumer-to-provider literal local includes.
* Root membership includes the root itself. 39 nodes reachable from multiple roots.
* Shared source identities appear once; edges preserve distinct consumer relationships.
* Paths, Git blob identities and attribution dispositions are copied from the pinned
  ledger. Additional sources were independently read back in GLONASS-037.
* PENCE_REVIEW remains PENCE_REVIEW. No grant, legal ownership, patent claim,
  component approval or empirical qualification inferred.
* Standard-library includes excluded from local node/edge counts. LOIAG,
  FLYORFLEE and GOLGEYE reach toolong.hpp and toolong_ratio.hpp; DREAM does not.
* Conditional compilation, macro-generated includes, reverse dependents,
  actual linker closure and whole-repository completeness are not established.
* All nodes are THEORY / NOT_TESTED for this manifest program. No new observations,
  protocol freezes, optimization trees, or PRACTUM authorization.
* Registries have canonical root LICENSE sidecars; TSV syntax remains intact.

THEORY -> ALONZ -> PRACTUM -> OBSERVATION; optimization follows evidence.
