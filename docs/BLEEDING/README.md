<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# BLEEDING R01 — Universal Bleed program plan

**Scheduling superseded by [BLEEDING R02 active rebatch](REBATCH-R02/PLAN.md).** R01 lot IDs below are retained as historical information; their requirements and original evidence remain binding through the [R02 gate crosswalk](REBATCH-R02/GATES.tsv). R01 text below is retained as its original planning baseline, not current scheduling or acceptance. Release HOLD.

**Draft for design review. Release HOLD.** Three projects share an exact identity check. Each has a separate implementation station and validation station. Six batches contain 36 planned lots. No lot has received independent acceptance.

The question for a consumer is simple. Did the caller request the 32-bit build, the 64-bit build, or an account of both builds without choosing one? A request for the pair must survive a round trip without quietly becoming a preference for either member.

| Request | Project and meaning | Implementation | Validation | Deliverable on a valid request |
| --- | --- | --- | --- | --- |
| `0` | [P0, PE32](PE32.md) | P0-I | P0-V | One Win32 x86 identity with its original evidence |
| `1` | [P1, PE32+](PE32_PLUS.md) | P1-I | P1-V | One AMD64 identity with its original evidence |
| Explicit null operand | [PN, PE64](PE64.md) | PN-I | PN-V | Proposed ordered pair, no preferred member and no launch |

The three names and their association with the operands are the brief. **The behavior of PE64 is a proposal for review.** In this program PE64 names a project-local null-operand case. Windows defines PE32 and PE32+ image formats. The proposed pair records two separately built artifacts. It introduces no Machine assignment, third Magic number, executable translation, combined Windows image or fallback on a missing operand.

## What is in this contribution

1. [The contract](CONTRACT.md) defines input presence, numeric limits, error precedence, exact comparisons, read-only outputs and recovery of the two source identities.
2. Each project chapter describes its consumer, six implementation lots, six corresponding validation lots, expected outputs and stopping conditions. The [lot register](LOTS.tsv) fixes the dependency edges, station assignments, required evidence and initial state.
3. [The test vectors](VECTORS.tsv) give literal expected results for positive, negative and incomplete requests. [Qualification](QUALIFICATION.md) specifies how to replay them, test the larger domains, review executable metadata and preserve failures.
4. [The review record](REVIEW.md) identifies the source baseline, assumptions, existing exceptions, decisions still needed and how reviewers can reproduce the planning checks.

This change adds a program plan, data fixtures and attribution records. Production implementation, native qualification, binary packaging and release are future work. The owner of each role is unassigned until a person accepts it. No compiler, dependency, workflow, runtime entry point, platform setting, product API or frozen source changes in this contribution.

## Six batches and the handoffs between them

Each batch contains one lot per station. Read each cell as implementation followed by independent validation. A lot ID has a single meaning across the six stations.

| Batch | P0-I / P0-V | P1-I / P1-V | PN-I / PN-V | Evidence needed to finish the batch |
| --- | --- | --- | --- | --- |
| B01, define | L01 / L02 | L03 / L04 | L05 / L06 | Reviewed operand meanings, explicit exclusions and independent examples |
| B02, represent | L07 / L08 | L09 / L10 | L11 / L12 | Checked field widths, canonical slot shapes, typed absence and independent decoding |
| B03, compare | L13 / L14 | L15 / L16 | L17 / L18 | Exact pair matching, wildcard counterexamples and the reversible null projection |
| B04, integrate | L19 / L20 | L21 / L22 | L23 / L24 | Evidence bound to the frozen TARGETTING behavior, with no cross-build substitution |
| B05, qualify | L25 / L26 | L27 / L28 | L29 / L30 | Separate native receipts, matched cohorts, measured resource use and interruption tests |
| B06, decide | L31 / L32 | L33 / L34 | L35 / L36 | Independent dispositions for all three projects and a separate release decision |

### Scheduling rules

- Start L01 and L03 independently. Use their written boundaries to draft L05. Give validators the frozen request set before they inspect implementation output. Evaluation waits for the listed dependencies. Preparing an oracle may start earlier.
- For each project, a validation lot examines the corresponding implementation lot. The next implementation lot consumes the accepted preceding validation evidence. PN consumes the applicable P0 and P1 outputs and both validations. A failed P1 case need not stop independent P0 work. It does stop the dependent pair decision.
- A batch closes when all six dispositions and evidence references reconcile. Batch numbers group work for review. The explicit dependencies in the register govern readiness. Parallel scheduling grants no implicit approvals.
- The full three-project candidate ends at L36. An individually validated build can be reviewed on its own merits. A change to a one-platform release scope needs a separately recorded decision. Never collapse a missing project into a successful pair.
- The 36 lots belong only to BLEEDING R01. They do not extend the historical TRENDING, FLOMOTION or wider program denominators. A run, vector, compiler mode or repeat attempt adds evidence to a lot without creating a new lot.

### Separation of evidence by batch

B01–B03 fix the meaning, data representation and comparison tests. B04 validates the integration contract against the frozen control cases at the field level. Its station handoffs can use controlled input records with explicit fixture provenance. B05 replays those expectations against actual native output from each build. B04 acceptance cannot be cited as a native execution receipt. B06 binds the resulting evidence to the proposed scope and records a decision.

### Who does what

| Responsibility | Receives | Produces | Boundary |
| --- | --- | --- | --- |
| Implementation station | Approved case contract and prerequisite receipts | Proposed source change, scope limits, worked example, failure path and reproducible input | Cannot self-approve |
| Validation station | Frozen candidate, independently prepared expectations and controlled inputs | Observations, counterexamples, resource and build evidence, explicit recommendation | Cannot rewrite a candidate or relax a threshold to pass it |
| Integration reviewer | Both named build identities, cohort records and the null contract | Review of pair ordering, separation and unresolved dependencies | May withhold acceptance |
| Authorized maintainer | Independent findings, rights, accessibility, safety and change record | Dated decision bound to the reviewed revision and scope | Separate authority for merge, distribution and release |

### State and stop rules

The initial register is an immutable planning baseline. Record progress in append-only receipts keyed by revision, lot and attempt. Interpret `PLANNED`, `READY`, `IN_PROGRESS`, `IN_REVIEW` and `ACCEPTED` as work states. Record the test verdict separately as `PASS`, `FAIL`, `NOT_TESTED` or justified `NOT_APPLICABLE`. An unresolved prerequisite imposes HOLD on dependent decisions. A correct rejection of a bad fixture counts only for its negative test.

Keep every failed receipt. If a fixture, policy, source, compiler setting or expected outcome changes after freeze, assign a new run ID, describe the change and repeat affected successors. A corrected report points to the old report. The original witness survives. Counts come from lossless source records and cannot override them.

## First review

1. Confirm that the two native profiles are deliberately narrower than the full set of PE architectures.
2. Review the proposal that explicit null preserves both records without choosing either. Until that review, PN remains exploratory. Neither a blank input nor a numeric zero can invoke it.
3. Assign independent preparers and reviewers for L01–L06. Freeze the literal examples and record any disagreement before qualification.
4. Approve an offline tool and memory plan before native work. Preserve the original TR.02 lock, R12 ledger, PRECISE R13 and scalar V03 profiles.

A reviewer can stop after any chapter. The links below return to the index and repository.

## Navigation

- [Repository home](../../README.md)
- [BLEEDING program index](README.md)
- [Previous chapter, Source and review record](REVIEW.md)
- [Next chapter, Operand and evidence contract](CONTRACT.md)
