<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# BLEEDING B01 / L01 P0-I: BIOFIZZ DEBATE A01

Author deliverable submitted for review; independent acceptance HOLD. Entry e0a37be535e9a63783aedee414a6efbcc14d9420; [original PE32 station](PE32.md), [contract](CONTRACT.md), [lots](LOTS.tsv), [vectors](VECTORS.tsv), [crosswalk](DEBATE_INDEX_R01.md). No new accepted lot. L02 remains an independent challenge, L03 is an independent root, L05/L06 retain their explicit-null review gates. No changes to the original protocol.

## ASSERT: precise meaning of zero

The literal one-byte ASCII token 0 is a present numeric operand with value zero; it is not a false Boolean, missing token, explicit NULL, blank, default member or zero-valued observation. P0 requires the left role only, complete decoded image fields Machine 0x014C and Magic 0x010B, current independently resolved scope evidence, and original bytes. The annotation for original Z01 is MATCH_0, LEFT, key 0x014C010B, no execution authority. G01 absent remains HOLD/NO_REQUEST even with both slots populated. G02 empty and G04 numeric 2 reject BAD_REQUEST. Z03 extra slot and Z04 wrong profile reject at later lots; Z15 missing proof HOLD. This lot defines only the token boundary, not a PE reader, selector, loader, authorization or comparator.

The new zero-include header is an isolated authored C++20 reference witness. Its input contains an explicit presence tag, logical byte count and four-byte capacity. Absent with length zero is MISSING; inconsistent absent length, unknown presence enum, unsupported token, whitespace, embedded NUL within the logical span and length greater than four reject. Bytes outside the logical span are irrelevant but caller-owned input is preserved. Only exact 0, 1 and NULL are recognized; this recognizes all request kinds without implementing or accepting L03/L05. The inactive default is MISSING. Display text derives from the typed tag, never from numeric truthiness. Invalid inputs retain raw bytes with the caller and cannot return a member. No output commits a prior stale selection.

## CHALLENGE: attachment A01 orbital mathematics

Source is the first uploaded green-handwriting orbital photo, hash in the crosswalk. It shows reciprocal radius u=1/r, angular integration and the conic expression. Some overlapping handwriting is ambiguous; the apparent factor two in alpha is an observation, not a definitive transcription. Derive independently for Newtonian fixed central mass M, test mass m>0, r>0, G>0, nonzero angular momentum L and planar motion; E is total mechanical energy, not specific energy. Use consistent units.

E = m*(dr/dt)^2/2 + L^2/(2*m*r^2) - GMm/r.
L = m*r^2*dtheta/dt.
dr/dt = -(L/m)*du/dtheta.
(du/dtheta)^2 = -u^2 + (2GMm^2/L^2)*u + 2Em/L^2.
alpha = GMm^2/L^2; beta^2 = alpha^2 + 2Em/L^2.
Hence (du/dtheta)^2+(u-alpha)^2 = beta^2.
The sign of radial velocity is not fixed by squaring. With phase and branch chosen consistently, u=alpha+beta*cos(theta-theta0). Physical radius is reciprocal only for u>0. A real beta and nonzero L are prerequisites; radial L=0 motion is outside this expression. Circular beta=0 is valid, periapsis phase is nonunique. Bound noncollision ellipse has 0<=beta/alpha<1; do not apply that restricted orbit to an unbound arc. This is classical mechanics, not relativistic or biological motion. The squared first integral alone admits spurious stationary traces; verify the differential equation and initial conditions before treating a complete path as an orbit.

## RECONCILE: bounded exact sample, not orbit estimator

For a dimensionless educational witness choose alpha=1, beta=1/2, with scales 2u and 2du/dtheta. At four cardinal phases the exact integer pairs (3,0), (2,-1), (1,0), (2,1) satisfy (2u-2)^2+(2du/dtheta)^2-1=0. These are four analytic samples, not random observations. This deliberately tests a real zero residual and zero radial derivative without conflating either with a missing sample. Candidate witness rejects missing/inconsistent inputs, bounds u2 to 1..3 and derivative2 to -1..1 before arithmetic, records signed residual without rounding, and distinguishes missing, out-of-domain, exact, discrepancy. The entire admitted 3x3 grid has four exact samples and five contradictions to the specified invariant. Independent expected grid, rows u2=1,2,3 and columns derivative2=-1,0,1:

