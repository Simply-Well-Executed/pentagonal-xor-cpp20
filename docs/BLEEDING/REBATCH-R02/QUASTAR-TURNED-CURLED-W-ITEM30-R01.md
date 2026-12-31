<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR turned/curled W coefficient / ITEM30 author challenge R01

Entry PR #703 branch bleeding/universal-bleed-r01 HEAD d9ad77f30cd9b2351e9e2b309ffa74a6db325da8, tree e4bdc28e0cf432e3bbdc4ec0d07b4dc4d72e77f3, parent 9799e97384ff1daba3d6f5bd1bf02825a78ff5ba. Explicit user authorization: additive BT02-04 LAB ITEM30 only. Preserve ITEM01-29, frozen production, inventory and 63 inherited attribution discrepancies. No new acceptance or release.

## Authority and exact notation

[Inventory R03 ITEM30](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be records "turned/curled W coefficient" and states exact symbol and semantics require confirmation; do not conflate current with geometric variable. Readback establishes the inventory's literal W is U+0057 LATIN CAPITAL LETTER W. It does not establish the intended original glyph, coefficient identity, dimension, value, formula or physical mechanism. No replacement by lowercase w, omega, capital omega, OHM SIGN, fullwidth or mathematical styled W. No normalization, case folding or visual equivalence. The C++ alias W in frozen [PROMIBARB R02](../../../shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp) a8d34c4234be04263aaa2a5c8219dd4891ff8c03 is a type alias, not the unresolved coefficient.

[ITEM28](QUASTAR-UZUMAKI-SPRINGCOIL-ITEM28-R01.md) dce791061b4c332bee1dc87c73c5ea52010f4d40 and [ITEM29](QUASTAR-COIL-DIMENSIONS-ITEM29-R01.md) d63c9a4a3b4885a9f015ee7e270b984953b41a40 remain independent; no association of W with radius, pitch, phase or scaling. [ITEM24](QUASTAR-BIPOLAR-TORSION-ITEM24-R01.md) aa7e3de3fbd9d0b5647f2cd29e7a46753e2f6c9f and [ITEM27](QUASTAR-EXACT-QUARTER-ITEM27-R01.md) 477d0cd34d3225d4facd3ce4b36bef0aa25a595a unchanged. AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11, STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a, LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No applicable nested AGENTS; no external code copied.

## Candidate distinctions and dimensional constraints

Comparison quantities below are reference concepts, not proposed equations for W. Turned and curled are documentary words with no defined operator here. Turn angle concerns orientation change; winding count concerns turns relative to a specified convention; curvature describes bending of a regular curve; Frenet torsion describes signed departure from planar bending when defined. Neither the words nor equal dimensions determine an identity. A planar circle can have positive curvature and zero torsion; a full turn can restore angular orientation while changing accumulated winding count. Vector-calculus curl is a distinct operator on a vector field, not a synonym for a curled geometric curve; no such field or operator is provided.

| Comparison quantity | Dimension (reference only) | Distinction |
|---|---|---|
| Turn angle | Dimensionless, radians convention | Not winding count |
| Winding count | Dimensionless count | Not angular frequency |
| Curvature | Inverse length | Not torsion |
| Frenet torsion | Inverse length | Not mechanical torque |
| Electric current | Current (ampere) | Not watts |
| Power | Mass length squared per time cubed (watt) | Not current |
| Angular frequency | Inverse time, rad/s convention | Not winding count |
| Project-local W | Unknown | No assignment made |

No formula for W is available to dimensionally check; compatibility of future expressions would require definitions of operands and result. No coefficient value, arithmetic, physical calibration, anatomical interpretation, self-winding mechanism, gain or performance asserted. Even matching dimensions are necessary only where a defined equation requires them; they do not prove equality. ITEM31 COIL/FOIL sensitivity remains reserved.

## Test-local documentary witness

[ITEM30 fixture](../../../tests/BIOFIZZ_QUASTAR_TURNED_CURLED_W_ITEM30_R01_test.cpp) blob 0e1c0e22fa62b0fbeb7fd49347627e24fcc61efb. Anonymous namespace project30() preserves one raw unsigned WIDE64 scalar tag and independent basis, word, comparison and provenance tags. This is an author-selected documentary schema, not a Unicode parser, glyph identifier, normalization engine, new operator or production API. Inventory basis requires the exact U+0057 literal; an unconfirmed-report basis may preserve another Unicode scalar without adopting it. The 0 tag denotes absent notation in that basis (not a recorded U+0000 character). Other values are accepted structurally only within scalar range 1..10FFFF excluding D800..DFFF; this does not establish that a scalar is a valid coefficient symbol, assigned character, renderable glyph or authorized notation. Supplementary, private-use and noncharacter boundary controls deliberately challenge scalar bounds. Multi-code-point notation, original source byte strings and renderer behavior are outside this fixture; preserve source inventory unchanged. No alternate glyph is inferred from source.

Word tags unspecified/turned/curled preserve vocabulary separately from comparison tag; each is a local fixture enum, not an operator definition. Comparison dimension refers ONLY to the separately selected reference quantity, not W. On every structurally true call all five coefficient-symbol, coefficient-dimension, coefficient-value, formula and mechanism confirmation/availability flags remain false. A document literal is not confirmation of intended coefficient identity; a candidate comparison is not evidence that W equals that quantity. No scalar-valued coefficient field exists. A valid unknown is not numerical zero or NORP NULL. Malformed report returns false and retains every represented prior field, even deliberately stale true flags; successful replacement resets them. Caller must honor structural status. Nonzero cycle/protocol/notation/comparison source IDs required, distinct two source IDs; context aliases permitted. These local IDs are not authentication, independence or proof that a source asserts a definition. No padding comparison.

WIDE64: all new numeric operations are bounded unsigned enum/code-point comparisons, constant provenance offsets <=3 and corpus counters; no coefficient computation, signed multiplication, division, remainder, float, rounding or narrowing. Literal dimension table indexed only after valid comparison tag. No new runtime text rendering or Unicode normalization. Independent author-side scalar validity check and inventory code-point readback, not native execution.

## Frozen finite corpus

Fifteen scalar/absence tags: 0,0057,0077,03A9,03C9,2126,FF37,1D416,D7FF,D800,DFFF,E000,10FFFF,110000,U64MAX (code points hexadecimal except U64MAX). Eleven valid scalar/absence controls; four malformed scalar values. Five basis tags 0,1,2,3,U64MAX; six word tags 0,1,2,3,4,U64MAX; ten comparison tags 0..8,U64MAX; eight provenance patterns baseline, distinct upper IDs, context aliases, four missing IDs, duplicate sources; three seeds empty, prior valid, malformed stale all-confirmed. 15*5*6*10*8*3=108000 projections,2592 true,105408 false. True:216 exact inventory literals,216 unconfirmed absent notation,2160 unconfirmed scalar reports. No confirmed coefficient values or formulas. Finite corpus not all Unicode text, all integer combinations or simultaneous corruption.

Comparison independence: two bases x3 word tags x3 provenance x8 successive comparisons=144 true. Exact inventory letter and unconfirmed report remain distinct even when scalar matches. Nine six-call retention sequences: inventory literal -> mismatched inventory omega reject -> unconfirmed omega with angular-frequency comparison -> unconfirmed absent notation -> surrogate reject -> restored inventory literal. 54 calls,36 true,18 false. Every represented field checked against independent literal table or prior witness. Native execution 0.

| Test-local project30() | Calls | Expected true | Expected false |
|---|---:|---:|---:|
| Scalar/basis/word/comparison/provenance matrix |108000|2592|105408|
| Comparison independence |144|144|0|
| Retention transitions |54|36|18|
| Total |108198|2772|105426|

Compile-time assertions excluded; no nested helper counts. Direct production API occurrences added 0; cumulative 2613948 unchanged. 30/37 inventory items authored. ITEM19-30 primary candidate occurrences 1715891+108198=1824089; separately counted ITEM27 inverse 5382 and ITEM29 inverse 156264 unchanged, combined selected top-level count 1985735. All expected dispositions are documentary structural outcomes, not measured physical observations or qualification receipts.

## Attribution and qualification

Entry registry 3f5ba7014a26ff02d350335a53a39dfdc4efb9b3; 2379 latest-per-path entries checked, 61 ITEM01-29 scoped rows match. Inherited 63 discrepancies (62 differing tracked blobs, one absent path) unchanged since ITEM28 tree, outside scoped source/policy/gates. Historical prefix verified; self-hash exclusion remains; sidecar matches root LICENSE. Append actual new identities only; full canonical notice on both files. Independent PENCE HOLD.

Native Windows MSVC Win32/AMD64 C++20 /Od and /O2 intended. No new std headers, heap, CRT math, POSIX, runtime network, build registration or manual dispatch. Exit 0 expected; 1 entry flags; 2 matrix; 3 independence; 4 transitions; 5 final flags. Text code-point labels and exit meanings independent of color; native accessibility pending. Native NOT_TESTED; CRE/STD/CRT/POSIX closure, PE/COFF/defaultlib/imports/startup/ISA and aggregate 4GiB/4096-page admission unproven. Entry QUADDI NI and DIAERY success, EXCITE failure, Checks and PR-PARITY pending; no reviews and combined status empty. Core 18 lots/36 gates HOLD NOT_TESTED/57 edges; independent BR02-01/I and BR02-02/I HOLD; four math, 15 SDC and six supplemental lots unchanged. Preserve all prior models, exploratory names and ITEM37 synthetic record independently. No production edits, force push, merge or release. Next ITEM31 COIL/FOIL sensitivity: geometric circle area pi*c^2 distinct from elastic and sensory response; no physical calibration. Failure never becomes policy. RELEASE HOLD.
