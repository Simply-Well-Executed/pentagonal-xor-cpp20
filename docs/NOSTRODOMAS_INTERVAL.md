<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# NOSTRODOMAS INTERVAL

EXPLORATORY; native NOT_TESTED; release HOLD. Parent aggregate model unchanged. [Interval implementation](../shared/NOSTRODOMAS_INTERVAL.hpp).

Half-open integer intervals [begin,end) on a common declared time window and unit. Union counts elapsed compulsory time once. Overlap is elapsed time with at least two active records, not excess summed durations or necessarily distinct categories. Each of four category prefixes retains union bounds under EQUILIBIRIUM ordinary admission. Capacity 32; no allocation. At most 65 nonempty sweep segments. All accumulated measures bounded by total time, including maximum unsigned boundary.

Complete coverage with no records confirms zero for that category. Unknown or partial coverage does not. For observed union U and budget T, incomplete coverage gives compulsory bounds [U,T] and discretionary bounds [0,T-U]. Complete coverage collapses bounds. Bounds depend on truthful, complete input declarations; not authenticated or inferred from records. Duplicate source receipts reject across the whole day; source means unique record receipt, not provider identity. Distinct receipts can still refer to the same real obligation; overlap counts records, not verified independent tasks. Reject invalid category/coverage, zero receipt, reversed/empty/out-of-window interval, zero budget and capacity overflow. No clipping. No private case records, policy thresholds or clinical/eligibility inference.

## Nine synthetic regression fixtures

I01 complete empty; I02 unknown empty; I03 disjoint; I04 partial overlap and prefix; I05 containment within same category; I06 adjacency; I07 three simultaneous records at maximum unsigned budget; I08 malformed inputs and duplicate receipts; I09 partial coverage, confirmed zero category and prefix bounds. Nine separate constexpr functions and assertions. Native MSVC not executed.

## Independent mathematical validation

Separate endpoint-sweep transcription compared against a discrete occupancy oracle for a six-tick synthetic window. All 84 possible nonempty category-tagged intervals (21 endpoint pairs times four categories), and all ordered lists of zero through three records with distinct synthetic receipts, including repeated geometry. 1+84+84^2+84^3=599845 comparisons, zero discrepancies for union, overlap and each of four prefix unions. This is a bounded external mathematical simulation, not compilation/execution of the committed C++ or exhaustive coverage of 32-record inputs. Coverage and malformed inputs additionally reviewed against fixture source. No independent human certification. Existing copyright notice reproduced; no private personal information added.

## Separate full-capacity and maximum-boundary review

Baseline e59518dab48e4bf3cc66c39b14ddf1e8a07bfc16; original header blob bdea473ac65435e7c3d55aa6695e46750ec3aae0. The inspect algorithm and I01-I09 remain unchanged. Six additional constexpr fixtures B01-B06 cover 32 disjoint records (65 segments), 32 full-window records at maximum U64, nested maximum-window records, disjoint intervals near maximum, incomplete evidence with full observed occupancy, and duplicate receipt/capacity rejection. In B05, numerical bounds collapse to zero luxury while evidence state remains HOLD; this is deliberate.

External arbitrary-precision simulation compared a transcription of the endpoint sweep with a separate sorted-event delta reference. Seven structured layouts (six full-capacity layouts and one empty maximum window), all 81 coverage combinations, forward and reversed record order: 1134 comparisons. A further 4096 deterministic generated full-capacity layouts alternate 128-tick and maximum 64-bit windows (32-bit LCG seed 123456789, multiplier 1664525, increment 1013904223). Nine malformed cases tested separately. Total 5239 comparisons; zero discrepancies in union, overlap, category masks and all four prefix bounds/states. Maximum observed segment count 65. This is not exhaustive over all possible full-capacity records, nor native execution of the header. No arithmetic defect found. No provenance authentication or independent human certification. Existing license notice retained; all test data synthetic; no private case data. Native MSVC NOT_TESTED; release HOLD.
