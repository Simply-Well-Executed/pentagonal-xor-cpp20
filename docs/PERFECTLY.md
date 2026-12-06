# PERFECTLY / testimony-resolution model

**Status: EXPLORATORY / LAB / RELEASE=HOLD**

PERFECTLY is intentionally an impossible endpoint. It does not implement a lie detector and it never returns a “perfect liar” verdict.

## Source custody

The motivating source is the 253-page transcript released by the U.S. House Committee on Foreign Affairs and House Select Committee on the CCP of Jensen Huang's December 1, 2026 sworn transcribed interview. This is distinct from his December 3 Senate Banking Committee hearing.

The House chairmen's release reports 138 uses of “I do not recall” and 122 uses of “I don't know,” for 260 source-attributed knowledge-gap responses. Those counts are preserved as attributed metadata rather than silently represented as an independent recount.

Examples visible in the transcript include repeated non-recall/non-knowledge answers about Megaspeed, customer screening, national-security matters, and other subjects. The transcript also contains direct, qualified, explanatory and delegated answers. Therefore a binary liar/not-liar reduction would discard evidence.

## Model

Each frozen answer can be classified descriptively as direct, qualified, do-not-recall, do-not-know, delegated, objection/interruption, nonverbal, or unresolved.

PERFECTLY derives:
- resolved versus unresolved propositions;
- knowledge-gap response count;
- answers longer than their triggering questions;
- later corrections;
- provenance completeness;
- unresolved answer volume.

It deliberately derives **no deception score**. Long answers do not establish lying. “I don't know” and “I don't recall” do not establish lying. A committee member's accusation does not establish lying. Conversely, this model does not certify truthfulness either.

The invariant is:

`PERFECTLY(...).perfect == false`

and

`PERFECTLY(...).deception_proven == false`

unless a future, separately specified evidentiary protocol supplies a genuinely independent contradiction test. Such a protocol must be added under a new experiment ID rather than mutating this frozen interpretation.

## Governance

Questioning is evidence collection, not a truth oracle. Witness role, company title, ownership, answer length and political office do not substitute for evidence. Source record remains authoritative over derived counters.

No native MSVC/CTest execution is claimed.
