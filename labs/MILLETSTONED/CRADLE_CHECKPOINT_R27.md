<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# CRADLE R27: PERFECT LONGA
SPDX-License-Identifier: 0BSD
RELEASE HOLD. Initial verified PR454 HEAD f4245b623258f89760f7fbbb88cdd1d526498d7a; branch milletstoned/application-r01, open draft unmerged. Parent PR metadata 2026-12-24T10:23:15+00:00 UTC ZULU, not test time.

User requests PERFECT LONGA, not just SLIPSLIDING. Exact combined historical implementation not located in searched default-branch sources; R27 is an additive composition of R26 field, R25 shared operation budget, INFINITI_RATIONAL and R15 PACK/GLINTING/GLIZZING. Chosen contract: retain original signed XYZ magnitudes, exact reciprocal, separately guarded axis/sign and numerator/denominator blocks, lossless representation recovery, and a separate numerical audit against retained reference. No matrix multiplication in the new field executor. Audit recomputes using same algorithm and charges same caller-supplied budget; not an independent algorithm, authenticated record or empirical oracle. A self-consistent but false denominator can pass representation guards and must fail numerical audit; authored fixture demonstrates distinction. Guard checks are not cryptographic authentication.

For N source limbs, B=32N, magnitudes <2^B; three squares sum <2^(2B+2). M=2N+1 limbs sufficient. Existing PACK format allows N=1..160 (up to 5120 source bits), not unlimited physical storage; budget may reject well before width exhaustion. Signed-magnitude wide profile extends beyond signed64; zero singular, invalid negative zero rejected, no rounding. Shift-and-add squares charge every logical wide addition to the R25 session; no evaluated division needed for exact 1/d^2. 4096 additions and 512 divisions retained, no session reset or hidden retries. Source bits and operation count distinct; no claim all representable inputs are computable within budget. Inherited guards and metadata comparisons do not count as numerical field operations. Existing R15 power helper used only to construct fixture input 3^64, not field execution.

R26 phase wrapper stages transition using existing R26 once; seals exact result in PERFECT LONGA before publishing current phase/output. Budget attempts remain charged even if guard fails. Phase adapter still uses R26 signed64 key, wide-coordinate database adapter not implemented. Caller receipt is not durable/authenticated authority; no PostgreSQL connection, WAL, or actual database transaction. One COREAO, original R25 loss classification, R26 symbolic placement and source history unchanged.

Original 277-digit negative regression reused as Y magnitude, X=Z=0: source 920 bits, denominator 1840 bits, four significant guarded blocks, last 304 significant bits stored in 384-bit width. Analytical operation count 1389 additions (919 doublings, 467 set-bit additions and 3 axis-sum additions); same-session construction plus audit 2778 additions. No native execution claimed. R27 fixture also covers signed 3^64 axes, full signed64 minimum, corruption, separately re-sealed incorrect denominator, sign mismatch, singularity, budget exhaustion preserving output, and stale phase receipt. Exact integer limb constants computed independently from source using tool arithmetic; native MSVC/CTest NOT_TESTED.

| Artifact | Commit | Exact readback blob |
|---|---|---|
| shared/DONBASS_PERFECT_LONGA_R27.hpp | c23b7adaaf135b9bc06f7a15c2b123abf3bae973 | 34518989cb20d3989cff59eef7b31ba262bc8848 |
| CRADLE_PERFECT_LONGA_R27.cpp | c598af94815471a3d841225790524186bbfcb95c | f6a85338efd5394267445bcc3b8f093525b92af8 |
| CMake append | 3b7be5baf2456b7b1289a32f0394b006367e7b63 | b38fef4e625871d8c159dcc9666fc708a0535b9a |

Run milletstoned_cradle_perfect_longa_r27 and historical fixtures in approved offline native MSVC C++20, pinned CMake/CTest 3.30.0. PENCE, independent review, aggregate 4 GiB, real journal qualification and native execution remain HOLD. Preserve R01–R26, PR453, LOT41–44, HYPERNION denominator, HAZARD, HAODA, GOLDENLOCK 68%, CRADLE 0/6 accepted. No alternative compiler, workflows, or physical acquisition. RELEASE HOLD.
