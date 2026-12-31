<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR AIRGRAP CENTRIX ROMBUS / ITEM21 author challenge R01

Entry PR #703 branch bleeding/universal-bleed-r01 HEAD f861472994348dcaff65c4907371999c1cf800ea, tree 5c3a32223e21e18daf819b38fa613e05c00b36bf, parent 98fd1aec4654378daa09b7dfab3b22beed610e87. Explicit user authorization: additive BT02-04 LAB ITEM21 only; preserve ITEM01-20, frozen production, inventory and 63 inherited attribution discrepancies. No new acceptance or release.

## Authority and boundaries

[Inventory R03 ITEM21](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be states reflected 24:32:40 AIRGRAP CENTRIX ROMBUS candidate. [Original JIG](../../../shared/somewhatjiggywithitlonga.hpp) 4ea3f8ef4ca463ac77b3b78748e4f5b2d3f35888 defines ORIGIN=(24,32,40,1,true). [JIG R01](../../../shared/BIOFIZZ_QUASTAR_JIG_FREQUENCY_R01.hpp) 874b7a18dcfbc82e169722c770557cd26a53381e preserves the standard profile; [ITEM10](QUASTAR-JIG-ITEM10-R01.md) 097c3ae929abdc097baa64ad086a31d7e95499f1 preserves pole permutations, WEST crosshair and triangle; [ITEM11](QUASTAR-BUTTERFLY-ITEM11-R01.md) ec9e81b40b069674b3977c0abbef48aa9d534d64 preserves the single logical AIRGRAP aperture with unknown physical timing; [ITEM13](QUASTAR-GROUND-SPIKE-ITEM13-R01.md) 1363499f512b2c424d1f10e5731c0dcf97a51cc7 preserves WEST inverted T and separate SPIKE; [PROMIBARB R02](../../../shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp) a8d34c4234be04263aaa2a5c8219dd4891ff8c03; [ITEM20](QUASTAR-XY-COMPLEMENT-ITEM20-R01.md) bbedcda1bd58936350d6435d92265c0b7da4ca64. AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11, STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a, LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No applicable nested AGENTS found. No external code copied.

The ROMBUS is a candidate geometric reference, not a new meaning of the frozen production Aperture, a measured aperture width or physical duration. AIRGRAP retains ITEM11 meaning; exploratory AIRGAP (CORE shadow slot in prospective HexiDeciBite) remains a distinct spelling and concept, relation unapproved. UZUMAKI, PEACH, 901 scoring, Z-PLANE 12:8:4 and Pentagonal-NORP 3Pi remain independent exploratory proposals. No rotation, physical timing, RF configuration, bandwidth, throughput, packet, receiver or FCS claim. No change to frozen WEST GROUND; Cartesian W below is a test-local vertex label, not an actor binding, topology pole assignment or ground-state conversion. Four edge equations and piecewise quadratic reserved exclusively for ITEM22.

## Exact geometric reference

Author-selected Cartesian frame: abstract units, +x east, +y north, origin fixed at CENTRIX O=(0,0), clockwise order N,E,S,W. Reflect the right triangle O,N,E across axes, preserving four distinct vertices, four non-overlapping quadrant interiors, and common CENTRIX. Shared boundaries have zero area. Reflection is coordinate arithmetic only, not a claim of the unspecified PiPi operator.

| Vertex | x | y |
|---|---:|---:|
|N|0|32|
|E|24|0|
|S|0|-32|
|W|-24|0|

N and S are opposite; E and W are opposite. Both diagonals bisect at O, horizontal length 48 and vertical length 64; diagonal dot product zero. Four side squared lengths 24^2+32^2=1600; positive length 40 exactly. Each quadrant triangle has doubled unsigned area 768 and area 384. Sum of four triangle areas =1536; independent diagonal product 48*64/2=1536. Clockwise shoelace signed double area -3072 (reverse order would have +3072 but is not canonical input in this test-local model). No square root or floating approximation required. Text coordinates constitute canonical witness, not the appearance of a renderer.

## Candidate implementation and corpus

[ITEM21 fixture](../../../tests/BIOFIZZ_QUASTAR_AIRGRAP_ROMBUS_ITEM21_R01_test.cpp) blob f43f8bfe507da5550a9fa2145dccbf8f6859b5cf. Test-local project21() validates exact JIG magnitudes, zero CENTRIX, N,E,S,W order, literal signed coordinates, nonzero cycle/protocol and six distinct nonzero declared IDs (JIG, center, four vertices). These source roles, numeric tags and canonical order are author-selected validation controls, not a production API, wire format or a policy of universal ordering. Noncanonical order rejected without sorting or losing provenance. Context IDs may alias source IDs; declared source distinctness does not prove independent observations, identity authentication, authorization or replay protection. Valid witness retains original fields, four squared sides, four positive doubled triangle areas, two diagonals, diagonal dot, signed double area, unsigned-magnitude area, reflection flag and physical_timing_known=false. False retains complete previous witness; stale timing=true is historical state, not fresh evidence. No padding comparison or arithmetic on invalid seeds.

WIDE64 proof: after exact validation coordinates abs<=32, component differences <=64, coordinate products <=1024, side/dot products <=4096 each and sum/difference <=8192, signed area accumulator abs<=8192 (four determinants each abs<=2048); all fit signed W64. Negation only on bounded canonical values or bounded determinants/area, never MIN; divisor 2 nonzero, exact even area; U64 index modulo 4 valid and MAX minus 4..7 bounded. No narrowing, rounding or optimization claim. Independent literal oracle uses exact expected 1600,768,48,64,0,-3072,1536 and flags rather than duplicating the arithmetic. Original JIG constant checked by authored static assertions, not runtime production calls.

Three provenance patterns (baseline, distinct upper-bound IDs, context aliases) and three seeds (empty, prior valid, stale malformed with extreme signed values and timing=true). Order matrix 4^4 ordered selections with repetitions of the four vertices x3x3=2304; 9 canonical true, 2295 false (all other permutations and repeats). Numeric mutation of 13 signed fields: three JIG magnitudes, two CENTRIX components, eight vertex components. Values W64MIN,-40,-33,-32,-31,-25,-24,-23,-1,0,1,23,24,25,31,32,33,39,40,41,W64MAX. 13*21*3*3=2457; 117 exact unchanged-field true, 2340 false. Provenance/role matrix: eight missing IDs, all fifteen unordered source-ID pair collisions, four invalid/wrong role tags for each of four vertices =39 mutations x3x3=351 false. Nine ordered provenance transitions, valid then invalid center then valid, 27 calls (18 true,9 false). Every represented field checked; finite coverage, not exhaustive of all signed or simultaneous corruption. No edge-line or quadratic evaluation.

| Test-local project21() | Calls | Expected true | Expected false |
|---|---:|---:|---:|
| Ordered vertex matrix |2304|9|2295|
| Numeric field matrix |2457|117|2340|
| Provenance and role mutations |351|0|351|
| Retention transitions |27|18|9|
| Total |5139|144|4995|

Author-side exact coordinate/determinant arithmetic and numeric matrix cardinalities independently checked. Three static assertion predicates not runtime receipts. Direct production API occurrences added: 0; original constant read not counted. Cumulative 2613948 direct authored production API occurrences unchanged; 21/37 inventory items. ITEM19-21 separate test-local counts 10737+41928+5139=57804, no inflated production denominator, actual native execution or qualification.

## Attribution and release hold

Entry registry 5c5a8c17c0ac53182571fe3da490c152991f9067; 2361 latest-per-path entries checked, 43 ITEM01-20 rows match. Inherited 63 discrepancies (62 differing tracked blobs, one absent path) unchanged since ITEM19 tree, outside scoped source/policy/gates. Self-hash exclusion remains, sidecar matches root LICENSE. Preserve historical prefix, append actual new identities only. Full canonical notice on both new files; independent PENCE HOLD.

Native Windows MSVC Win32/AMD64 C++20 /Od and /O2 intended; no new std headers, heap, CRT math, POSIX, runtime network, build registration or manual dispatch. Exit 0 expected; 1 entry flags; 2 order matrix; 3 numeric matrix; 4 provenance/role matrix; 5 transition retention; 6 final flags. Text coordinates, names and exit meanings independent of color; native accessibility pending. Native NOT_TESTED, executed 0; CRE/STD/CRT/POSIX closure, PE/COFF/defaultlib/imports/startup/ISA and aggregate 4GiB/4096-page admission unproven. Entry QUADDI NI and DIAERY success, EXCITE failure, Checks and PR-PARITY pending; no reviews returned, combined status empty. Core 18 lots/36 gates HOLD NOT_TESTED/57 edges; independent BR02-01/I and BR02-02/I HOLD; four math, 15 SDC and six supplemental lots unchanged. No production edits, merge, force push or release. Next ITEM22 four edge equations and piecewise quadratic; keep distinct from ITEM21 vertex witness. Failure never becomes policy. RELEASE HOLD.
