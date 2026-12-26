<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# CRADLE R18: wide SLIPSLIDINGLONGA sphere and corrected BASE pairing
SPDX-License-Identifier: 0BSD
RELEASE HOLD. Initial verified PR454 HEAD c96d4463d71249a85145068e10265cd4a895fd87; branch milletstoned/application-r01, open draft unmerged. Parent PR metadata 2026-12-24T09:26:30+00:00 UTC ZULU, not execution time.

## Correction and source custody
R17 display grammar had a 160-digit ceiling; the user's exact 277-digit negative integer was rejected by that grammar. This is a confirmed display/input defect, not an observed native arithmetic overflow. R17 finite sphere template also used equal input/output limb capacity and did not route through R15 guard packing. Preserve R17 as historical, not current pairing authority. New R18 additive path uses R15 CENTRIX PACK, GLINTING/GLIZZING roundtrip and INFINITI_RATIONAL checked limbs. No changes to R15 or R17 files.
User correction, authoritative for this exploratory logical pairing: 1<->7, 2<->8, 3<->3, 9<->9, 4<->10, 5<->6. One-based involution [7,8,3,10,6,5,1,2,9,4]. Four two-cycles, two fixed points, covers all ten exactly once, P(P(i))=i. Do not substitute R17 affine mirror 11-i or require a common pair sum. Pairing specifies identities only; no newly inferred geometric or numerical constraints. FATHOM and HYPERNOVA numerical derivations remain exploratory pending user specification.

## Wide sphere
Decimal ASCII span parser accepts signed integer, positive-denominator fraction or tagged +/-infinity. No fixed decimal-digit grammar limit; caller chooses N source limbs (1..160), limited by inherited R15 PACK maximum 321 limbs. No silent truncation; syntax/capacity/guard statuses distinct; prior output preserved on failure. Raw exact source string retained in regression fixture; parser preserves unreduced values and normalizes negative zero, not lexical spelling. Radius magnitude and signed source separately bound to guard tags. Input n/d has |n|,d < 2^(32N); output M=2N+1 limbs. Whole coefficient 4n^2/d^2; cap coefficients 2n^2(100-p)/(100d^2) and 2n^2(100+p)/(100d^2); cross-section squared n^2(10000-p^2)/(10000d^2), integer p in [-100,100]. All intermediate magnitudes <2^(64N+14), capacity 64N+32 bits. Preserve unreduced ratio and symbolic mathematical pi. Existing 512-bit positional block transport with domain/sign/index tags and canary/digest; digest is not authentication. Limit status has no finite ARC or packed finite witnesses. No arbitrary 20 radius or 160-digit display limit in this native candidate; finite profile/memory limits explicitly retained. No claim of dynamic heap growth, unlimited precision, verified FASTPI or actual renderer integration.

## Regression
Exact user input is stored verbatim in CRADLE_SPHERE_R18.cpp: 277 decimal digits, 920 magnitude bits, 29 source limbs. Exact coefficient 4r^2 has 555 decimal digits, 1842 significant bits, 58 significant limbs. Derived profile MODEL<29> uses 59 result limbs (1888 bits), four significant guarded blocks with widths 512,512,512,384; fourth carries 306 significant bits. Negative sign remains separately preserved. At user slider p=100, upper cap and ARC squared are zero, entire lower cap equals whole. Exact source/area limb constants generated with independent integer arithmetic, not native execution. Fifteen numbered runtime failure conditions plus all ten partner mappings, invalid index and involution static assertion authored. Includes invalid input, small profile capacity rejection, sign corruption, block corruption, fractional case and both infinity limits.

| Artifact | Commit | Exact readback blob |
|---|---|---|
| shared/DONBASS_SLIPSLIDINGLONGA_SPHERE_R18.hpp | da22fa9b455f240ed667d0dd857560a0da3a9d06 | 91e994b6ddcd44cb9a35f0c304f29ce3b4b68ae3 |
| CRADLE_SPHERE_R18.cpp | e49a0b6facb65c15c151cbed405eaa4c97ebbde0 | a9386c09ed4028e61c49b4373d018b54cbcd725f |
| CMake append | 268c103380558d30a90e7c3e741f9f9d3ed55bc1 | e93c924dc1995583e4172b9ec765f60742314209 |

Native MSVC/CTest NOT_TESTED; approved offline MSVC C++20 pinned CMake/CTest 3.30.0 required for milestone milletstoned_cradle_sphere_r18 and historical regressions. Exact readback only; no fabricated receipts. No new workflows/alternate compiler. Root notice retained; PENCE and independent review pending. Aggregate 4 GiB memory admission not proven. Accessibility: textual pairing and exact numeric results separate from diagram. Preserve R01-R17, LOT41-44, PR453, HYPERNION denominator, GOLDENLOCK 68%, HAODA, HAZARD and CRADLE 0/6 accepted. RELEASE HOLD.
