<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR AIRGRAP ROMBUS edge equations and piecewise quadratic / ITEM22 author challenge R01

Entry PR #703 branch bleeding/universal-bleed-r01 HEAD a204b24396c95ad1493a94fca1354c18065ef743, tree f8816b007260b0e0407e5ef1d6c1b5f3a03de142, parent f861472994348dcaff65c4907371999c1cf800ea. Explicit user authorization: additive BT02-04 LAB ITEM22 only. Preserve ITEM01-21, all frozen production, inventory and 63 inherited attribution discrepancies. No new acceptance or release.

## Authority and scope

[Inventory R03 ITEM22](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be supplies the absolute-value boundary and candidate quadratic with x-domain restriction. [ITEM21](QUASTAR-AIRGRAP-ROMBUS-ITEM21-R01.md) c7887b2cc637b953b3949815447bf74bc35c5b8c and fixture f43f8bfe507da5550a9fa2145dccbf8f6859b5cf establish the author-side Cartesian reference N=(0,32), E=(24,0), S=(0,-32), W=(-24,0), CENTRIX=(0,0), abstract units. Original [JIG](../../../shared/somewhatjiggywithitlonga.hpp) 4ea3f8ef4ca463ac77b3b78748e4f5b2d3f35888, frozen [PROMIBARB R02](../../../shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp) a8d34c4234be04263aaa2a5c8219dd4891ff8c03. AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11, STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a, LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No applicable nested AGENTS; no external code copied. ITEM21 vertex/area fixture not repeated. AIRGRAP remains the frozen logical aperture, not a physical width or duration; exploratory AIRGAP, UZUMAKI, PEACH, 901, Z-PLANE 12:8:4 and Pentagonal-NORP 3Pi remain separate. ITEM19 profile labels and ITEM20 complement candidate unchanged. Upper/Lower-Qubyte reserved for ITEM23.

## Exact edge contract and counterexample

| Segment | Signed supporting line | Restricted signs |
|---|---|---|
|NE|4x+3y=96|x>=0,y>=0|
|NW|-4x+3y=96|x<=0,y>=0|
|SW|-4x-3y=96|x<=0,y<=0|
|SE|4x-3y=96|x>=0,y<=0|

The closed boundary is L=4 abs(x)+3 abs(y)-96=0. Supporting lines alone are not finite segments. Sign restrictions imply abs(x)<=24 and abs(y)<=32 on these segments. Vertices belong to two adjacent segments (mask N=3,E=9,S=12,W=6, with NE/NW/SW/SE bits 1/2/4/8). Nonvertex boundary belongs to exactly one segment. CENTRIX is interior, not a vertex or boundary point; it is separately labeled center. L<0 interior (including center); L>0 exterior. These are geometric categories, not R12 BULLSEYE/BULLHORN, TONAR eligibility or a new payload admission policy.

Rearrange 3 abs(y)=96-4 abs(x). The right side must be nonnegative, hence abs(x)<=24. Squaring gives Q=9y^2-16x^2+768 abs(x)-9216=0. This is a piecewise quadratic representation of the same straight segments under restriction, not a curved boundary. Factor Q=(3 abs(y)+4 abs(x)-96)*(3 abs(y)+96-4 abs(x)). First factor L; second may vanish outside domain. Q=0 AND abs(x)<=24 iff L=0; abs(y)<=32 follows but is retained as a separate diagnostic. Without restriction Q=0 also includes four exterior rays (with endpoints shared at E/W, which are legitimate vertices). Example (27,4): Q=0, L=24, outside domain; (-27,+/-4) and (27,-4) likewise. Even restricting abs(y)<=32 alone does not remove these counterexamples. No root is discarded from diagnostic evidence merely because it is not boundary membership.

## Rational witness and arithmetic envelope

[ITEM22 fixture](../../../tests/BIOFIZZ_QUASTAR_ROMBUS_QUADRATIC_ITEM22_R01_test.cpp) blob 96080680ed74ebe649bb17008b5759822e0b1b20. Test-local project22() receives raw integers X,Y,D representing x=X/D,y=Y/D, D positive. Common denominator representation and cap B=10000000 on abs(X),abs(Y),D are author-selected arithmetic controls, not geometric domain restrictions or production policy. No normalization: equivalent representations retain original numerator/denominator and provenance. Nonzero cycle/protocol, distinct nonzero geometry_source/point_source required; context aliases allowed, no global source independence, authentication or replay claims. Malformed input false before any arithmetic; full prior represented output retained even if stale flags are true. Structurally valid exterior/extraneous observations return true with boundary false and diagnostic flags; no fresh payload admission. Raw linear numerator Ld=4 abs(X)+3 abs(Y)-96D, quadratic numerator Qd=9Y^2-16X^2+768 abs(X)D-9216D^2, denominators D and D^2 respectively. Four signed residuals, factors, mask, x/y restriction flags, location and originals retained. Exact zero residual not NORP NULL. Compare represented fields, not padding.

WIDE64 proof: validate before abs or negation; no signed MIN negation. abs(X),abs(Y),D<=B, D>=1. Each expanded term bounded by coefficient*B^2; sum of absolute term bounds <=10009B^2. Factor left in [-96B,7B], right in [-4B,99B]; product magnitude <=9504B^2. Conservative common bound 10121B^2=1012100000000000000 < signed W64MAX 9223372036854775807; authored division-form static assertion avoids overflow in its guard. Signed edge and linear terms <=103B by triangle inequality; domain products <=32B. D^2<=B^2. No narrowing, floating point, rounding, normalization, runtime division or modulo in new numeric evaluation. Independent oracle uses max of four signed supporting lines, explicit bounded segments, half-plane interior and factored polynomial instead of candidate expanded Q. No production optimization claim.

## Frozen finite corpus

Lattice D=1,2,3; X=-40D..40D, Y=-48D..48D inclusive, three provenance patterns (baseline, upper distinct IDs, context aliases), three seeds (empty, prior vertex, malformed stale extreme values/flags). 108579 raw triples, 977211 candidate calls. Independent author-side integer enumeration checked segment union, factor identity and restricted equivalence for every raw triple; counts before provenance/seed replication: center 3, other interior 21408, nonvertex edge 180, vertex 12, exterior 86976 (including 124 extraneous quadratic zeros). Total Q zeros 316; restricted boundary 192. After replication: 1116 extraneous zero cases, 1728 boundary, 2844 unrestricted Q zeros. These are overlapping representations of rational points, not unique coordinates, physical probabilities or native receipts.

21 literal cases x3x3=189, covering all vertices, all edges, four reflected exterior rays, fractional boundary and extraneous points, center, interior/exterior, axis restrictions, extreme valid arithmetic coordinates. All literal dispositions independently checked with BigInt. Numeric mutation: 3 fields x9 values (W64MIN,-B-1,-B,-1,0,1,B,B+1,W64MAX), plus five provenance mutations (four missing IDs, duplicate geometry/point source), x3x3=288, 108 true,180 false. Nine provenance-pair transitions edge -> malformed denominator -> extraneous exterior, 27 calls (18 true,9 false). Lattice finite, not exhaustive all rational numbers or simultaneous malformed combinations. No ITEM21 side/area repetition.

| Test-local project22() | Calls | Expected true | Expected false |
|---|---:|---:|---:|
| Rational lattice |977211|977211|0|
| Literal edge/domain cases |189|189|0|
| Malformed and provenance |288|108|180|
| Retention transitions |27|18|9|
| Total |977715|977526|189|

Compile-time anchors excluded from runtime counts, no C++ compilation/execution. Direct production API occurrences added 0; cumulative 2613948 unchanged. 22/37 inventory items authored; ITEM19-22 test-local occurrences 57804+977715=1035519 separate from production denominator.

## Attribution and qualification

Entry registry 54788048106f2cfec15c49a3c3af2b88777f3275; 2363 latest-per-path entries checked, 45 ITEM01-21 rows match. Inherited 63 discrepancies (62 differing tracked blobs, one absent path) unchanged since ITEM20 tree, outside scoped source/policy/gates; self-hash exclusion remains, sidecar matches root LICENSE. Preserve historical prefix and append actual new identities only. Full canonical notice on both new files; independent PENCE HOLD.

Native Windows MSVC Win32/AMD64 C++20 /Od and /O2 intended; no new std headers, heap, CRT math, POSIX, runtime network, build registration or manual dispatch. Exit 0 expected; 1 entry flags; 2 lattice; 3 literal cases; 4 malformed; 5 transitions; 6 final flags. Text names, formulas and exit meanings independent of color; native accessibility pending. Native NOT_TESTED, executed 0; CRE/STD/CRT/POSIX closure, PE/COFF/defaultlib/imports/startup/ISA and aggregate 4GiB/4096-page admission unproven. Entry QUADDI NI and DIAERY success, EXCITE failure, Checks and PR-PARITY in progress; no submitted reviews and combined status empty. Core 18 lots/36 gates HOLD NOT_TESTED/57 edges; independent BR02-01/I and BR02-02/I HOLD; four math, 15 SDC and six supplements unchanged. No production edits, force push, merge or release. Next ITEM23 Upper-Qubyte +Q and Lower-Qubyte -Q, signed witnesses; packing undefined. Failure never becomes policy. RELEASE HOLD.
