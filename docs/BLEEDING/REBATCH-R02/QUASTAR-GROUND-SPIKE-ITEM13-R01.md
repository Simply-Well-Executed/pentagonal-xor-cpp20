<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR WEST GROUND / SPIKE / ITEM13 author challenge R01

Entry PR #703 HEAD 194cf994890e1260d65359a7b408f578bada226d, branch bleeding/universal-bleed-r01. User scope: preserve frozen topology, inverted T aligned on dotted horizontal crosshair, distinct SPIKE reference, reference admission and invalid identifiers, separate newer orientation, additive native MSVC C++20 regression. BT02-04 LAB; no production changes, no new acceptance gate. Frozen inventory R03 5a5833fedc15ee160ac01b381c5e913505b9b4be item13; item14 target sweep and item15 STUMPING/JAMMING separate.

## Drawing and source authority

Frozen PROMIBARB R02 header a8d34c4234be04263aaa2a5c8219dd4891ff8c03 and notes 235442f3abf0734c0c4da29cc8e61bc5f56cef31; HEXIBITE R01 header 1a11eb893267611e7f96d01c474be5b13adcd362; ITEM10 fixture 93ff9789c13f4dbf158887c40e6f10ce73b02af6; ITEM12 fixture f4965b502b1dd68192402a70a89b0409f477a39d. Read at entry.

```text
 WEST                                   
   |                                    
---+---................................. horizontal crosshair
 GROUND
```

The horizontal base of the inverted T is on the dotted horizontal crosshair, not displaced from it; the vertical stem extends upward. SPIKE is a separate reference label, not a replacement glyph or an inferred physical lightning-arrester design. No numeric impedance, voltage, gain, earth-electrode dimension, lightning protection, RF radiation or electrical safety claim. Production Topology stores WEST, crosshair_aligned, and 24:32:40 geometry; it has no renderer. Semantic alignment checked by fixture; visual accessibility and physical verification not tested.

Separate user-designated exploratory orientation: **NORTH BY NORTH BY NORTH-SOUTH-WEST**, 1:1 BUTTERFLY relationship; earlier 325 degrees compass / 125 degrees Cartesian approximate reference, not an exact mapping of the new name. No rotation applied to frozen topology or WEST reference. Not a standard compass name. No orientation field in reviewed Hop/Topology/Reception; no explanation of malformed Duplex gap inferred. User selected BOTH magnitude-only and full canonical contracts as prospective design direction; FCS/CRC, HexiDeciBite S1,S2,0,3,5,7,7,4,6,1,2 with unresolved sign-control fallback, GLINT X/JUMP Y/NOMINAL Z and full-amplitude Z-CLINE remain separate exploratory proposals. No serialization, CRC or phase implementation here; ITEM11 review preserved.

## Three distinct reference namespaces

| Namespace | Declared values | Meaning in reviewed source |
|---|---|---|
| Pole | N=1,S=2,E=3,W=4 | WEST fixed topology output; not a reception state |
| Reference | unknown=0,ground=1,spike=2,stumping=3,jamming_reported=4 | GROUND alone meets logical reference eligibility condition |
| RF Ground | unknown=0,bonding_reported=1,isolation_reported=2 | bonding_reported necessary for REVIEW on balanced non-ESD-event ledger |

Numeric overlap does not authorize conversion between enums. WEST=4 is not jamming_reported=4; SPIKE=2 is not isolation_reported=2. Reference and RF ground are declared independently; known nonzero reference/source IDs are not physical measurements or authentication. Source inspection: admit() rejects unknown reference tag (>4), invalid integrity tag (>2), absent primary source, inappropriate source presence and nonzero ID collisions among reception/reference/integrity. Declared unknown (tag 0) requires source=0; other states require a nonzero source. A structurally accepted non-GROUND record is not eligible, even if frame, BULLSEYE, PROMIBARB and declared integrity pass. It remains a diagnostic witness. Rejected calls retain prior output, which is not a fresh admission. No global identifier uniqueness or replay protection asserted.

## Authored census

Direct admit matrix: ten reference tokens (0..5, 0x100000001,0x100000002,2^63,U64MAX), six integrity tokens (0..3,0x100000002,U64MAX), three primary source tokens (0,34,U64MAX), five reference and five integrity source tokens (0,34,35,36,U64MAX). 4500 combinations. Independent expected relation uses enumerated tag indices, source presence, disjoint singleton masks. Fixed canonical E frame (one dot/unit), BULLSEYE, 90/15 above 5/1. Per matrix 134 structurally true, 4366 false; by accepted reference tag 0..4: 14,30,30,30,30. Twelve local eligible. Three seeds: empty, canonical eligible, deliberately malformed/stale eligible. All represented input and Admission fields checked, not object padding. On rejection retain seed exactly; on success compare independently specified output, including every frame word and payload slot. No extra calls to production encode/decode as oracle.

Integrated evaluate: five logical Reference states x three RF Ground states x three ESD states x three routes (K passive, Ka N/G, Ka N/B) x two balanced ledger modes (passive and powered) =270 calls. Valid source metadata. All expected structurally successful; 30 REVIEW, 150 HOLD, 90 STOP; 54 local admission eligible (GROUND), six final payload eligible, four modeled CAST, 90 passive route calls and zero passive CAST. All retain WEST/alignment, original geometry and unknown physical timing, regardless of reception state. ESD STOP priority independent of logical reference. RF ledger values synthetic: input 1000 or 1300 microjoules; output 800 or 1100 plus 50+100+50. No actual energy measurement. Review does not establish real bonding or safety.

| Family | Calls | Expected structural true | Expected structural false |
|---|---:|---:|---:|
| Direct admit (3 seeds) | 13500 | 402 | 13098 |
| Integrated evaluate | 270 | 270 | 0 |
| Total | 13770 | 672 | 13098 |

36 expected direct eligible and six integrated final eligible are separate scopes, not 42 distinct payloads. Four overlapping constexpr gate anchors excluded. Internal admit/decode/rf/topology calls excluded from direct count. Independently enumerated finite author reference counts, not actual native results, not exhaustive U64 domain or unique repository-input census. Previous item10 geometry and item12 CAST coverage overlaps; no extra inventory denominator or accepted gate.

## WIDE64 and qualification

[Fixture](../../../tests/BIOFIZZ_QUASTAR_GROUND_SPIKE_ITEM13_R01_test.cpp) uses U64 loop indices and literal masks, guarded indices by fixed bounds; shift 63 valid on U64; first+i<=4, modulo 3 nonzero. No arithmetic on malformed seed fields. Synthetic power and energy arithmetic bounded; exact ratio retained. No rounding, narrowing, std headers, heap, new dependency, production registration or workflow modification. MSVC Win32/AMD64 C++20 /Od and /O2 offline; expected exit 0, 1 initial flags, 2 direct matrix, 3 integrated matrix, 4 final flags. Native NOT_TESTED; no compile/run receipt. CRE/STD/CRT/POSIX binary imports/defaultlibs/startup/ISA, actual 4 GiB aggregate/4096-page admission, independent PENCE and assistive checks pending. Text labels supplied separately from drawing. Canonical 0BSD PENNYWORTH attribution appended and checked by blob identity.

Entry PR open/draft/unmerged; no reviews returned, two successful, two pending and one failed EXCITE workflow. No manual dispatch/rerun. Preserve frozen 37-item inventory, 18 core lots/36 gates/57 edges, four math lots, 15 SDC lots, six BT02 supplements, historical receipts. Item14 next. BR02-01/I and BR02-02/I HOLD. Chosen, never assumed. RELEASE HOLD.
