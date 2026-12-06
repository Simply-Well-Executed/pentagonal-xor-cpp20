<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# NOSTRODOMAS: time conservation

EXPLORATORY; native NOT_TESTED; release HOLD.

[Canonical implementation](../shared/NOSTRODOMAS.hpp) defines discretionary time as T-W-N-A-C, where T is a declared time budget, W compulsory paid work, N necessities, A unpaid administrative survival labor, and C necessary caregiving. Inputs must be nonoverlapping, expressed in one time unit and cover all compulsory activities. Aggregate values alone cannot prove nonoverlap or completeness. A zero time budget or excessive obligations is invalid; zero discretionary time is valid. Invalid results must not be interpreted as measured zero leisure.

Four ordered obligation coordinates traverse the ordinary EQUILIBIRIUM policy (1D through 4D); each valid prefix retains exact compulsory and remaining time. Subtraction is checked before execution, so no unsigned wrap or sum overflow occurs. Earlier valid prefixes remain diagnostic on a later failure. Freedom is the unreduced exact ratio of discretionary time to total time. This is a time-budget conservation model, not a physical geometry or weighted residual claim.

POVERTY returns a separate exact income/reference ratio using caller-supplied values. Both must share currency, period and income definition. Zero reference is invalid; zero income is valid. No government thresholds, eligibility calculations, personal information, medical predictions or wealth inference are embedded. No paid employment does not imply discretionary time. Disability does not imply laziness; income does not establish wealth. Caregiving and administrative survival can be labor. The name LUXURY denotes discretionary time only, not a moral or socioeconomic verdict.

## Synthetic regression fixtures

| ID | Invariant |
|---|---|
| N01 | Exact time conservation including unpaid obligations |
| N02 | Equal time budgets despite substitution of paid with unpaid work |
| N03 | Zero obligations yields full discretionary time |
| N04 | Fully allocated time yields valid zero discretionary time |
| N05 | Excess obligations rejected with earlier prefixes retained |
| N06 | Zero total time rejected |
| N07 | Maximum unsigned value and overflow rejection |
| N08 | Exact poverty ratio, zero income and invalid denominator |
| N09 | All four prefix witnesses and independent semantic safeguards |

Nine constexpr fixtures and static assertions, not native-executed. No new dependencies or workflows. No private case records included. All fixture values are synthetic. Existing repository license notice is reproduced as required.

## Separate source review

Baseline e58c697708fa185bd15a7686a0b7df3d9c7b4d28; reviewed header blob 1b93c42b3371a8df1da426a661a1a7b3495098b1. All nine fixture expectations independently recomputed. A separate arbitrary-precision integer reference calculation compared cumulative addition against a transcription of the checked subtraction algorithm for all 13^5 combinations of total and four obligations in 0..12, plus ten boundary/fixture cases. 371303 comparisons, zero discrepancies. This is an external mathematical simulation, not execution of the C++ translation unit. No native compiler qualification inferred.

| Fixture | Review result |
|---|---|
| N01 | 20 compulsory, 4 remaining, exact 4/24 |
| N02 | Both 22 compulsory, 2 remaining |
| N03 | 24 remaining |
| N04 | Valid zero remaining |
| N05 | Valid cumulative prefixes 9,17,24; fourth rejected |
| N06 | Zero budget invalid |
| N07 | Maximum 64-bit unsigned budget conserved; excess rejected |
| N08 | 300/100 and 0/100 valid; zero denominator invalid |
| N09 | Prefix compulsory 2,5,9,14; remaining 18,15,11,6; semantic flags consistent |

No arithmetic defect found. Source unchanged. The four obligation coordinates are accounting categories, not physical dimensions. The model does not authenticate inputs, detect overlapping intervals, or distinguish unreported obligations from zero. Callers must qualify completeness and nonoverlap before interpreting LUXURY. The poverty ratio is not a benefit decision. Privacy review found only synthetic case inputs and existing mandatory repository license notice; no private case records. No independent human certification, native MSVC compilation or runtime test performed. Release HOLD.
