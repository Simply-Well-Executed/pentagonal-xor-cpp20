# GLONASS JEMERALD scientific evidence admission R01
SPDX-License-Identifier: 0BSD (original methodology).
EXPLORATORY; native MSVC NOT_TESTED; naming HOLD; RELEASE HOLD.
PR #444; parent f52463febff704c56ffc2c177bc8d67801854621; candidate db0c304b749e029aa642e83e01e303063f647f85; shared/GLONASS_DISCIPLINE_EVIDENCE_R01.hpp blob f86da5011d2034991d02840871572c1434c81684.
Source: registry shared/GLONASS_DISCIPLINE_REGISTRY_R01.hpp blob 003a7170d1ca4f8579ad10a77649e8de37be65dd; docs/GLONASS_COMMON_SCIENCE_FOLD_R01.md blob 5b4ecdb04e1e222aec809e7a0fc0db98a28162db; docs/GLONASS_JEMERALD_PERFECT_PRIME_MARADIEAN_R01.md blob 5488de4c3445d379d80d5a0ea7623450cbab394b. Preserve all.

## Nine facets (cells 0..8)
| ID | Facet | Evidence required where applicable |
|---|---|---|
| J01 | DATUM | Source observation, formal statement or category and immutable original record |
| J02 | COORDINATE | Unit/definition, coordinate or experiment context, explicit nonnumerical context when appropriate |
| J03 | IDENTITY | Record identity, original order, parent, family, source and symbolic slot |
| J04 | DIFFERENCE | Comparable numerical observations, ordered pair identity and exact subtraction |
| J05 | VARIANCE | GOLD/DORSEL exact dispersion, population/sample convention and reconciliation |
| J06 | QUANTILE | Frozen quantile and whisker method, raw observations retained |
| J07 | OUTLIER | Numeric fence rule, all flagged observations retained; no automatic error inference |
| J08 | PROVENANCE | Source and definition revisions, transformation receipts, rights and declared redaction |
| J09 | UNCERTAINTY | Missingness, assumptions, limitations, counterexamples and uncertainty scope |

J01,J02,J03,J08,J09 required for all records. J04-J07 numeric only in this candidate; formal and categorical records require explicit exclusion reasons and reviewer reference. Quantitative does not automatically imply multiple comparable observations: exclusions allowed only through explicit external scope policy. Non-numeric counterexamples and anomalies belong to applicable battery gates and uncertainty; never invent numeric values. Facets are independent evidence roles, not independent datasets or physical dimensions.

## Three nine-gate batteries (cells 9..35)
| Gate | A FORMAL | B EMPIRICAL | C APPLICATION |
|---|---|---|---|
| 01 | Axioms and assumptions | Observation source | Requirements and intended use |
| 02 | Definitions and units | Sampling frame | Constraints and boundaries |
| 03 | Logical consistency | Instrumentation/calibration | Design traceability |
| 04 | Operator semantics | Experiment protocol | Implementation revision |
| 05 | Arithmetic integrity | Measurement comparability | Verification results |
| 06 | Geometry/model structure | Distribution/missingness | Integration interfaces |
| 07 | Invariants/counterexamples | Counterevidence/bias | Failure analysis |
| 08 | Proof or derivation | Replication/independence | Qualification scope |
| 09 | Formal provenance | Uncertainty and limitations | Safety, rights and release limits |

All 27 gate cells present for every record, including roots. No claim that 27 references constitute independent studies. Gate applicability is scope-specific, not prescribed by discipline family. An explicit externally reviewed policy is required; exclusion is not a pass. Policy authorship, scope adequacy and mandatory domain-specific checks require external scientific review. This candidate does not enforce mandatory applicability of any individual battery gate; a policy excluding all battery gates could still be metadata-reviewable, never scientifically qualified. Contradictory evidence is retained even for excluded cells.

## State and admission contract
MISSING: no evidence, reviewer or reason reference; unresolved. VERIFIED: applicable, evidence and review references present; asserts only caller-supplied assessment. CONTRADICTED: evidence, review and reason references required; blocks. NOT_APPLICABLE: policy excludes cell, explicit matching rationale and review required; separate count. Invalid state/ref combinations reject. Record must exactly match external registry node (including source, unit, definition, family, parent, slot); protocol and scope must match expected policy. All active records in registry order must be covered; missing whole records or invalid registry return INVALID without replacing previous ledger. For structurally valid batch, publish diagnostic ledger even if record-level invalid or contradicted. Precedence INVALID > CONTRADICTED > HOLD > REVIEWABLE. REVIEWABLE means reference metadata reconciled only, not scientific truth, approval, independent authentication, native testing or release. A nonempty reference does not prove the underlying source or review exists. Default state MISSING, never VERIFIED. No automatic mutation or admission of scientific facts. Full source dereference, authentication, policy trust, gate-specific evidence semantics, independence, conflicts, observation/counterevidence custody and access control remain external. Earlier PRECISION12 and SEGMOID geometry remain unchanged; no glyph arithmetic. This adapter binds node metadata, not a new geometric transformation or direct symbolic route execution.

## Coverage and fixtures
36 cells per record (9+27); at existing 252-record capacity, 2268 facet cells + 6804 battery cells = 9072 logical cells. Counts are capacity, not completed validations. Callable synthetic fixture covers formal, quantitative and categorical nodes, all missing HOLD, fully populated metadata REVIEWABLE, contradictory evidence, forbidden exclusion, modified unit identity and incomplete batch preserving prior ledger. Synthetic evidence/reviewer IDs do not represent actual studies. Native suite not executed. Full 21-family per-kind exhaustive fixtures and 9999999999999998 iteration target not executed. No CMake registration, workflow dispatch, merge, clinical data collection or release. No source protocol modified. Failure never becomes policy. Chosen, never assumed.
