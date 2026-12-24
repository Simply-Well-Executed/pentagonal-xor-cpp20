<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# CRADLE R14: SLIPSLIDINGFLAWLESSLONGA / Buf33
SPDX-License-Identifier: 0BSD
RELEASE HOLD. Initial verified PR454 HEAD d934b03bc79a5f51b4b611f4d190cac9047fedda; branch milletstoned/application-r01, open draft unmerged. Parent PR metadata 2026-12-24T08:51:21+00:00 UTC ZULU, not execution timestamp. R13 and older fixtures unchanged; CMake append only.

## Source provenance and scope
Exact historical literal SLIPSLIDINGFLAWLESSLONGA not located in searched default-branch sources or recovered context. This is an explicitly new composition of existing SLIPSLIDINGTOOLONG (shared/slipslidingtoolong.hpp blob 3efe878c0a76823290a8852e27f34241f54700bf), FLAWLESS exact rational alias (shared/FLAWLESS.hpp blob 8cf7f25275d28dd52372a9b608c5251898ad4417) and checked INFINITI_RATIONAL (shared/INFINITI_RATIONAL.hpp blob ead50a84c9a5d5fdd7b264cbca36709cc20d0d10). Does not run the FLAWLESS pi algorithm, replace legacy LONGA types, or qualify FASTPI. Preserve R13 DONBASS_BUF33.hpp blob 13d8968da713687c3515a999f8bc90ccc725b3bf; use additive namespace SWE::DONBASS::BUF33::WIDE_R14. Full signed 64-bit source operands are an extended mathematical domain, not authorization to enlarge the physical or maintained DONBASS display domain.

## Exact arithmetic proof and limitations
Given signed 64-bit operands x,y, n=x+y is evaluated as sign and separate unsigned magnitude in limbs, including LLONG_MIN; |n| <= 2^64. Each n^2 <= 2^128 and n^4 <= 2^256. Pwhole numerator sum(n^4) <= 3*2^256 < 2^258, denominator 16. Quadratic numerator sum(n^2) <= 3*2^128; cousin denominator sum(n^2)+4 < 2^130; cousin magnitude numerator <= 2^65. All fit 384-bit (12 x 32-bit) arithmetic without lost carries. Per-limb multiplication plus two 32-bit addends <= (2^32-1)^2+2*(2^32-1)=2^64-1. Existing add/mul check capacity before output commit. Existing subtraction uses defined unsigned borrow arithmetic; transport checksum intentionally modular; these are not numerical loss. No float, narrowing loss, saturation, heap or standard headers. No claim of limitless precision: other polynomials/input types require a fresh bound. Width exhaustion or invalid guards reject; no silent truncation.

Each numerator and denominator is separately packed from 384 bits down to smallest supported lossless width, expanded and compared to original guard-bearing register. Exact raw rational retained (no rounding or normalization). Sign bound to numerator tag; denominator tag distinct. Canaries/digest and equality detect inconsistent duplicate records but do not authenticate origin, prove observation or establish durable storage. Source operands retained. No HAZARD clear or acceptance promotion. Historical Pwhole fixture 9587/16=599.1875, quadratic 155/4; full negative endpoint yields numerator 3*2^256 and width 384. And3y derived from same guarded cousin column, not a second numerical authority. No changes to HAODA schema or GOLDENLOCK.

## Commits and source evidence
| Artifact | Commit | Readback blob |
|---|---|---|
| wide header initial | a5cc15921f20933d0aae714bd828fc6c5d654b88 | 8678e242f95f5c8200cc1aa5f2b9e19276651123 |
| fixture initial | 74a01ba582d1ffcd40f0723afd490166c3c6387e | eb8c5842a328fbe5389b0b4c0b3c06df5437598f |
| header sign tag refinement | 48b97dc5fb1fdec67dfc46153f24c7d5db2b55e6 | 2b1f0a498ed11c56bd4e569341f626b816f3bce7 |
| fixture sign mismatch refinement | 2588e89d1c649ef719c5327fda0872f88cb996b9 | a9b77e81449ea25cca082deb6a1950b7a9a897e5 |
| CMake append | aa848c5dc8276850914ca1e98d87c5c018d01d34 | 6344b1a6b3102a53d8359658c86f4745735040f6 |

Exact connector readback verified each change; original R13 CMake prefix retained. Seventeen numbered fixture conditions authored: original constants, LLONG_MIN, LLONG_MAX, mixed signs, old bounds, zero, width selection, malformed rational, corrupted guard, sign mismatch and checked capacity rejection without output mutation. Endpoint constants calculated analytically with separate integer arithmetic, not native test receipts. Source assertions in inherited headers are unexecuted here. Native MSVC/CTest NOT_TESTED; independent review, PENCE/rights review, runtime aggregate 4 GiB, and acceptance HOLD. New first-party files carry root LICENSE notice. Accessibility: exact values and limits text documented, no color-only status. No rendering changes, no workflows, no external dependency or alternative compiler. Explicit user request authorizes additive engineering, not release. Run milletstoned_cradle_buf33_r14 and historical fixtures in authorized offline Windows MSVC C++20 with pinned CMake/CTest 3.30.0; capture actual versions, HEAD, logs, exit and UTC ZULU. Preserve LOT41–44, PR453, HYPERNION denominators and CRADLE 0/6 accepted. GOLDENLOCK 68%, release HOLD.
