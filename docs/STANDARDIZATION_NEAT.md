<!-- SPDX-License-Identifier: 0BSD -->
# STANDARDIZATION / NEAT

EXPLORATORY / METHOD, 2026-12-05. Purpose: review the evidential basis of
project knowledge before human-impact statistics. User requested all topics.
No preexisting source, attribution, experimental record or canon is deleted
or rewritten. A hypothesis is not a finding, and failure never becomes policy.

## Methodological topology
Four role lanes for each topic: original research or primary source,
encyclopedia/reference, applied technical source I and II. Strict requested
pattern (original research, Wikipedia, two blogs) is a separately recorded
property, never a substitute for relevance, rigor, or independence. Source
types and dependencies must be accurate. Google Scholar is an index, not
a primary source; use the original work. Standards and mathematical proofs
may be more appropriate than blogs. A qualitative synthesis is not a
statistical meta-analysis. Search queries, dates, inclusion and exclusion
reasons, full text status, claim locators, funding and common datasets must
be recorded before qualification. No four-source voting.

New methodological references (web abstracts/excerpts inspected):
- [Page et al., PRISMA 2020](https://www.bmj.com/content/372/bmj.n71):
  transparent reporting of review methods, selection and results.
- [Cochrane Handbook ch.7](https://www.cochrane.org/authors/handbooks-and-manuals/handbook/current/chapter-07):
  bias and conflicts of interest.
- [ASA p-value statement](https://doi.org/10.1080/00031305.2016.1154108):
  no single significance threshold establishes a conclusion.
- [NIST/SEMATECH Measurement Process Characterization](https://www.nist.gov/publications/nistsematech-engineering-statistics-handbook-chapter-2-measurement-process):
  repeatability, reproducibility and uncertainty.
Specific selection/inference topology:
- [Gelman and Carlin 2014](https://doi.org/10.1177/1745691614551642):
  sign and magnitude errors under noisy estimates.
- [Wikipedia Selection bias](https://en.wikipedia.org/wiki/Selection_bias):
  conditioning and selection can distort associations.
- [Statistics by Jim, Sampling bias](https://statisticsbyjim.com/basics/sampling-bias/):
  sample representativeness.
- [Uncommon Ground, Inference from noisy data with small samples](https://darwin.eeb.uconn.edu/uncommon-ground/blog/2016/08/31/inference-from-noisy-data-with-small-samples/):
  explains sign/magnitude error research; dependent commentary, not independent trial.
These are complementary sources about different bias mechanisms, not pooled
effects or a completed systematic review. Direct Scholar verification not done.

## Frozen inventory and custody
Source revision b4938088f160f24b33699137d2102589072332d4, recursive Git tree
non-truncated: 1217 entries, 1147 blobs, 70 tree entries. 1111 files outside
Archive, 36 archived. 266 Markdown files and 321 C/C++ headers outside
Archive are topic-discovery candidates, not distinct topic counts.
NEAT_SOURCE_INVENTORY.tsv has every blob path and blob SHA, with four empty
research dispositions explicitly UNASSESSED. Percent escapes apply to path
percent signs and TSV control characters only. Archive and Retired excluded
from default review, not deleted. The baseline excludes additions of this
review itself; later revisions require a fresh inventory and diff.
No document is marked screened solely because its path was enumerated.
No complete semantic claim inventory or exhaustive topic-level research
has been performed. The repository gate begins HOLD. Priority topic map
records initial inspection only, not independent validation.

## Claim-level NEAT contract
Preserve the exact original claim, topic/revision/protocol IDs and a source
locator. Assign claim kind: definition, mathematical, observation,
association, causal, forecast, analogy, normative or UNKNOWN.
Record actual source type, shared origin family, supporting/limiting/
contradicting finding, inspection and external assessment. Shared dataset
or citation ancestry must not count as independent studies.
Assess selection, measurement, confounding, missingness, publication,
dependence, temporal drift, model specification, with explicit evidence
IDs; also scope, units, uncertainty, reproducibility, counterevidence,
inference design and external validity. For population claims require
population, sampling frame, denominator and time-window definitions.
For human-impact claims require privacy and harm review, including
subgroup comparability, disclosure control, consent/ lawful basis as
appropriate, accessibility, and rights. No protected identity determines
individual guilt, worth, agency, entitlement, or fate. Aggregates do not
describe every individual. Never use a synthetic example as prevalence.
Unknown is not zero. Contradiction stays visible. Non-applicable requires
a rationale record; empirical bias checks may not be skipped. Analogy
and normative choices remain exploratory for empirical purposes.
REVIEWABLE is a structural check of supplied metadata, not a proof of
truth, causal identification, genuine reviewer independence or approval.
The code does not authenticate IDs or classify whether a claim concerns
people. Reviewers must independently inspect those facts. No automatic
individual decisions or policy authorization. Report denominators and
effect estimates with appropriate uncertainty; predefine comparisons,
test robustness to exclusion choices, missingness and alternative models.

Example: known eligible population 100, 20 positive, 60 negative,
20 missing. Exact worst-case prevalence range [20/100,40/100], not a
confidence interval and not an estimated missingness mechanism. No
arbitrary correction to make the data fit a target. REDUX retains exact
fractions. For unenumerated populations these bounds are not applicable.

## Coverage
STANDARDIZATION::REVIEW gates coverage metadata, not publication.
NEAT::REVIEW gates claims. Even an all-reviewable inventory never grants
release or human-impact decision authority. Any change to method or
source creates a new revision and comparison receipt.
No native MSVC/CTest execution performed. No statistical population
dataset was acquired or analyzed. Original 0BSD code; external references
are not relicensed. Attribution reconciliation and independent review pending.
