<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# LYNCH / LOSSY LOSER LAGARD notation R02

Entry PR703 f5091602f56ae28b6aafb6d0dcb8356dfe7db985. User correction: preserve Euler's e notation and reserve J for joules. This is an additive presentation clarification of [R01](QUASTAR-LYNCH-LAGARD-R01.md), blob 7b3a4334d9056bd9dfe26b8278d572b0c44efd0a. R01 source fc7ac5651220ea07b457f4c8167c2a65eabea4f8 and its test/receipt remain unchanged. No change to the algorithm, exact operands, experiment, acceptance denominator or release disposition.

- e denotes the conventional dimensionless Euler number, exp(1), approximately 2.718281828459045.
- e_tri denotes the unresolved project-local triangulation scalar of the ordered FAST (40:32:7), SLOW (40:32:14), STANDARD (24:32:40) JIG profiles. This is a notation choice to avoid redefining mathematical e. No assertion e_tri = e; retain the three-profile evidence and undefined numerical operator.
- J denotes the SI unit joule; W denotes the SI unit watt in physical measurements. Existing project-local WATTAGE projection is not calibrated SI power. Energy values may be expressed in J or microjoules. The log arguments are dimensionless.
- The C++ R01 namespace alias J is an internal source identifier, not a mathematical quantity or unit. No ABI/source rewrite is needed for this notation correction.

LYNCH: L = 10 log_10(E1 V0 / (E0 V1)).

LOSSY LOSER LAGARD: script L = e_tri log_(e_tri)(E0 V1 / (E1 V0)), with e_tri > 1 required before numerical evaluation.

If a separately established choice sets the scalar to conventional Euler e, the specialized expression is e ln(E0 V1 / (E1 V0)). This is not evidence that the three-JIG triangulation yields Euler's number.

For the object-only counterpart use e_tri log_(e_tri)(E_incident / E_transmitted); conventional optical depth is ln(E_incident / E_transmitted). Neither is an independent measurement of exported heat. Preserve the R01 energy balance and zero-transmission handling.

The existing canonical area record (shared/eulers_jig_canonical.hpp blob c6c4cff88fe2d9afd7d4d5c9c93871cec214081a) remains distinct from both Euler's number and the unresolved three-JIG triangulation.

STANDARD/1: scope is notation only, counterpoint is conventional e versus an undefined project scalar, text labels retain meaning without color. Algebraic substitution is symbolic; no numerical log implementation, native build or independent PENCE performed. No physical calibration, no new LOT or approved gate. User correction authorizes notation, not numerical substitution or release. RELEASE HOLD.
