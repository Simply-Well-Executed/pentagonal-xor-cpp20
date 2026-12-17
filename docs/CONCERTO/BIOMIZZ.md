# BIOMIZZ: single C++20 statistics and actuarial entry point
SPDX-License-Identifier: 0BSD

Baseline 874c9185a5a3439e212994411f98e411a35b49cb.
Include shared/biomizz.hpp; namespace GLONASS::BIOMIZZ.
Header-only, STD-free, no new arithmetic implementation: reuses INFINITI_RATIONAL
through BIOMEASUREMENTS_P and canonical CONCERTO temporal records.
SIGMA sum, PI product, THETA versioned assumptions, PIGMA publishing residual,
exact mean/population and sample variance, experience ratio, credibility,
simplified reserve, interval-rate present value, opening-to-closing rollforward
and external ATTEST verifier. Existing P-value admission, narrative rubric,
precision-loss and alternating log selector exposed without duplication.
No square-root approximation, automatic statistical hypothesis inference,
fraud verdict, actuarial certification or calibrated logarithmic scale.
Cashflow rate is explicitly per interval; no annual rate inference.
Zero expected experience HOLD; n=1 sample variance absent.
Independent verifier is external; distinct source IDs do not prove independence.
Synthetic fixtures test exact rational results, negative reserve review,
ordered temporal valuation, 1125000 closure, signed residual and attestation.
No native execution. Existing consumers unchanged; future consumers include
biomizz.hpp where scope warrants, not forced into unrelated modules.
Research provenance: preceding ACTUARY 9:9:9 discussion and
docs/CONCERTO/BIOMEASUREMENTS_P_999.md; not a claim of standards compliance.
RELEASE HOLD.
