# CIVICS R01 / DEMOCRACY / FSPTI / SLEDS
SPDX-License-Identifier: 0BSD

RELEASE HOLD. Research checkpoint 2026-12-23T22:33:34+00:00 (UTC, source lookup clock, not test execution time). Starting observed PR 454 HEAD 31a208ab1c26243dfe8fe1def3384533436a2a8a. Existing DEMOCRACY.hpp blob b1ddc193b1de94c933666eb7b4b84c15efc46ecd retained. Separate from LOT41 custody and LOT42 authorization. No personal case records included.

## Model
The existing participation/accountability/rights predicate is a project-defined necessary checklist, not a sufficient definition of democracy or a country score. Extend it with scoped evidence states, nonzero source IDs and no assumption that a required condition is observed. Source IDs are caller-supplied, not authenticated. Reusing one source is not independent corroboration. A positive structural result is reviewability only.

Ballots distinguish affirmative, negative, abstention, explicit PASS, absence and unknown. Counts must conserve the eligible population; unknown blocks the result. Rule supplies quorum fraction, approval fraction, denominator and inclusive/strict boundary. This illustrative rule also requires at least one affirmative vote; no implied consent from abstention. Quorum is inclusive; no zero-denominator decision. Counts bounded to 1e9, 32-bit unsigned operands and 64-bit exact products. No claim of universal parliamentary procedure, identity uniqueness, secret ballot implementation or official election certification. No country or person rankings.

Edges separate command, delegation, reporting, financial, data exchange, consultation and legal exclusion. Exact direction, type and scope only; no implied authority or transitivity. Legislative vehicle, version and stage separate; enacted and implemented are distinct witnesses, not a mutable replacement. Historical records remain immutable. The model is a structural filter, not a legal decision engine or verified government graph.

Punishment categories: corporal, physical restraint/restriction, psychological, administrative, temporal. Categories may overlap and cannot grant authority or prove lawful treatment. No techniques or operational coercion modeled. UCMJ Art.55 prohibits specified corporal and cruel punishments; no exclusive military entitlement inferred. Mandela Rules are international minimum standards, not a claim of universal compliance.

## Initial evidence ledger (public sources; selected clauses, not exhaustive)
| ID | Source | Supported scope | Remaining limitation |
|---|---|---|---|
| CIV.01 | https://www.fda.gov/about-fda/domestic-mous/mou-225-85-8400 | III(A-B): food residue information sharing and referrals, USDA/FDA/EPA | current operational status and later agreements not reconciled; not a SNAP authority |
| CIV.02 | https://www.gao.gov/products/gao-05-213 | historical audit of food safety overlaps and agreement inventory | current full population unknown; retrieve appendix and implementation evidence |
| CIV.03 | https://uscode.house.gov/us/usc/119-154/t31/s1532/ | authorized appropriation transfers and continued purpose restrictions unless law provides otherwise | not a universal transfer route |
| CIV.04 | https://uscode.house.gov/us/usc/119-118/t31/s1535/ | agency orders under Economy Act conditions | actual agreement and payment receipts not supplied |
| CIV.05 | https://www.govinfo.gov/app/details/CRPT-117hrpt130/CRPT-117hrpt130-pt1 | 2021 Build Back Better committee report for H.R.5376 | report is not enacted text |
| CIV.06 | https://www.govinfo.gov/app/details/PLAW-117publ169 | H.R.5376 enacted 2022-08-16 as PL117-169 | provision-level changes and implementation not reconciled |
| CIV.07 | https://uscode.house.gov/us/usc/119-120/t7/s2014/ | SNAP statutory income rules including restrictions on optional state exclusions | later amendments and individual circumstances require review |
| CIV.08 | https://www.govinfo.gov/content/pkg/CFR-2026-title7-vol4/xhtml/CFR-2026-title7-vol4-part273.html | section 273.9 income and deductions | annual edition; check later updates and state guidance |
| CIV.09 | https://uscode.house.gov/us/usc/t10/s855/ | Article 55 punishment prohibition; safe custody exception for irons | jurisdiction/status and other law separate |
| CIV.10 | https://mandates.un.org/mandate/A/RES/70/175?subject=Prisoner+Treatment | Rules 41-43 review and prohibited punishment | minimum standards; empirical compliance not assessed |

