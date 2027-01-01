<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR GLINT / JUMP ITEM06 follow-up R02

Entry PR #703 HEAD 5ab558987367a8244b2e055ad8e185288d641734; branch bleeding/universal-bleed-r01. The user repeated Item06 after R01 was already committed. Interpret as additive strengthening, not duplication, mutation or advancement to Item07. BT02-04 author LAB only. [Prior R01](QUASTAR-GLINT-JUMP-ITEM06-R01.md) and its fixture remain frozen (blobs a1b6055e5fd37c6093a38ff41826512fe654b85b and c1f2587c9aed48eaffff127def32ee60ea10491f). Source PROMIBARB R02 blob a8d34c4234be04263aaa2a5c8219dd4891ff8c03 re-read: spectrum accepts U64 tags 1..7, rejects before assignment. R01 literal oracle carried forward, no production change. Existing source is authority for raw fields; no new acceptance gate or denominator.

## New coverage: sequential retention and truncation challenge

For each of seven canonical prior bands, acquire actual spectrum output, then run all 249 invalid IDs in 0..255 (exclude 1..7) and all 21 high-word aliases. The alias corpus combines each valid low word 1..7 with three disjoint U64 prefixes: 0x0000000100000000, 0x8000000000000000, 0xffffffff00000000. All 270 invalid IDs are distinct within each trace. Incorrect narrowing to 8 or 32 bits is challenged, not presumed present in production. Compare all represented fields after every rejection, without reseeding. Then verify the next valid band replaces the prior witness (Ka wraps to L). The seven canonical transitions do not claim exhaustive all-pair transition coverage; R01 separately covers that.

| New API family | Authored calls |
|---|---:|
| Initial canonical spectrum lookup | 7 |
| Invalid low-byte-domain probes | 1743 |
| Invalid high-word aliases | 147 |
| Valid replacement after rejection trace | 7 |
| Total spectrum calls | 1904 (14 success, 1890 reject expected) |

Counts per full traversal; do not multiply by architecture, constexpr/runtime or optimization. Some IDs and positive cases overlap R01; these are authored call counts, not unique repository-wide inputs or native passes. Combined ITEM06 R01 + R02 authored calls 2037, with original 133 unchanged. No raw padding or concurrent mutation claim.

## Interior coordinate and inverse reference

All seven intervals L 1..2, S 2..4, C 4..8, X 8..12, Ku 12..18, K 18..27, Ka 27..40 use the frozen nominal GHz labels. For each band endpoints l,h and k=0..16, define x=((16-k)*l+k*h)/16, g=x/3, j=3*x. Use actual canonical endpoint records to interpolate the three lanes; validate their full raw representations before arithmetic. Interpolated fractions are reference-only, not production API outputs or new frequency assignments. Independent expected numerator is 16*l+k*(h-l), denominators 16,48,16. Preserve shared endpoint occurrences in both band traces without implying unique boundary ownership.

| Mathematical family | Authored witnesses |
|---|---:|
| Band lattice occurrences | 119 (105 interior, 14 endpoint occurrences) |
| Exact inverse/branch equalities | 357 |
| Perturbed numerator inverse rejections | 476 |

The 119 occurrences represent 113 distinct nominal coordinates after shared endpoints are deduplicated for counting only. For each, exact positive-denominator cross multiplication checks 3*g=x, j/3=x, j=9*g. Independent one-unit numerator perturbations +1 and -1 for each transformed lane must fail its inverse comparison. These are mathematical reference challenges, not a production input validator or proof of full fault detection. Author-side integer reference enumerated all 119 occurrences, 357 equalities, 476 non-equivalences, and 270 distinct invalid identifiers. No C++ executed. Raw fractions deliberately unreduced; no rounding. Logical coordinate scaling is not RF up/downconversion, modulation, sideband generation, physical gain or authority to transmit. Operation K/Ka distinct from band K/Ka. New proposed COREO/COREAO amplitude/exponent, ternary selector, KI/QK and beacon timing remain outside this frozen Item06 follow-up; no implicit adoption of proposed IDs 38..51.

## WIDE64 and qualification

Canonical raw numerators <=120, denominators 1 or 3. Interpolation weights nonnegative, sum 16; numerator <=1920, denominator <=48, perturbed numerator <=1921. Conservative bound 9*1921*48=829872 for cross products, well within signed W64. All indices guarded and shifts on unsigned 64-bit by 32 or 63. No arithmetic on rejected or malformed output. Modulo 7 nonzero, first+i<=12. New fixture [R02 test](../../../tests/BIOFIZZ_QUASTAR_GLINT_JUMP_ITEM06_R02_test.cpp) has per-band constexpr assertions and a runtime traversal using volatile start read; optimizer may fold calls. No standard headers, heap, new dependencies, production registration or workflow edit. Native Windows MSVC C++20 Win32/AMD64 /Od and /O2 on approved offline host required. Exit 0 expected, 1 qualification flags, 2 trace/inverse control. Native NOT_TESTED; compiler/linker/source/binary hashes, imports/defaultlibs/startup/ISA/CRE/STD/CRT/POSIX, aggregate 4 GiB/4096-byte-page admission and independent PENCE pending. Text labels and counts supplied; assistive verification NOT_TESTED. Full root 0BSD PENNYWORTH and actual Git blob attribution appended.

Entry open/draft/unmerged; no submitted reviews returned; two successful, two in-progress and one failed EXCITE workflow at entry. These are not native receipts for this new fixture. No manual dispatch/rerun. Preserve prior failures, 37 conversation items, 18 core lots /36 gates /57 edges, four math lots, 15 SDC lots and six BT02 supplements. BR02-01/I and BR02-02/I remain HOLD; next author item 07 remains queued. Chosen, never assumed. RELEASE HOLD.
