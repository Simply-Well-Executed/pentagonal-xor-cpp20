<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# EQUILIBIRIUM: 1D–16D recovery and mathematical ladder

EXPLORATORY; native NOT_TESTED; release HOLD. User spelling EQUILIBIRIUM preserved. Stacked on PR #395 at a57918c6979e98238b2646cde23af0bc074b8e82; no parent changes.

## Orphan inventory

Visible conversation proposals compared with the parent source: LANDAU and five-model adapters already committed; WINKLE adaptive and CROSSBIND already committed. Newly recovered in [equilibirium_recovered_models.hpp](../shared/equilibirium_recovered_models.hpp): WINKLE exact factored variance and checked integer threshold (overflow HOLD, integer multiplier only), versioned predecessor transition (not full immutable storage or replay), recovery composition, CROSSBIND 512 binary masks plus 2048 single-domain injections, and 19683 ternary encode/decode enumeration with 81 chunks of 243. Invalid ternary vectors must be rejected via valid=false. CONFLICT precedence retains HOLD mask on valid vectors. Combined multi-domain 2^36 and 3^36 spaces not exhaustively enumerated. No synthetic interaction counts admitted as observed evidence. Conversation inception beyond visible context not independently verified.

## Ranking method and frozen shortlist

Score = 3*A + 2*P + C, where A is arithmetic-looking source lines, P lines containing static_assert, C lines containing constexpr. Strip block and line comments and preprocessor lines. Arithmetic-looking means a line containing +, *, /, %, <<, >>, spaced subtraction or adjacent alphanumeric subtraction, excluding lines beginning using, namespace, struct, class, enum. This lexical proxy is not a proof of mathematical sophistication, can count pointers/operators and favors larger files. Sort descending score, ties by path. Shortlist selected from repository-wide attribution path inventory using math/geometry/ratio/identity-related names and relevant recovery dependencies; fetched 24 source files at frozen parent. Not an exhaustive source scan of the repository or other branches.

| Rank | Source | A | P | C | Score |
|---:|---|---:|---:|---:|---:|
|1|shared/physics_lab_geometry.hpp|35|0|93|198|
|2|shared/sigma_form_area_q62.hpp|47|1|47|190|
|3|shared/sigma_form_geometry.hpp|39|0|20|137|
|4|shared/INTEGRITY.hpp|1|55|8|121|
|5|shared/fudgelessslippingtoolong_12d.hpp|26|2|24|106|
|6|shared/toolong_q62_core.hpp|22|9|17|101|
|7|shared/physics_lab_formulium.hpp|14|3|43|91|
|8|shared/physics_lab_units.hpp|10|4|38|76|
|9|shared/five_mathematical_models.hpp|9|19|10|75|
|10|shared/precision_rounding_policy_001.hpp|19|1|4|63|
|11|shared/toolong_ratio.hpp|21|0|0|63|
|12|shared/pentagonal_vista_9x9.hpp|17|3|5|62|
|13|shared/winkle_adaptive_bayesian.hpp|6|9|19|55|
|14|diaery/folimid.hpp|6|9|15|51|
|15|shared/longa_vectoring.hpp|15|0|6|51|
|16|shared/crossbind.hpp|7|3|19|46|
|17|shared/SCAFFOLD.hpp|9|2|10|41|
|18|shared/rounding_witness.hpp|2|14|3|37|
|19|shared/OCEANSTREAM_WIDE_RATIO.hpp|7|0|8|29|
|20|shared/tooling_area.hpp|3|4|11|28|
|21|shared/dektana_custody.hpp|4|1|9|23|
|22|shared/integrity_entropy.hpp|1|1|4|9|
|23|shared/REASONABLE_GEOMETRY.hpp|0|2|4|8|
|24|shared/LAMBOSIS_MESH_GEOMETRY.hpp|1|0|2|5|

## Ladder

[equilibirium.hpp](../shared/equilibirium.hpp) contains 16 ranked source paths and exact Git blob IDs plus 16 direct source probes. WINKLE, DEKTANA, SCAFFOLD and INTEGRITY are also composed in the recovered RECOVERY adapter; no source module replaced. Existing transitive dependencies include standard-library code; no new third-party dependencies introduced and no STD-free whole dependency claim.

The ladder evaluates nested prefixes d=1..16 of a dimensionless signed residual vector. Under a common declared protocol, E_d=sum(w_i*r_i^2). Residual magnitude bounded by 1,000,000, weights positive and at most 198, sum bounded by 16*198*10^12 < 2^64. Positive and negative errors cannot cancel. BALANCED requires all reviewed present distinct source references and zero residual; IMBALANCE takes precedence over HOLD while missing mask retained. A partial norm is not complete when missing mask is nonzero. Source IDs are caller assertions, not authenticated proof. No mixing physical units or claiming that 16 computational coordinates represent 16 physical spatial dimensions. Synthetic zero-vector fixture and one-axis perturbations across all prefixes, opposite signed residuals and missing last axis are source assertions only. source_probe is separately callable and not used to manufacture qualified axis evidence; native build and runtime probe execution remain HOLD. Exact ratio probe uses existing TOOLONG runtime API.

No automated execution, no new workflows, no clinical or physical qualification. 0BSD attribution reconciled separately.