No blanket VA disability or SSDI SNAP income exclusion established. No FDA command over EPA or USDA established by an MOU. Distinguish disability income-test exemption from income exclusion. No conclusion about any specific claimant. The ledger is descriptive and not ingested as authenticated facts by the executable. Source IDs in fixtures are synthetic, not CIV identifiers.

## FSPTI research queue (proposed)
CIVICS.01 structural democracy witness, exact votes, and scoped edges: implemented, not compiled.
CIVICS.02 FDA/EPA/USDA agreement inventory, predecessor/successor versions and annual reviews: partial leads.
CIVICS.03 HHS/SSA/VA/Treasury/DoD, PARIS/CMA/IEA and interagency financial agreements: discovery pending for this checkpoint.
CIVICS.04 SLEDS: reconciliation vehicle inventory, introduced/reported/passed/enacted versions and implementation journals: initial H.R.5376 lineage only.
CIVICS.05 federal and California eligibility law, waivers and county implementation, distinguishing authorization from actual payments: open.
CIVICS.06 rights and punishment evidence, historical artifact provenance and modern safeguards: selected legal sources only.
CIVICS.07 independent claim-level source review, evidence schema, contradiction/supersession and audit coverage: open.

Each agreement traverses discovery, custody, authority, implementation, reconciliation and qualification. Preserve executed text, parties, scope, effective/expiration dates, amendments, fiscal authority, actual reports and missing evidence. No unsupported edge becomes command; no absence proves nonexistence. FASTPI remains the separate mathematical operator 3-3 sin(theta); anena and its existing project implementation are untouched. FSPTI and SLEDS are project research terminology, not official labels.

## Qualification
Native MSVC C++20, no standard library headers, std::, POSIX or network dependency in new C++ source. No external code copied. Original tests and release gates retained. Static assertions and runtime fixtures are synthetic; no compiler or CTest receipt obtained. Full build, independent vote oracle, cross-source verification and integration review remain pending. No LOT42 authorization or release promotion.

## UN General Assembly profile (2026-12-23, supersedes generic voting UI only)
Prior generalized ballot implementation and fixtures remain historical/available; default educational recorded vote profile is DEMOCRACY_UN_GA_R01.hpp. Each member has one vote, YES/NO/ABSTAIN with NON-VOTING retained as record metadata. Article 18 and Rules 83/85/86 use affirmative plus negative votes only. Ordinary majority YES > NO; important questions 3*YES >= 2*(YES+NO). Rule 67 decision quorum is majority attendance; recorded voters plus abstainers establish a lower bound, not full attendance. If insufficient, return quorum_unverified instead of inventing absence. Rule 95 non-election ties require a second vote at a subsequent meeting within 48 hours with agenda notice; second tie rejects. Caller must verify procedural prerequisites. No Security Council veto, elections, consensus or voting-rights adjudication in this profile.

Sources: https://www.un.org/en/about-us/un-charter/chapter-4 and https://www.un.org/en/ga/about/ropga/plenary.shtml .
Real recorded example: 81st General Assembly, 53rd plenary, 2026-12-16, draft 14 (A/C.3/81/L.2 as amended), combating glorification of Nazism and neo-Nazism and related intolerance. Whole text 123 yes, 52 no, 8 abstain, 10 non-voting, 193 membership. Separate operative paragraph 4: 65 yes, 46 no, 51 abstain; non-voting 31 inferred by subtraction. Both adopted according to chair's announcement. Sources: https://digitallibrary.un.org/record/4136237 and https://transcripts.un.org/en/ga/81/53 . A vote against a specific resolution does not establish support for Nazism. US explanation of its committee vote: https://usun.usmission.gov/explanation-of-vote-for-unga-81-3c-resolution-combating-the-glorification-of-nazism/ (2026-11-10).
Starting HEAD d71d447b3656f8cbf3f179ec9900130f6506c97d. New header included by existing CIVICS_R01.cpp target; analytical static assertions only, native compilation/CTest NOT_TESTED. No release or LOT42 gate changes.
