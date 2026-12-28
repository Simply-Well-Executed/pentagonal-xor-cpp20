<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# BM02-02 MINESWEEPER step 4: DUPLEXED / DISTURBED solution R01

Entry HEAD 3669b009c8a1e1c722fe1cb8240755f2d685bb2b, tree 4b7b30645771bf1ba2486166964baf17d1f47ef7. User names the DUPLEXED solution also DISTURBED. Interpret this as retaining the jointly disturbed witness as the diagnostic result after DUPLO, not a repaired or release-approved solution. [Step 3](BM02-02-DUPLO-R01.md) remains frozen at b7688e51d8ec8e609409f2e1bd7c9f524a3a7f61. [Overlay](../../../shared/BIOFIZZ_BM02_02_DUPLEX_DISTURBED_R01.hpp), [fixture](../../../tests/BIOFIZZ_BM02_02_DUPLEX_DISTURBED_R01_test.cpp). No new lot, gate or production adoption.

## DUPLEX

Preserve AB and BA routes and both seed identities. Retain exact signed complex quadratic-ring residuals E00,E10,E01,E11 for the same 41 equation IDs. E=left minus right, with no fraction evaluation; separability ID1 is the explicitly Boolean exception (0 or 1). For determinant use det(partial_trace_B M)-stored determinant numerator; phase and trace use their original numerator equations. Guard through DUPLO and its baseline/source checks before arithmetic. All four residual nonzero masks must reconcile to the frozen binary route masks. The jointly disturbed witness E11 and original observed matrix are the diagnostic result, never replaced with the clean control. If no equation is disturbed, return no_disturbance rather than inventing one. Reject invalid pair and inconsistent witnesses. No repair, mutation, retry or inference of unique causes.

Compute exact signed interaction K=E11-E10-E01+E00, separate from binary J. Keep K even when J=0 (hidden interaction); exclude Boolean ID1 from the hidden-algebra mask. This distinguishes magnitude/sign changes from a mere failure bit. Equation IDs, original denominators D or D^2 where applicable, source and both routes remain in custody. No summation across heterogeneous equations or new physical claim. Equality of routes is guaranteed for distinct cell replacements, not universal commutativity.

## Bounds

All arithmetic follows guarded Step 1 coefficients: matrix rational/radical <=24/16, partial trace <=48/32, complex product <=8704/6144, determinant difference <=17408/12288. Baseline summaries are constrained by valid Step 1 and unchanged metadata; determinant numerator <=17408/12288, phase <=96/64. Thus conservative per-component residual <=34816 and four-corner contrast <=139264, signed W64 safe. Shifts 0..40, pivot 0..3, cell 0..15. Fixed storage and no allocations, STD/POSIX or I/O. Actual aggregate memory and native execution unmeasured.

## Author evidence

Same-author exact scalar BigInt model on the frozen real baseline: 120 unordered pairs; 4920 equation contrasts (including Boolean ID1); 120 jointly disturbed pairs; 34 nonzero contrasts across 24 pairs; 0 algebraic contrasts despite zero binary contrast across 0 pairs. These populations overlap and are not new independent experiments. M02/M20 determinant residual corners 0, 0, 0, -4; K=-4. Native fixture authored literal pair masks, swapped-route exact residual equality, imaginary phase control, invalid pair and unchanged originals. No native executions, independent oracle or PENCE approval. Exact pins, x86/AMD64, 4GiB aggregate / 4096-byte pages and accessibility remain pending. No changes to frozen Step 1-3, core dependency graph or SDC. RELEASE HOLD.
