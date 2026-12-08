# GLONASS SILVERTHREAD 08 -> 07 -> 02: additive ERRATA
SPDX-License-Identifier: 0BSD

Baseline: 6e06467f72b2755fd27b63cefd87a787d4798e45.
Preserve E01-E22, original headers and source history.
08 revision 02: cc750b9fb7a70f83313ec0a3e01f3fc8273ecf57.
02 commencement: 6d0524fbf33aaed52d0a1c8bbf2ddfbc6065533e.

E23: Gate 08 metadata and gate 07 numerical rows previously had no explicit
join. Add serial one-to-one datum/source ID join and versioned source registry.
E24: Matching IDs do not bind a numerical value to cases/denominator.
Revision 02 is a structural join only; rational value derivation, units,
scale, risk window, endpoint and uncertainty must be independently verified.
E25: Duplicate source registry IDs and stale source revisions must HOLD.
E26: Duplicate source/cohort/protocol tuples now HOLD conservatively;
distinct eligible strata require explicit coordinates before relaxing this rule.
E27: Distinct lineage IDs are not evidence of independent populations;
cross-source overlap and shared upstream provenance remain unresolved.
E28: Partial audit counts on rejected inputs must not be reported as
qualified sample sizes. No pooled unique-person denominator is inferred.
E29: Gate 07 sorted coordinates retain original records but outlier flags
index sorted rows. A renderer must join by datum ID, not array position.
E30: Gate 02 five-point witnesses recompute from original bounded input.
A Boolean bond is arithmetic consistency, not authenticated source custody.
E31: Gate 02 arithmetic witness uses existing common REPORT validity;
individual failing expressions are not independently diagnosed by this
revision. Preserve HOLD and add isolated diagnostic witnesses later.
E32: Native compilation and actual fixture execution remain NOT_TESTED;
no test result inferred from a commit or static_assert.

## Disposition
08 revision 02 committed candidate: source registry + structural join.
02 commenced: five-point DORSEL, FUSION BOND, negative fixtures.
No clinical data, real network driver, physical airgap, DMA, or hardware
buffer integration claimed. GOLDENFOLD/TXRING and COREAO custody remain
separate pending integration work. No change to original protocols or main.
Release HOLD pending native MSVC, rights review, independent clinical
verification, rational LONGA, population overlap, R-prime and renderer.
