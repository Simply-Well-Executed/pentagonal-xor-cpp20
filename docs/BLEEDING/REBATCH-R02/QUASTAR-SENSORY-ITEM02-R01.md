<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR SENSORY / ITEM02 author challenge R01

Entry PR #703 HEAD 7dc48c76b171a7b3d4148aed89697f04d6e144bf; branch bleeding/universal-bleed-r01. User explicitly authorized Item02 additive native MSVC C++20 regression preparation and attribution reconciliation, with RELEASE HOLD. Scope BT02-04 author LAB; not an independent gate, not a new qualification denominator. [R03 37-item inventory](QUASTAR-ADDITIVE-INVENTORY-R03.md) and [R02](QUASTAR-TONAR-PROMIBARB-R02.md) are retained verbatim.

## Source and invariant

- R02 header a8d34c4234be04263aaa2a5c8219dd4891ff8c03: local Sensory is a type alias of Starstar. Flavor, Taste and Wireless are separate enum types. starstar() builds a fresh local record; successful lookup assigns it to the caller, with taste_confirmed=false. Rejection returns before output assignment.
- Item01 fixture 4e66be729cb0f0da14e9b71ae2f92af23985082d: 27 prior authored lookup challenges, not native receipts. This increment deliberately focuses on stale caller metadata and confirmation flags.
- Historical NETWORK_PRIME_INTEGRITY.hpp blob 7b1babb00ffa4892602817ba9da58c71c4f8bc27, lines 485-519 at entry: STARSTAR contains const RIBOSOME CORE, PERSPECTIVE VIEW and PHASE, ROTATE changes perspective; RIBOSTAR and RSTAR aliases retained. No replacement or unification with local SENSORY. Historical source inspected; not included or compiled by new fixture.
- Taste pairing remains provisional: N / BANANA / SWEET; B / COCONUT / SAVORY; G / TOAST / TANGY. No user confirmation of pairing is inferred from authority to prepare tests. No clinical, taste, RF or physical interpretation; energy and coefficient remain independent fields.

## Authored challenge census

| Control | Count | Expected |
|---|---:|---|
| Alias and enum type relations | 4 | Same local alias; three distinct enum-type pairs |
| Default record invalid-profile call | 1 | Reject; represented fields unchanged; confirmation false |
| Seed matrix | 96 | 3 profiles x 4 flavor tags x 4 taste tags x 2 confirmation flags |
| Successful overwrite | 288 | 96 x 3 valid destinations; canonical provisional tags and false confirmation |
| Rejected overwrite | 480 | 96 x 5 invalid profile values (0,4,5,6,maximum U64); preserve every represented field |
| Total lookup calls per full traversal | 769 | 288 positive / 481 negative |

Zero is a noncanonical enum tag in the seed, not a new category. Of the 96 seeds, 48 have caller-supplied true confirmation: 144 successful calls must reset it, 240 invalid calls must preserve it. Invalid-output preservation means equality of represented fields, not padding or raw bytes. Directly writable aggregate fields do not enforce consent or validation; preserving a caller's stale true flag on rejection is not endorsement. No new confirmation API; no global reclassification of historical STARSTAR. Independent expected literals not derived from production lookup; independent reviewer still required.

Fixture: [BIOFIZZ_QUASTAR_SENSORY_ITEM02_R01_test.cpp](../../../tests/BIOFIZZ_QUASTAR_SENSORY_ITEM02_R01_test.cpp). Four compile-time type assertions, separate constexpr controls per seed profile, plus main with volatile start-index read and deterministic three-profile traversal. No claim that optimizer emits every source-level call. Counts describe authored cases once, not multiplication by constexpr/runtime/architecture/optimization. Native test NOT_TESTED; no compiler, linker, binary or runtime receipts. No standard headers or new external dependency in fixture, no production registration, no workflows modified. U64 loop bounds and modulo divisor 3 are explicit; no narrowing or floating point. Existing transitive code and actual CRE/STD/CRT/POSIX dependencies remain unqualified.

## Handoff and accessibility

Offline approved MSVC C++20 Win32 and AMD64, /Od and /O2: compile and run the isolated fixture per existing toolchain/admission protocol. Capture exact commands, binary and source hashes, process exit (0 expected; 1 flags, 2 defaults, 3 seed controls), actual imports, defaultlibs, startup and emitted ISA. A source assertion or exit code alone is not sufficient for CRT-free or aggregate 4 GiB /4096-byte-page compliance. Text labels, explicit expected state, and exit-code meanings provided; assistive technology checks NOT_TESTED. Canonical root 0BSD PENNYWORTH included; actual new blob IDs appended to attribution; independent PENCE pending.

Entry PR open/draft/unmerged; no reviews returned; two completed successful and three in-progress existing workflow runs at entry. No manual dispatch or rerun. No claim of native success or independent approval. No change to frozen 18 core lots /36 gates /57 edges, four math lots, 15 SDC lots, six BT02 supplemental lots or 37-item conversation register. Next author scope Item03 exact N/B/G coefficient independence; BR02-01/I and BR02-02/I independent decisions remain HOLD. Chosen, never assumed. RELEASE HOLD.
