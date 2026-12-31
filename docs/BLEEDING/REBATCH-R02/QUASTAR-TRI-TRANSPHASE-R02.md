<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR TRI / heat dispersion / TRANSPHASE R02

Entry PR703 44e1de46056985c698bf31ebe970d54be7b38c37. User requests original triangle, angular tri notation, revised micro/macro energy labels, and parity-based DELTA reset and crest. Additive BT02-04 candidate. R01 LYNCH/LAGARD source fc7ac5651220ea07b457f4c8167c2a65eabea4f8 and phase loopback cc2cacdc9ff87c0588237dd6cdd79200c89d7c36 preserved. R02 notation 55867d68605144f53c4b1854552776b18a174d5c preserved. No release approval.

## Original triangle and angular tri

Actual somewhatjiggywithitlonga.hpp blob 4ea3f8ef4ca463ac77b3b78748e4f5b2d3f35888 defines ORIGIN{24,32,40,1,true}; themostjigwithalonga_2d.hpp blob a0da25465532157b4318f4f8f676b2cb9e62baf6 defines normalized origin 3,4. Orient A=(0,0), B=(24,0), C=(24,32), exact area 384 square coordinate units. Angle theta at A between AB and AC has tan=32/24=4/3, sin=4/5, cos=3/5, theta=atan(4/3) (~53.130102 degrees), complementary angle atan(3/4) (~36.869898 degrees). These are approximate decimal displays, not stored native values. Standard triangle is not equilateral. Geometry view e_tri(theta) denotes an as-yet undefined function, not a numerical definition of Euler e or e_tri. J reserved for joules. Historical area quotient 28.64498081537971875 is a different record.

Preserve FAST 40:32:7, SLOW 40:32:14, STANDARD 24:32:40. Conditional side-length test only: FAST fails 32+7>40; SLOW valid, angle between 40 and 32 opposite 14 is acos(607/640); STANDARD between 24 and 32 opposite 40 is 90 degrees, distinct from the reference angle theta. No assumption that fast/slow parameters physically are sides. Cannot triangulate all three as ordinary triangles without additional mapping. No numeric log or angle evaluation; exact trig arguments only. Bounds inspect each length <=1e6; products <=2e12, sums <=3e12 signed WIDE64. No rounding.

## Energy label crosswalk

R01 canonical field transmitted (through object) displays TRANSFERRED (macro) at right. R01 canonical heat_export displays TRANSMITTED / exhaust (project-local label) above. Canonical physics terminology still identifies outgoing heat separately from transmitted radiation. Other outgoing is reflected/scattered radiation, disjoint from exhaust heat. Incident minus transferred is beam deficit, not heat. Incident minus transferred minus transmitted exhaust minus other outgoing is a retained/absorbed candidate remainder, not independently measured absorption. Stored increase is an independent measurement, and discrepancy remains signed unaccounted energy. No double-counting; no assumption that a beam deficit equals absorbed heat. All terms bounded by existing R01 limits; no change to log operands, optical depth or physical model. Micro transport and macro heat balance are distinct descriptions.

Reviewed two full-text journal sections: Cunha et al., Controlling Light, Heat, and Vibrations in Plasmonics and Phononics, Advanced Optical Materials (2020/2021), https://doi.org/10.1002/adom.202001225 section 3.1: carrier transport (electrons/phonons), ballistic versus diffusive regimes, Fourier continuum limitations. A Review of Nano and Microscale Heat Transfer: An Experimental and Molecular Dynamics Perspective, Processes 11 (2023) 2769, https://doi.org/10.3390/pr11092769 sections 1 and 4.1: particle distributions and mean free path, limitations of continuum descriptions at small scales. Also Oshina and Spigulis, Journal of Biomedical Optics 26 (2021) 100901, https://doi.org/10.1117/1.JBO.26.10.100901 abstract: scattering and other effects limit simple absorption inference. These support the scale separation, not a parity law for physical AC or novel terminology.

## Micro TRANSPHASE

Use explicit observation sequence ordinal (author-selected indexing convention): even -> DELTA EAST, odd -> DELTA SOUTH. A contiguous known-phase EAST-SOUTH-EAST parity triple marks a local crest/loop. A gap or unknown phase breaks the run; no crest from missing evidence. Ordinals start at caller supplied positive value; retain original sequence, source, macro phase and window. This is a separate projection, not a reversal of the existing macro NORTH/EAST/SOUTH/WEST order. Does not measure actual wave crest, direction, phase, heat or material state. No physical law of even/odd AC asserted. Standalone micro checks only sequence shape, not time; bind first invokes existing R01 CALANDER and phase replay and retains its STOP/HOLD/REVIEW and power/energy evidence. No automatic clearance or actuation. Bound 32 observations and counters, checked sequence subtraction, no overflow.

## Qualification

[Source](../../../shared/BIOFIZZ_QUASTAR_TRI_TRANSPHASE_R02.hpp), [fixture](../../../tests/BIOFIZZ_QUASTAR_TRI_TRANSPHASE_R02_test.cpp). Authored static assertions for origin, conditional FAST rejection/SLOW admissibility, exact trig arguments, heat labels, residual, parity gaps/missingness and unchanged output on invalid input. Full bind fixture authored for same-cycle prior QUASTAR witness, latched WHIPPING ARC HOLD, heat labels, geometry, parity crests and wrong-cycle rejection with unchanged output. Native MSVC Win32/AMD64 O2/Od compilation, CRT/CRE/STD/POSIX dependency/binary audit, aggregate memory, PENCE, accessibility, calibrated heat and micro-phase validation NOT_TESTED. No workflow/build changes, no mutation to prior records, no additional accepted lots. RELEASE HOLD.
