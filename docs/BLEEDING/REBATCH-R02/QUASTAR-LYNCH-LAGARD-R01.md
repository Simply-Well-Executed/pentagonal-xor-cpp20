<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR LYNCH / LOSSY LOSER LAGARD R01

Entry PR703 ada052a322f3a42b020a1e9c14b0b3faaceb3d94. User requests both formulas, replacement of 10/log base 10 by triangulation of all three Euler JIGs for second expression, reversed fraction and object radiation/heat-loss research. Additive BT02-04 LAB, no new lot/acceptance. Source references at entry: PLANQUE bridge R02 d51ace1389273601d86e07a474544a51d10137b3, JIG frequency R01 874b7a18dcfbc82e169722c770557cd26a53381e, WATTAGE R02 4f9482eb0aad3c372ddcbdcc81aa95fddfb77814, PHASE LOOPBACK R01 cc2cacdc9ff87c0588237dd6cdd79200c89d7c36. Historical ARRI JIG R25 dedde882c02008f632b04471688868f041b1b6b2 and eulers_jig_canonical.hpp c6c4cff88fe2d9afd7d4d5c9c93871cec214081a reviewed; no mutation.

## Two distinct formulas for user validation

LYNCH: L = 10 log_10(E1 V0 / (E0 V1)), the existing volumetric DECIBELLES convention. E0,E1 positive transferred energy and V0,V1 positive volumes; not sound pressure or absolute energy. Preserve original operands and source.

LOSSY LOSER LAGARD: script L = J log_J(E0 V1 / (E1 V0)), where J = Triangulate(FAST 40:32:7, SLOW 40:32:14, STANDARD 24:32:40). Interpret "reverse partical" provisionally as reciprocal of the complete dimensionless ratio, not reversed particle motion or a partial derivative. J is a symbolic scalar, intended >1 for increasing positive loss measure; its function and calibration are NOT_DEFINED. If ultimately defined and J>1 then LAGARD = -J ln(10)/(10 ln(J)) * LYNCH. No numeric approximation, no decibel label for J scale. Historical JIG area quotient 28.64498081537971875 is not mathematical e nor established triangulation of the three profiles; FAST cannot be ordinary triangle side lengths (32+7<40). R25 common-mode offsets do not define J. Preserve all three profiles, not an invented mean. Positive ratio operands bounded <=1e18, reciprocal by swapping only; no multiplication or float. Numeric evaluation requires separate approved method.

## Object transmission and heat are separate

In an explicitly declared passive single-input object experiment, with same interval/band and matched collecting geometry, T=E_transmitted/E_incident. In simple narrow-beam attenuation, optical depth tau=ln(E_incident/E_transmitted)=integral(mu ds), not a heat measurement. For positive transmitted energy, object LAGARD candidate J log_J(E_incident/E_transmitted); zero transmission marks unavailable finite log (no numeric infinity substitution). Equal volume condition is required to identify reciprocal volumetric comparison with an incident/transmitted ratio, and the actual measurements must be comparable. Do not equate arbitrary consecutive ARC cycles with transmission.

Energy budget for restricted nonnegative stored-increase case: incident = transmitted + other outgoing radiation (reflected/scattered etc, no double-counting) + exported heat + stored energy increase + unaccounted residual. Report beam deficit, measured exported heat fraction and signed residual separately; residual is not heat. Reject absent terms (zero measured must have source ID), duplicate IDs, out-of-range, transmitted > incident; imbalance is retained, not repaired. All terms <=1e12 uJ, subtraction fits WIDE64. Source IDs, object, protocol and band identify caller declarations, not authenticated or calibrated measurements. Atmosphere/background is not modeled or subtracted automatically; measurement calibration and matched interval are external requirements. Emitting/multiple-input objects and negative stored change outside this model.

Combined bind retains existing QUASTAR wattage/three-JIG consensus, phase replay and STOP/HOLD, two log operands and object budget on same declared closing cycle. Does not override phase disposition or authorize operation. No hardware, pharmaceutical material, power conditioning circuit, source of radiation or medical claim.

## Research references

Beer–Lambert law for optical tissue diagnostics: current state of the art and the main limitations (2021), https://pmc.ncbi.nlm.nih.gov/articles/PMC8553265/ : reciprocal intensity logarithm and material path assumptions; scattering complicates the simple law.
Chung and Schotland, Inverse Transport and Acousto-Optic Imaging, SIAM Journal on Mathematical Analysis 49 (2017) 4704-4721, https://doi.org/10.1137/16M1104767 : reconstructing optical properties from suitable measurements, not from one scalar alone.
Inverse radiation–conduction design problem in a participating concentric cylindrical medium, International Journal of Heat and Mass Transfer 50 (2007) 2828-2837, https://doi.org/10.1016/j.ijheatmasstransfer.2006.10.056 : coupled energy conservation and radiative transfer inverse problem. These support conventional transport distinctions, not the new JIG formula or physical calibration.

## Evidence

[Source](../../../shared/BIOFIZZ_QUASTAR_LYNCH_LAGARD_R01.hpp), [fixture](../../../tests/BIOFIZZ_QUASTAR_LYNCH_LAGARD_R01_test.cpp). Author-side algebraic enumeration of 4096 positive reciprocal pairs and 968 constructed balanced budgets (identities only, not independent validation); native fixture authored for zero transmission, negative residual, duplicate source, invalid passive transmission, retention and all enumerated pairs/budgets. Combined bind fixture authored for same-cycle wattage, both log arguments, latched WHIPPING ARC HOLD, object balance and wrong-cycle rejection with unchanged destination. Native MSVC x86/AMD64 O2/Od, transitive CRT/CRE/STD/POSIX, aggregate memory/page admission, independent PENCE, accessibility, numerical triangulation, calibrated material measurements remain NOT_TESTED. No build/workflow change, no physical qualification, no release approval. RELEASE HOLD.