| u2 | -1 | 0 | 1 |
|---|---:|---:|---:|
| 1 | 1 | 0 | 1 |
| 2 | 0 | -1 | 0 |
| 3 | 1 | 0 | 1 |

A residual of zero is not proof of a whole trajectory, the correctness of the parameters, physical precision, or empirical probability. Four of nine is a constructed-grid census, not a population frequency or estimated probability. The underlying continuous variables retain their meaning. Distinguish observed zero, structurally impossible under a stated model, unavailable observation, and explicit null request. This is a separate exact arithmetic witness; do not redefine TARGETTING R12/PRECISE R13 HIT, BULLHORN or BULLSEYE. Native calculations use explicit signed 64-bit operands, intermediate squares <=1 and sum <=2 in the admitted region; no narrowing, divide, overflow or dynamic allocation. No empirical accuracy, statistical fit, general sine routine, or physics qualification.

## Research bonds

R01: [Topocentric orbit determination: Algorithms for the next generation surveys](https://doi.org/10.1016/j.icarus.2007.11.033), Icarus 195(1), 474-492 (2008). The abstract distinguishes initial orbit estimation, least-squares refinement and reliability review; it cautions that alternate solutions may exist. R02: [Bayesian methods for analysis and adaptive scheduling of exoplanet observations](https://www.sciencedirect.com/science/article/pii/S1572312711000700), Statistical Methodology (2012); [author preprint](https://arxiv.org/abs/1108.0020). Nonlinear orbit inference can have multiple plausible modes, and uncertainty can guide future measurements. Publisher search records and abstracts reviewed; direct full-text retrieval blocked. Neither paper was reproduced, and neither is asserted to be used by Statista. No source code or data imported.

[Statista commercial satellites topic](https://www.statista.com/topics/9177/commercial-satellites/) is a public context link, not an orbital state vector. [Satellite status series](https://www.statista.com/statistics/1422809/number-of-satellites-cataloged-decayed-orbit/) identifies CelesTrak as source and a January 1 annual reference date. No licensed values retrieved. Before empirical work, define orbit sample units, observation epoch, sensor error/covariance, selection/missingness, and fit model; keep raw observations and separate forecast vintages. For counts define cataloged/decayed/on-orbit category, reference date, scope and source. Do not regress orbital radius against aggregated satellite counts merely because both describe satellites.

## Evidence packet and exit

Reference header and standalone compile-time/runtime fixture source are included for review; existing CMake and V03 source are unmodified. L01 evidence is this specification and annotated Z01/G01/G02 examples, with A01 separate supporting witness. L02 must independently prepare expectations, exercise original controls and scrutinize the proposed token grammar; no author assertion is reviewer approval. Prepare an independently reviewed source binding and offline build recipe at the appropriate later station. Existing native MSVC-only C++20, explicit x86/x64 separation, CMake 3.30.0, PowerShell 7.7.0, ALONZ WIDE64, 4 GiB aggregate including overlap and i486 research/i586 fallback boundaries retained. No SIMD or outside library added. Do not infer i486 support. No network imports, I/O, source mutation or auto-acceptance.

Author-side orchestration checks use independent literal expected tables, not compiled C++. Status: authored specification and reference source, IN_REVIEW proposed; native compile/link/CTest NOT_TESTED, independent review/PENCE/HOLD, accessibility review pending. No performance or empirical claim. Counterpoint: passing discrete reference cases is not full grammar or runtime proof. Do not freeze or advance dependent acceptance until an independent review. Release HOLD. Text and explicit reason labels avoid color-only meaning. Root license covers first-party contribution only; external sources retain original rights.
