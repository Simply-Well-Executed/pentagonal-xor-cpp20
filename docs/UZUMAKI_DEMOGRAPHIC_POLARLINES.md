# UZUMAKI demographic overlay / POLARLINES
SPDX-License-Identifier: 0BSD

EXPLORATORY / HOLD. Additive typed observation sidecar, not a change to the frozen 99-field registry. No individual profiling, ranking, political attribution, or inference of trafficking from identity. Equal dignity invariant.

## Five independent attributes
RACE: source-defined self-reported race and ethnicity, preserve multiple responses and category vintage.
RELIGION: self-reported affiliation and practice.
CREED: explicitly reported convictions or survey responses, not inferred from religion.
CULTURE: specific language, practices or reported values, not a single ethnic score.
IMMIGRATION: separately record nativity, citizenship, migration history; legal status unknown unless explicitly measured. Foreign-born is not synonymous with noncitizen.

## Observed aggregate inputs
Source A: Pew Religious Landscape Study, US adults, https://www.pewresearch.org/2025/02/26/religious-landscape-study-religious-identity/ and https://www.pewresearch.org/religion/2025/02/26/religious-landscape-study-executive-summary/
Year | Christian percent | Unaffiliated percent
2007 | 78 | 16
2014 | 71 | 23
2023-24 | 62 | 29
Rounded survey estimates; other categories not shown. Preserve original survey weights and uncertainty when importing full tables.

Source B: Census QuickFacts US, 2020-2024 estimates, https://www.census.gov/quickfacts/fact/csv/MD%2CNE/POP645224
Foreign-born residents 14.1 percent (all residents).
Language other than English spoken at home 22.3 percent (age 5+).
Different denominators; no joint distribution inferred.

Source C: ACS 2023 1-year table B05001 nativity/citizenship, https://data.census.gov/table/ACSDT1Y2023.B05001
Race/ethnicity tables B02001 and B03002, https://api.census.gov/data/2023/acs/acs1/groups.html
Numeric race breakdown pending fixed-vintage extraction and MOE; no synthetic values.
Source D: World Values Survey wave 7, 2017-2022, https://www.worldvaluessurvey.org/WVSContents.jsp?CMSID=Documentation and questionnaire https://www.worldvaluessurvey.org/WVSContents.jsp?CMSID=QuestDevelopment
Creed and culture item-level estimates pending import; no proxy from affiliation.
Source E: party research candidates https://www.v-dem.net/data/v-party-dataset/ and https://www.chesdata.eu/ ; party positions not individual attributes.

## Graph contract
Observation key: source/version, geography, period, population denominator, question/category, estimate, unit, uncertainty, weighting, missingness. Link aggregates only on explicitly comparable keys. Marginal percentages cannot determine joint distributions. No ecological inference of individual ideology; no racial/religious hierarchy. Compare documented policy and outcomes separately from identity. Suppress disclosive small cells. No operational targeting or eligibility decisions.
POLARLINES candidate axes: allocation, centralization, regulation, cultural continuity/change, international integration, secular/religious governance, representation, redistribution, institutional reform. Not calibrated scores.
Sociology candidate mechanisms: stratification, exclusion, mobility, structural barriers, coercion, debt bondage, trafficking; measure actual conditions independently of identity.
## BARDICHE validation plan
Compare original Fibonacci layout against rotated and shuffled layouts; layout-induced clusters are null baseline. For actual matched aggregates, preregister outcome and comparison, use survey weights, missingness, multiple-comparison controls, confounder sensitivity, held-out validation and independent replication. Keep uncertainty and time/geographic granularity. No clustering or causal tests executed. Current inputs establish marginal descriptive differences only, not political polarization causes. Native MSVC NOT_TESTED; no changes to code or prior source ledger. 
