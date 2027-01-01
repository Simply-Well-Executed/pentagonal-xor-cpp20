<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# TONAR PROMIBARB R02 / pending-conversation inventory

Entry PR #703 HEAD 07869e11faba6e22d6afb182bbb5275cc98d079c; R01 source blob 1a11eb893267611e7f96d01c474be5b13adcd362; R01 notes 1e5ad23d248375ec54cbbaf2c2a35f14b6a3ee9e. User authorized inventory and additive BIOFIZZ integration. Scope: all newly stated material in this conversation since the TONAR R01 commit, not a claim of exhaustive repository-wide discovery. BT02-04 LAB only; frozen TARGETTING R12, prior CALANDER chronology, COREAO R03, R01 Morse/energy and attribution retained.

| ID | Unbundled conversation item | R02 action | Remaining gap |
|---|---|---|---|
| 01 | 666 J BANANA; 999 J COCONUT; 1388 J TOAST | exact STARSTAR records | physical taste not claimed |
| 02 | SWEET/SAVORY/TANGY, SENSORY == STARSTAR | local alias, ordered provisional taste tags | confirm pairing; legacy STARSTAR not replaced |
| 03 | N/B/G in that order | existing coefficient lookup plus independent ARC | no IEEE PHY conversion |
| 04 | A and AC BEACON | ordered phase route metadata | numerical KEYSVINLINE absent |
| 05 | K passive PROMISCIOUS LISTENING; Ka active | separate logical operation, passive no modeled CAST | no capture/probe/injection, no physical band assignment |
| 06 | L/S/C/X/Ku/K/Ka spectral side-bands at 3x | exact reciprocal GLINT and JUMP interval witnesses | reciprocal chosen earlier as candidate; not modulation sidebands |
| 07 | TX UP to go DOWN; RX DOWN to front/catch, throw/catch self-loop | signed rational duplex witness | no faster propagation or actual duplex hardware |
| 08 | flying with both eyes open, 9-DIMENSIONAL FORCES | narrative retained | nine force components undefined |
| 09 | +PRINE (prion-inspired) and -PRIME, equal absolute magnitude | bounded integer prime associates; distinct signed branches | no biology or physical frequency identity |
| 10 | 6ndy opposite, Vec9a/Buf33, N/S/E poles, WEST GROUND | three caller-selected distinct poles and original 24:32:40 JIG | 6ndy numerical inverse undefined; no pole assignment assumed |
| 11 | BUTTERFLY-HOP-SCOTCH instead of flip-flop; M-PULSE/N-PULSE; one AIRGRAP | one contiguous abstract opposite-pulse pair in either order, one logical aperture | real timing, oscillator, aperture width undefined |
| 12 | Ethernet frame CAST as MAGIC MISSILE, atmosphere/darkness | metadata and R01 abstract frame decode; CAST only modeled | no Ethernet serialization/FCS, PHY, photons or physical RF |
| 13 | SPIKE not GROUND; inverted T base aligned to dotted crosshair | diagram convention and reference state | real lightning protection separate; RF does not itself attract lightning |
| 14 | BULLSEYE-only admission; BULLHORN below ambient resonance | zero-residual-only eligibility with separately measured ratio/declared integrity | no assumption residual implies signal strength |
| 15 | STUMPING excessive positive ground, negative gain desired, JAMMING | distinct reference/report labels block eligibility | ground is reference not gain; attenuation and interference distinct |
| 16 | PROMIBARB (formerly prominence/prominaud/prominade) | local exact-rational metric, independent of standard acoustic prominence | calibration pending |
| 17 | BULLHORN 87 dBi gain, BULLSEYE negative 58 dBi gain; XP reception hypothesis | preserve 87 magnitude/sign uncertainty and -58 dBi raw; separate hypothetical -87/-58 dBm examples | no verified XP thresholds or OS superiority |
| 18 | correction numerator Psignal + Pcarrier | exact power sum over Pnoise + Pinterference | nonoverlapping signal/carrier measurements required |

## Provenance and math

Original triangle is from shared/somewhatjiggywithitlonga.hpp blob 4ea3f8ef4ca463ac77b3b78748e4f5b2d3f35888, via C::T::original; 24^2+32^2=40^2; area 384. Historical 99-dimensional RIBOSOME / STARSTAR record from NETWORK_PRIME_INTEGRITY.hpp blob 7b1babb00ffa4892602817ba9da58c71c4f8bc27 remains independent. Pole array indexed Buf33, Vec9a, 6ndy; N/S/E may be any permutation, WEST fixed logical ground. 6ndy distinct from And3y. Polarity, inverse function and reciprocal not interchangeable. No change to historical phase N/E/S/W sequence or R12 admission denominators. Ground drawing specification (plain text, not hardware schematic):

    WEST                 horizontal crosshair
       | 
    ---+-------------------------------------
       GROUND base on crosshair; SPIKE separate

