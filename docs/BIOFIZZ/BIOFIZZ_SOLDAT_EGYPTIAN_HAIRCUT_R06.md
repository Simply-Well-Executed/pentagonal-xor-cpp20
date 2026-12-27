<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# SOLDAT EGYPTIAN HAIRCUT R06 | CROWN 9-to-13 coordinate lift
RELEASE HOLD. User direction: fold J onto the 9-D figure, especially D; then pull D+4 onto 9-D, emphasizing the 9 rather than D; then press CROWN like a cookie cutter to obtain project 13-D. Parent b3465ea828c8c3504f7101a97dde07eb22a956dc, PR #458. R05 stays immutable; I stays reserved.

The exact geometric crease, pressure, crown outline and interpretation of D+4 were not specified. Provisional integer LAB formalization: use D and J signed slot values from each R05 frame, first destination D, second destination literal numeric anchor 9 (not the moving J lane). D+4 means signed D value plus four. Keep the two fold receipts (moving, anchor, signed difference). CROWN is a new namespaced fixed-schema stamp, not a replacement for existing CROWN erasure codecs; no physical clipping or shape claims.

Preserve all nine source coordinates A B C D E F G H J and append four named witness coordinates in fixed order:
1. J-D (primary D fold displacement)
2. J-9 (J displacement relative to the numeric anchor)
3. D+4 (second moving value)
4. D+4-9 (primary numeric-anchor fold displacement)

The fixed 13-bit presence mask 0x1fff includes zero and negative values. Cookie-cutter press stages and publishes a full 13-slot record plus source and fold receipts, only for a valid signed permutation. No destructive merge, abs-based sign removal, or output mutation on rejected input. Unpress validates all derived relations and restores the original nine coordinates. This is not a cryptographic authenticator; mutually consistent substituted records need external expected-source custody.

Canonical frame [1,2,3,4,5,6,7,8,9] gives folds (9,4,5) and (8,9,-1); CROWN record [1,2,3,4,5,6,7,8,9,5,0,8,-1]. The second fold targets 9 even when J has moved or is negative. Inherited 144-quarter-turn schedule is unchanged. No new rotation period inferred.

Mathematical boundary: 13 stored coordinates do not establish 13 independent dimensions. The affine lift extended to unrestricted real inputs has rank nine because the first nine coordinates are identity and the last four are affine functions of D and J. For the actual finite signed-permutation domain, the lift is injective, not a continuous physical space. Genuine 13 independent axes require four independently specified degrees of freedom. No change to R05 nine-symbol word/address cardinalities. The numeric 9 anchor is a model choice, not an extra variable identity.

Executed separate authoring arithmetic: 288 possible ordered signed D/J pairs (distinct absolute identities), 145 R05 schedule frames, 1732 single derived-slot increment rejections; independently checked inverse affine equations and original coordinate retention. Native fixtures authored for all of these pairs and all 145 frames; native static fixture also checks all 13 single-slot edits, mask, fold receipts and no mutation on rejection. Native AMD64 MSVC C++20 compile/link/CTest NOT_TESTED. Isolated CMake 3.30.0; no standard headers, POSIX, external libraries or workflow changes. Actual aggregate memory admission, independent PENCE, physical fold/renderer and existing bridge/OCTANE gates remain HOLD. No new lot denominator or release promotion.
