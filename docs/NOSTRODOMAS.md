<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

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
