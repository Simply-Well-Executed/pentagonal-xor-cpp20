<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# OMEGA × THETA — ALONZ CYCLE R02

EXPLORATORY / RELEASE HOLD. Entry PR703 9a74aa17be33ac2de76ccd0849812add0c6d55f8. Additive overlay on [R01](OMEGA-THETA-LAB-R01.md), header blob 5eb0dbb3401465583c978d1584a2388d401b0475, original test and source immutable. User clarified the three previously alternative witnesses are ordered stages, not interchangeable formulas. This change records project-local naming and proposes bounded cycle transport only. No GLASSCANON acceptance, production adoption or changes to 18 core/4 LAB lots, native dependencies, or frozen protocols.

## Semantic ledger

User wording preserved: mx LEFT = voltage in watts; mx RIGHT = amperuals in watts; b^2 = phase in watts calculated as ohms per cycle per KiloHert precisely. D = total ohmage; omega = total resistance; theta = measured amps carried through circuit as TOTAL. TOP = arc current [initial]; MIDDLE = phase current [peek]; BOTTOM = climax current [required current to carry into the next cycle of the alonz looping current]. Requested current display unit milliamps (mA). These are source labels, not dimensional equivalences. Greek lowercase omega U+03C9 and project THETA_LOCAL Turned W U+028D preserved. Actual SI voltage is V, power W, current A (mA = A/1000), resistance ohm, phase angle rad or degrees, frequency Hz (kHz = 1000 Hz). Resistance divided by cycles and frequency is not power. No mapping/calibration or measured resistance is established by the source expressions; electrical phase and peak must be independently established from a waveform. No use for arc-fault safety, hardware control, circuit protection, ratings or energized decisions.

Retain R01 dimensionless profile: m,x,b signed integers |each|<=64, x!=0; LEFT=RIGHT=m*x but distinct role slots; PHASE=b*b; D=LEFT+RIGHT+PHASE; omega=D*x*x. Unit-normalized inverse-square reciprocal is a candidate only. Frequency conversion and distinct voltage/current/phase observations are not invented. All three expressions run side by side in stage order:
- TOP / ARC_INITIAL = LEFT*omega/D (undefined at D=0).
- MIDDLE / PHASE_PEEK = LEFT*omega; preserves the user's "peek" spelling. No proof it is waveform maximum.
- BOTTOM / CLIMAX_NEXT = omega/LEFT + RIGHT + PHASE (undefined at LEFT=0).
- THETA_TOTAL is a separate caller-supplied exact mA observation with cycle and positive source ID, or explicit absence. Never sum stages or substitute a model prediction for measured total. Source ID does not authenticate instrument, calibration, or observation.

Example m=1,x=3,b=4: LEFT=3 RIGHT=3 PHASE=16 D=22 omega=198, ARC=594/22=27, PHASE_PEEK=594, CLIMAX=255/3=85. These are model numbers, with requested mA display intent but no physical unit conversion; not measurements. THETA_TOTAL absent unless supplied. A test-only supplied observation 125/2 mA is a synthetic fixture, not a real reading.

## ALONZ cycle transport

Cycle IDs 1..1,000,000,000. An available exact CLIMAX witness may be retained in a candidate carry with from/to IDs (to=from+1); no automatic next input, no inferred physical current, no execution or claim of delivery. Missing CLIMAX or terminal cycle leaves carry unavailable. A later cycle must explicitly supply its own input and total observation; no previous measured total reused. Recurrence, frequency/time mapping, next-cycle input binding, and external observation authority remain unresolved. Same source R01 guards and exact numerator/positive denominator inherited; no division or new unbounded multiplication. Observation numerator bounded to +/-1e9 and denominator 1..1e6; signed readings and explicit measured zero preserved. Invalid input leaves output untouched. No external headers other than frozen R01, heap, network, POSIX or OS APIs. No binary/CRT/CRE or aggregate memory qualification from source.

## Evidence and acceptance

[Overlay](../../../shared/BIOFIZZ_OMEGA_THETA_ALONZ_CYCLE_R02.hpp) and [fixture](../../../tests/BIOFIZZ_OMEGA_THETA_ALONZ_CYCLE_R02_test.cpp). Author-side BigInt model enumerated 4913 inputs: 4624 admitted, 289 zero-x rejected; 56 ARC unavailable, 272 CLIMAX/carry unavailable; 4568 ARC identities, 4624 PHASE identities, 4352 CLIMAX identities, 4352 successor checks. Same-author arithmetic, not independent or native execution. Fixture adds ten malformed cycle/observation/domain controls, explicit measured-zero vs absent test, terminal-cycle test, synthetic observation preservation, sign/bounds and invalid stage controls. MSVC x86/AMD64 /O2 and /Od, actual imports/CRT/CRE/ISA, 4GiB aggregate and 4096-page admission, independent oracle, calibrated physical evidence, PENCE, assistive and release review NOT_TESTED/HOLD. No workflow modifications or forced dispatch. Scope is candidate preparation. Failure never becomes policy.