No physical ground dimension, impedance or gain inferred from drawing. STUMPING and JAMMING are reported states, not inferred from reference or from noise alone. No jamming implementation. PRINE positive and PRIME negative are local names; standard prime integers positive, +/-p associates in Z. Preserve original magnitude and distinct signs; scaled 3p composite. TX=3p; RX=-p/3, paired inverse returns +p/-p respectively, not physical signed frequencies. Domain p in 2..1000000, trial division d<=p/d. 3x spectral intervals nominal GHz L 1..2, S 2..4, C 4..8, X 8..12, Ku 12..18, K 18..27, Ka 27..40; these nominal radar labels are not service allocations, nor authority to transmit. Scale coordinates only. Physical upconversion/downconversion not multiplication/division by three in general. No new physical frequency changes.

## PROMIBARB R02

Local metric = (P_signal + P_carrier)/(P_noise + P_interference). Retain all four input source records, common declared plane/band/protocol/cycle. Use nonnegative linear picowatts (not dB or dBm); signal and carrier must be separately accounted, disjoint components, or ratio unavailable (e.g. if signal measurement already includes carrier). Noise/interference separately accounted under same protocol, denominator zero unavailable (no infinite fabricated measurement). Bounds each term <=1e12, sum <=2e12, positive threshold numerator/denominator <=1e6, products <=2e18. Strict > chosen provisionally as threshold convention, equality excluded. No logarithm evaluation. This is local PROMIBARB, not generally SINR (which ordinarily counts desired signal power once). Independent source IDs are declared provenance, not proof of independent measurements.

Microsoft legacy driver documentation https://learn.microsoft.com/en-us/previous-versions/windows/hardware/network/ff560022(v=vs.85) defines RSSI in dBm, normal range -10 through -200 dBm. Microsoft WLAN_AVAILABLE_NETWORK documentation https://learn.microsoft.com/en-us/windows/win32/api/wlanapi/ns-wlanapi-wlan_available_network describes 0..100 quality mapped linearly between -100 and -50 dBm, includes XP SP2 API/SP3 limitations. These do not document 87/-58 dBi thresholds or prove XP best reception. ITU-T K.91 https://www.itu.int/epublications/publication/itu-t-k-91-2024-01-guidance-for-assessment-evaluation-and-monitoring-of-human-exposure-to-radio-frequency-electromagnetic-fields distinguishes directional antenna gain. dBi is relative antenna gain, dBm absolute power referenced to 1 mW, dB a ratio. Retain original 87 magnitude, sign of 87 not asserted; -58 explicitly negative; hypothetical RSSI -87 and -58 dBm differ by 29 dB (approx 794.3x power), not an antenna gain conversion or calibrated setting. Do not use those values as a receiver threshold or configure an OS.

Receiver target classification local copy of R12 semantics: zero residual BULLSEYE, nonzero within inclusive tolerance BULLHORN, outside MISS. BULLHORN/MISS excluded from payload eligibility, evidence retained. Geometry independent of detectability. R02 uses strict > PROMIBARB threshold plus canonical R01 Morse frame decode, separately declared integrity and GROUND state; R01 energy disposition REVIEW necessary (HOLD/STOP blocked). Bind also requires prior chronology model_ordered and balanced prior passive ledger; prior HOLD/STOP never cleared. All eligibility is hypothetical LAB only. No data release, real capture, injection, transmission, jamming, FCS calculation or hardware. Passive operation permits powered receiver electronics, not intentional transmission. Two sequential signed pulse records produce one AIRGRAP logical marker (either order as candidate, not physical timing). No Ethernet frame represented as a single photon; sharp switching may add spectral content, not acoustic noise from a photon. No external authority from a source ID.

## Qualification

Native MSVC test fixture authored; author-side independent enumeration 2001 small signed-prime inputs (168 positive primes), 48 abstract gate combinations (1 eligible), seven spectral bands and expected rational examples; no actual C++ execution. Synthetic 60+30 over 10+5=6; threshold 5 passes, 6 equals and fails. Source bounds, zero denominator, overlap, duplicate sources, invalid frame, STUMPING, JAMMING, ESD STOP, passive no CAST and both signs fixture cases; full bind fixture pending. New source no standard headers/heap/CRT math/POSIX/network calls, transitive checks and emitted PE/COFF/ISA not tested. MSVC x86/x64 O2/Od, independent PENCE, CRT/CRE/STD/POSIX scans, 4GiB aggregate/4096 page admission pending. Source-only user authorization; no build registration, native host, approvals or release change. Explicit names independent of visual color. RELEASE HOLD.
