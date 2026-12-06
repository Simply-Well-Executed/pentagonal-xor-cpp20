<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# GLONASS-073 longitudinal research registry L01–L09

Baseline: e2f35a94bb47a4811d28767020edf3b74456a3d0. EXPLORATORY; RELEASE=HOLD; native NOT_TESTED. This supplements [B01–B09](GLONASS_073_DIAERY_PROVENANCE.md); no prior record is overwritten. The following pointers and topic summaries preserve the prior conversation's research registry; source-level re-verification and exact extraction locators remain pending.

| ID | Publication pointer | Reported research scope |
|---|---|---|
| L01 | https://pubmed.ncbi.nlm.nih.gov/33682186/ | Repeated pelvic floor ultrasound around pregnancy |
| L02 | https://pubmed.ncbi.nlm.nih.gov/32737534/ | Pregnancy and postpartum MRI measurements |
| L03 | https://pubmed.ncbi.nlm.nih.gov/36811173/ | Longitudinal pelvic organ support imaging |
| L04 | https://pubmed.ncbi.nlm.nih.gov/35869635/ | Three-dimensional levator ani morphology |
| L05 | https://pubmed.ncbi.nlm.nih.gov/28412846/ | Repeated levator hiatus measurements |
| L06 | https://pubmed.ncbi.nlm.nih.gov/19900822/ | Passive mechanical properties |
| L07 | https://pubmed.ncbi.nlm.nih.gov/29635776/ | Dynamometer reliability |
| L08 | https://pubmed.ncbi.nlm.nih.gov/37761369/ | Shear-wave elastography reliability |
| L09 | https://pmc.ncbi.nlm.nih.gov/articles/PMC13112665/ | Menstrual-cycle excitation and force |

Pregnancy remodeling, within-session dynamic movement, between-session reliability and menstrual-cycle observations are different evidence domains. No equivalence or independent cohort membership is assumed. Prior chat reported ICC values 0.906, 0.77 and 0.687 and standard errors 0.24–0.67 N and 0.03–0.10 N/mm; these are retained as unverified extraction candidates only, not admitted constants. Exact table locator, instrument, cohort, uncertainty definition and independent review are required before use. ICC is not an absolute measurement error.

## DIAERY uncertainty contract

See [header](../../diaery/glonass_073_longitudinal.hpp). A bounded exact rational interval comparison is provided for matched scalar observations, with separate uncertainty bounds and no distributional assumption. Inputs use one common denominator and one unit; no rounding, conversion, inference of stiffness from displacement, or automatic qualification. Disjoint intervals indicate separation under supplied bounds only, not clinical significance. Registration error is a distinct bound, only applicable when appropriate to the measured quantity; unknown is not zero. No subject data are included. The 23-day OVULATIONMAXIS interval is symbolic; the earlier 23 Hz hypothesis is superseded, retained in prior history, and not converted between physical dimensions.

## Qualification and continuity

Synthetic compile-time fixtures cover overlap, separation, invalid bounds and mismatched identities; native execution NOT_TESTED. Independent clinical validation and accessibility qualification HOLD. Preserve four named PENTAPI actions, explicit activation, automatic ROOT return after actual terminal completion, and retained audit. No UI or hardware changes in this revision. PDF, printer, scanner, sprayer inspection and fire investigation evidence custody remain unchanged. No new dependencies or workflows. External publications are references only, not imported or relicensed components.
