<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# CRADLE R16 design checkpoint: VISTA / ThetaGammaSigma / ARC
SPDX-License-Identifier: 0BSD
RELEASE HOLD. Design record only, no numerical FASTPI implementation or native execution. Verified initial PR454 HEAD 8d68174a9cd57c6da431476559daf72352a9f563; branch milletstoned/application-r01; open draft unmerged. Initial PR updated_at 2026-12-24T09:02:03+00:00 UTC ZULU metadata.

## User-defined route labels (exploratory mathematical model)
JEWLAS^4 is ODD; JEWLAS^5 is EVEN in the user's routing nomenclature. Preserve these labels separately from standard polynomial parity: fourth powers are even functions, fifth powers are odd functions, and integer value parity depends on the operand. Do not change R15 signed quintic or quartic arithmetic. Earlier route notation remains historical; current proposed literal is:
```text
1D=====7D=13X=16D
```
| Station | View label | User's directional instruction |
|---|---|---|
| 1D | Vista^23 | Look up |
| 7D | Vista^6 or PiPi | Look in both directions |
| 13X | Vista^4 | Look down; do not look behind |
| 16D | FASTPI | Supine route; sphere area with radius ThetaGammaSigma; ARC Z-clipping of 13X complexity |
These are logical stations and project-local names, not verified physical dimensions, exponent operations or camera matrices. CENTRIX remains SLIPLIDINGLONGA; no implicit changes to R15 wire or five-lane evidence. The user distinguishes FASTPI/supine from LONGPI/alpine. Retrieved prior FASTPI expression 3-3*sin(theta) was an assistant candidate, not a verified numerical definition or certified approximation of mathematical pi. Do not substitute it into sphere area. Existing VISTA23 discussion in docs/SILVERLINE/V01_06_TETRIS_NORP.md treats its general numerical semantics as unresolved. ISOLATED_PIPI (shared/ISOLATED_PIPI.hpp blob cea8e93fb62dc0c1976a5694c5b9d059fa834970) has a reversible local swap, not mathematical pi multiplication; whether that implementation supplies the 7D PiPi route is unresolved.

## Established geometry; proposed ARC witness
Let r=ThetaGammaSigma be a separately supplied positive length. Its numeric value, units and derivation are not yet defined. In ordinary Euclidean three-dimensional geometry, sphere surface area is A=4*pi*r^2. Keep the exact symbolic coefficient 4*r^2 and mathematical pi separate from the FASTPI route. A sphere centered at the origin satisfies x^2+y^2+z^2=r^2. For an explicitly supplied plane z=c with |c|<=r, cross-section radius squared rho^2=r^2-c^2; section is a circle (point at tangency). ARC of angle alpha radians has length rho*alpha, provided the arc and angle are defined. Upper cap z>=c has surface area 2*pi*r*(r-c); lower cap z<=c has area 2*pi*r*(r+c); their sum is the original sphere area. Cap and arc are distinct objects. Outside-plane behavior and retained side must be specified before implementation; no automatic inference of sign or direction from route labels.
Synthetic exact witness only: r=3, c=2 (same arbitrary length units), rho^2=5, sphere area=36*pi, upper cap=6*pi, lower cap=30*pi. No numerical ThetaGammaSigma value asserted.
A candidate Z-clipping policy suppresses only the unselected display/processing route while retaining source observations, provenance and HAZARD. This is not deletion, proof of reduction of mathematical chaos, a validated camera clipping implementation, or a geometric result about thirteen-dimensional physical space. Exact retained side, coordinate frame, ARC operator and FASTPI input/output contract remain to be defined. Keep independently computed symbolic sphere/cap area separate from quartic and quintic Pwhole; their units differ. If FASTPI is subsequently established to supply certified pi bounds L,U, area bounds are 4*r^2*L <= A <= 4*r^2*U. Existing FLAWLESS.PI (shared/FLAWLESS.hpp blob 8cf7f25275d28dd52372a9b608c5251898ad4417) offers rational pi interval source for separate comparison, not proof of FASTPI or independent observation.

## Custody and qualification
No numeric kernel, protocol or experimental fixture changed. Historical R13-R15, HAZARD, GOLDENLOCK 68%, 4096-byte pages, aggregate 4 GiB requirement, HAODA frozen schema, LOT41-44, PR453 and HYPERNION acceptance denominator preserved. New documentation embeds root LICENSE; PENCE and independent review remain HOLD. Native MSVC/CTest NOT_TESTED; no fabricated receipts or release approval. Accessibility: text route and equations retained without reliance on color. Next proposed qualification: specify ThetaGammaSigma units/radius, exact Vista/PiPi and FASTPI semantics, explicit ARC clip frame and retained side; construct independent rational/symbolic oracle, reject malformed radius/plane and preserve unclipped data, qualify on approved native offline MSVC C++20. RELEASE HOLD.
