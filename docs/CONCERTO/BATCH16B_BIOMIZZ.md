# Batch 16B: TORNRADAM / BIOMIZZ / ALONZ
SPDX-License-Identifier: 0BSD

Baseline 7a401d247bd8760edc3cf55841220d9185cc8ff0.
Single currency/book/period/protocol per invocation. Versioned balance
contributions only, not deduplication of independent payments or journal
events. Canonical amount commitment includes scope, datum, limb width,
normalized sign and exact rational numerator/denominator. TORNRADAM
manifest retains source, revision and route. Independently retained
manifest required. Sum only RADAM contributions. Equal revision conflict
returns REVIEW without publishing a financial result. Arithmetic REVIEW
publishes signed PIGMA (calculated minus observed). Caller must distinguish
by checking fresh output; no fraud or actuarial certification.
Synthetic 100/120/120/30 gives 150, not 370. Missing anchor HOLD,
wrong scope/changed amount REJECTED, conflicting 121 REVIEW.
No physical deletion, foreign runtime, FX conversion or native execution.
RELEASE HOLD.
