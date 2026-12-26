<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# CRADLE R19: SLIPSLIDINGLONGA presentation / Z-CLINE cable route
SPDX-License-Identifier: 0BSD
RELEASE HOLD. Initial verified PR454 HEAD 46159cb554a7f05bc20cd74bf71570ff69d840df; branch milletstoned/application-r01, open draft unmerged. Parent PR metadata 2026-12-24T09:36:04+00:00 UTC ZULU, not test time.

## User-reported overflow and corrective route
R18 interactive view still reported overflow with the same signed 277-digit input and clip=100. Do not erase this failure or infer a native arithmetic overflow. The precise user-client exception is not observable; R18 presentation used BigInt and a generic catch, distinct from the unexecuted native R18 source. R19 standalone local HTML instead accepts the full number as text, accumulates dynamic unsigned 16-bit limbs, computes products with carry, and emits decimal strings. No whole-input Number or BigInt conversion in the presentation function. Every inner product plus carry and prior limb <= (65535)^2+2*65535=4294967295; scalar factors <=10000. JS Number represents these integers exactly. The checksum intentionally uses existing 32-bit modular FNV-style arithmetic. No arbitrary 160-digit input cutoff. Finite browser memory and positional tag capacity (65536 blocks) remain; no claim of unlimited inputs, dynamic native heap allocation or 4 GiB aggregate admission.

The browser model derives guarded 512-bit blocks by pairing 16-bit limbs into 32-bit words, selects lossless supported widths and verifies field/sign/index tag, canaries, digest, zero high limbs and exact reconstruction. This is a separate browser adaptation of R15/R18 transport, not an execution of native GLINTING or GLIZZING, authentication or durable custody. R18 native model and all historical source remain unchanged. Symbolic pi, exact raw fractions, both caps and ARC squared retained; cap conservation checked. Infinity is tagged as a limit, no finite ARC. No network dependency; CSP restricts external resources. Guard capacity is a local format limit, not a universal mathematical bound.

## Z-CLINE cable topology
User instruction: BASE1 and BASE4 twist into route label BASE1; BASE2 and BASE5 complete the Z-CLINE shape; self-pairing ends twirl to provide conceptual cable bridge tension, not chromosome/reproductive analogy. Preserve distinct source records. Adopt proposed mirrored route using R18 partner map for non-anchor stations: BASE7 and BASE10 twist into label BASE7; BASE8 and BASE6 complete the opposite Z-CLINE. BASE3 and BASE9 are independent anchor roles at opposite ends. Crucial distinction: identity pairing fixes each of 3 and 9; side reflection exchanges their positions only, not their self-pairing. Initial R19 header incorrectly used the identity partner map for the anchor in its side reflection; corrected before qualification, initial commit retained. Both side structures together cover each of the ten BASE identities once; route labels refer back to their input rather than making an eleventh identity. No implied physical forces, torque, dimensions, material properties, biological claims or verified mechanical bridge design. Placement, twist handedness and exact geometric Z-CLINE path still exploratory. No change to FATHOM values or historical HYPERNOVA arithmetic.

## Actual and pending evidence
Pure JavaScript calculation function executed in isolated JS evaluation, compared to separate BigInt oracle for all 201 integer clip positions -100..100 on user's exact input, plus six checks: 920/1842 bits and 512/512/512/384 widths, fraction, negative zero, negative infinity, zero denominator, 1001-digit radius. 207/207 checks passed; 1001-digit radius produced a 2001-digit area coefficient. The exact HTML source was read back and a local copy matched Git blob 07487c5ee9a60cd2c54fac1c0fb9588381293aae. This is an actual computation receipt for JS function only. Local headless Chromium 144.0.7559.96 attempt at opening exact HTML returned timeout exit 124, empty DOM output and DBus diagnostics; no browser DOM success or definitive cause asserted. No claim of user's client fixed or full browser qualification. No native MSVC/CTest run. Native route static assertions, negative fixtures and 5 runtime return conditions authored only.

| Artifact | Commit | Exact readback blob |
|---|---|---|
| CRADLE_ZCLINE_R19.html | 6720d43a27774e282f8c532fb1b6bf9143ebc480 | 07487c5ee9a60cd2c54fac1c0fb9588381293aae |
| initial logical bridge header | d787ecf4c4e208c3af11148142754700c1c83a2a | 22b2c3c4fda79ad43c8caa1eb66da54c0b3c1798 |
| independent anchor-role correction | 63707cd19e8397fdd9271f46635e70bff194acfa | ef9c6c6d2d116fbc979b2c3741b972b58a6a146d |
| CRADLE_ZCLINE_R19.cpp | 13773cd241d0b0b60e9745cd8f2102aaf0e579f5 | 3a7d28295fa737bc406a13b12aa9cdff8a57d489 |
| CMake append | 255c6b5e5ab69b47b29d58f0334e78cfcc81d4a5 | 02ed0410e573eac34b37c1deabb930c64f6207d0 |

Next qualification: actual offline browser on intended user host; preserve exact error if failure; approved offline native MSVC C++20 with CMake/CTest 3.30.0 for milletstoned_cradle_zcline_r19, sphere R18 and prior fixtures. Native execution NOT_TESTED, PENCE/rights and independent review HOLD, no new alternate compiler/workflow. Root license embedded; attribution separate. Accessibility: text route, labels, status and full exact decimal independent of color. Preserve HAZARD, GOLDENLOCK 68%, HAODA, R01–R18, LOT41–44, PR453, HYPERNION denominator and CRADLE 0/6 accepted. User authorizes correction not release. RELEASE HOLD.
