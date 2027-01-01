<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# Candidate F logical parabolic aperture R01

PR #703, entry HEAD bd933f5d19fb50f8ea3312bbfff57b6540cabaca. Author LAB, additive diagnostic only. Preserve [PARABOLA R01](QUASTAR-CANDIDATE-F-PARABOLA-R01.md), header blob 736a7613dfaa22f7e392fa88fd76f572d996a9cf. New [header](../../../shared/BIOFIZZ_CANDIDATE_F_APERTURE_R01.hpp) blob 1de1ff68d253ebb571ef049a0628a9fd9279156d; [fixture](../../../tests/BIOFIZZ_CANDIDATE_F_APERTURE_R01_test.cpp) blob dfb5f72b3ed6565389982b195a6346362d965732. Interpret aperture as a bounded mathematical window across the fifteen ligand coordinates, not an anatomical, physical or clinical simulation. No change to ligand identities, frozen evidence, production admission, or earlier AIRGRAP semantics. New parameter r is an author-selected integer half-span from 0 to 7; inclusive boundary is a design choice.

Let t=x-8, y=t^2, c=r^2, m=c-y. Valid x is 1..15, valid r is 0..7. The diagnostic is inside exactly when m>=0, equivalently 8-r<=x<=8+r. The signed margin is retained on both sides. Valid outside points return a witness with inside=false; malformed input returns false without changing prior represented fields. A zero margin is admitted, and r=0 selects only the vertex. The API does not grant permission to act, transmit, or change state elsewhere.

|r|Ceiling|Inside slots|Inside|Outside|
|---:|---:|---|---:|---:|
|0|0|8..8|1|14|
|1|1|7..9|3|12|
|2|4|6..10|5|10|
|3|9|5..11|7|8|
|4|16|4..12|9|6|
|5|25|3..13|11|4|
|6|36|2..14|13|2|
|7|49|1..15|15|0|

Author-side enumeration compared squared inequality against integer interval for all 120 slot/half-span pairs: 64 inside, 56 outside. The native fixture additionally uses one valid seed and four malformed controls, total 125 API calls per traversal, expected 121 structurally valid and four rejected. This is not execution of C++ or an independent receipt. All arithmetic is signed WIDE64; t in [-7,7], square and ceiling in [0,49], margin in [-49,49], loop sum at most 14; no overflow or zero divisor. One project include in aperture header, zero includes in its frozen geometry dependency. No explicit standard library, CRT/POSIX APIs or allocation in this scoped chain. Native MSVC compilation, link, actual dependency and binary import/ISA qualification NOT_TESTED; no physical measurement, performance claim, or independent PENCE. No new workflows, production integration, or release. RELEASE HOLD.
