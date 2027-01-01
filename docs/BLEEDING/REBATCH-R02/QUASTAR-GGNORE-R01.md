<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# MATH × BIOFIZZ GGNORE R01

Entry PR #703 HEAD de8ee8eeee3a6f691c3ada977bfb29a232806fea, branch bleeding/universal-bleed-r01. User explicitly names BIOFIZZ, Buf33, Vec9a, 6ndy as four pyramid faces and GGNORE as fifth, requests MATH/BIOFIZZ implementation. Additive author LAB. Source authority: [ACTOR QUILT R01](QUASTAR-ACTOR-QUILT-R01.md), actor adapter blob df50d5adf2eac9c115a038afc387760813d75ec4, [COORDINATION R01](QUASTAR-MATH-COORDINATION-R01.md), [ITEM07](QUASTAR-DUPLEX-ITEM07-R01.md) and [ITEM10](QUASTAR-JIG-ITEM10-R01.md). Default-branch GGNORE text search returned no matches, not proof of absence across history.

| New artifact | Actual Git blob |
|---|---|
| [shared/BIOFIZZ_MATH_GGNORE_R01.hpp](../../../shared/BIOFIZZ_MATH_GGNORE_R01.hpp) | 8c1611a6f36210242dd2cf785eb7fbdfb3c4907c |
| [shared/BIOFIZZ_GGNORE_R01.hpp](../../../shared/BIOFIZZ_GGNORE_R01.hpp) | e6149b151ddd5d260e0196270a6bd9626318e062 |
| [tests/BIOFIZZ_GGNORE_R01_test.cpp](../../../tests/BIOFIZZ_GGNORE_R01_test.cpp) | 0516be77bb06a2ed33e525b42639fb4f18d74c2f |

## MATH: closed right square pyramid
Author-selected geometry: GGNORE as square base; four named triangular lateral faces in user-specified order. No claim that user explicitly selected base orientation or dimensions. Half-side a and perpendicular height h are positive integers in 1..100 (common unspecified length unit). Vertices 0=(-a,-a,0), 1=(a,-a,0), 2=(a,a,0), 3=(-a,a,0), 4=(0,0,h).

| Face | Outward vertex order |
|---|---|
| BIOFIZZ | 0,1,4 |
| Buf33 | 1,2,4 |
| Vec9a | 2,3,4 |
| 6ndy | 3,0,4 |
| GGNORE | 3,2,1,0 |

Five vertices, eight edges, five faces; Euler characteristic 5+5-8=2. Each canonical edge is incident to exactly two faces with opposite winding. Independent author-side enumeration found eight edge pairs, each one traversal in each direction. Topology checker validates named face order, cardinalities, vertex indices, no repeated vertices or directed edges and eight oppositely oriented pairs. This checks closed oriented edge incidence; not a general manifold, self-intersection, metric or externally modified-coordinate validator. Canonical builder yields exact right square pyramid. Base area 4a², slant height squared a²+h², each triangular lateral face area squared a²(a²+h²), volume 4a²h/3. Keep exact rational volume and squared radical witnesses, no floating point. At a=12,h=32: base side 24, area 576, volume 6144; this is a chosen example, not an assertion that frozen 24:32:40 JIG fixes pyramid height. All arithmetic WIDE64; max volume numerator 4000000, max lateral face area squared 200000000; no rounding. Array indices bounded to 0..4, positive face counts before modulo, no unsigned underflow in Euler test. Invalid build leaves prior output unchanged.

## BIOFIZZ: distinct face bindings and explicit closure
Gaming inspiration GG no re generally means good game, no rematch (see https://slang.net/meaning/gg_no_re and https://en.wiktionary.org/wiki/GG_no_re); not a claim of exclusive DotA or StarCraft origin. Author chooses GGNORE as an explicit cycle-closure witness, no automatic rematch. Closure enum open/ggnore; closed geometry independent from open/closed cycle. No requirement that a valid cycle end with a successful modeled exchange: MISS or passive evidence can also be recorded as closed. No automatic restart, no deletion, no release or payload authorization. Stateless witness does not enforce durable finality or prevent external repeated calls; explicit reopen/new-cycle policy remains out of scope. GGNORE is a face, not a superior actor or governance authority. No change to existing types or frozen qualification.

Face source IDs nonzero and distinct (new BIOFIZZ and GGNORE sources cannot alias each other, three actor records or four stage records); endpoint IDs separate domain. Original request and ACTOR QUILT witness retained. Buf33 signed TX, Vec9a signed RX and QUILT, 6ndy independent topology and all six N/S/E permutations preserved. Numerical 6ndy transform remains undefined, not a reason to omit face. Existing WEST GROUND and stage identities separate from geometry faces; no physical antenna, modulation or optical behavior inferred.

## Author regression and qualification
10,000 (a,h) canonical pairs, each build and closed_topology call (20,000 top-level runtime calls); four build and six topology calls for malformed controls including reversed base winding, out-of-range/repeated vertices, incorrect face count/label and edge count (10); 48 integration cases (six permutations x two closure choices x two route modes x two tilts), one seed and seven malformed integration controls (56). Total 20,066 authored top-level calls per complete successful runtime traversal, excluding nested adapter calls and compile-time samples. Independent BigInt census checks bounds on all 10,000 pairs; separate edge incidence enumeration as above. Expected integration matrix: 24 explicit closures, 24 open; 12 active modeled exchanges, of which six closed and six open; 24 passive records never active. These are analytical expectations, not native executions. Rejection checks selected retained fields, not every represented field or padding. Native MSVC x86/AMD64 C++20 fixture supplied, actual compile/link/run /Od /O2, CTest/production registration, binary/import/defaultlib/ISA/helper audit, CRE/CRT/POSIX and transitive STD closure, aggregate 4 GiB/page accounting, accessibility and independent PENCE/POSH remain NOT_TESTED/pending. No new standard headers, external dependency or dynamic allocation in new code. Author chose bounded geometry, face order, closure semantics and independent provenance fields; not independent release approval. No historical records mutated, no workflow dispatch, merge or release. Canonical 0BSD notice and attribution reconciliation. RELEASE HOLD. Chosen, never assumed.
