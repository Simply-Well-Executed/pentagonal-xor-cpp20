<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# TERSILE DISTANCE / PLANQS R03

Entry PR703 24b4e92c6a5886ea533d7d6d716c1998a71ede78. User clarification: TERSILE DISTANCE is a value in PLANQS, defined by supplied PlanckPhysics C++20 reference. This corrects the dimensional interpretation in [R02](TEMPERATURE-INTEGRATION-R02.md), without editing its frozen source, fixtures or receipts. R02 Tersile remains historical power-design quantization only. New typed witness separates length from power, with no conversion assumed between them. BT02-03 remains HOLD; no new lot or change to accepted denominator. Author preparation only.

## Source contract and physical distinction

User reference supplies PI=3.14159265358979323846, h=6.62607015e-34 J s, c=299792458 m/s, L=1.616255e-35 m, hbar=h/(2*pi). ToMeters(q)=q*L. Characteristic energy E(q)=hbar*c/(q*L) for q>0. The eV divisor is 1.602176634e-19 J and GeV divisor 1.602176634e-10 J. User source returns numeric zero for nonpositive energy input; new profile instead distinguishes zero-length distance from unavailable reciprocal energy, rejects negative distance, invalid denominators and out-of-domain values. This is an explicit new admission profile, not a claim of behavioral equivalence to the double-based class. No original user code transplanted or claimed compiled. NIST Planck-length reference https://physics.nist.gov/cgi-bin/cuu/Value?plkl (1.616255e-35 m, standard uncertainty 0.000018e-35 m); BIPM exact defining constants https://www.bipm.org/en/measurement-units/si-defining-constants . h, c and e exact by SI definition; length is a rounded empirical derived constant, not exact physical length. E=hbar*c/L is a characteristic reduced-wavelength energy scale, not energy automatically consumed by an appliance. No claim that Planck length is a discrete physical minimum. The independent historical PRINTEXAS PLANQUE isotope offset (header blob 2a1587ed03ee2de3f9a0878922afef1c3bf30ee5) is not this PLANQS function.

## WIDE64 exact symbolic candidate

[Header](../../../shared/BIOFIZZ_TERSILE_PLANQS_R03.hpp). Canonical PLANQS is nonnegative ratio n/d, each bounded by 1e9 (d>=1); preserve unreduced inputs. Metres = (1616255*n/d)*10^-41, using exact arithmetic on the supplied approximate decimal reference. Characteristic energy J = (198644585714892870/3232510)*10^-1 * (d/n) / pi; separate factors, symbolic mathematical pi rather than user binary double/decimal approximation. No flattening factors, float arithmetic, rounding or exponent materialization. Largest distance numerator 1616255000000000 fits signed WIDE64; constant product fits signed WIDE64. Zero has exact zero length, no available reciprocal. User reference approximate energy at q=1 is 1956081666 J (1.220890147e+19 GeV); q=10 and 100 divide that by 10 and 100 respectively. These are analytical reference values, not measured thermal energy. No characteristic energy automatically inserted in ARC. Conversion to numerical J/eV/GeV with bounded error remains future work; not a complete port of the reference class.

The bind adapter requires an R02 consistent trace journal, existing slot and matching cycle, explicit distance source ID and separately supplied integer mW. It does not authenticate those sources or prove the distance belongs physically to the power value. Two different PLANQS inputs can retain identical power residuals. Zero is valid distance but not evidence of zero characteristic energy. No journal mutation or durable record claim; SDC prerequisites unchanged.

## Evidence

[MSVC fixture](../../../tests/BIOFIZZ_TERSILE_PLANQS_R03_test.cpp) includes zero, positive and fractional PLANQS, maximum, invalid domain and untouched output, independent cycle/source rejection, same power/different distance. Author-side arithmetic census 16016 bounded ratio cases; coefficient computed with BigInt. Not native or independent evidence; no C++ executed. Scope candidate, not production. No new external header or workflow; full transitive source, MSVC x86/AMD64, CRT/CRE/STD/POSIX binary verification, page/aggregate admission, independent PENCE and accessible display review remain NOT_TESTED. No hardware control, no power-to-distance derivation or calibration, no GLASSCANON approval. RELEASE HOLD.
