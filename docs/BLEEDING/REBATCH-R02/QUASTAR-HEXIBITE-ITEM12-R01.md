<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR HEXIBITE / MORSE / MAGIC MISSILE CAST / ITEM12 author challenge R01

Entry PR #703 HEAD b8511d1e44cd4273631ade25942675868b477d73, branch bleeding/universal-bleed-r01. Explicit user scope: all sixteen HEXABET symbols, exact timing, canonical frames, invalid rejection, length boundaries, reversibility, passive no-CAST, undefined width/FCS safeguards, additive native MSVC C++20 regression and attribution. BT02-04 author LAB only; frozen inventory R03 item12 (5a5833fedc15ee160ac01b381c5e913505b9b4be). No new gate or denominator.

## Frozen authority and literal oracle

HEXIBITE R01 header 1a11eb893267611e7f96d01c474be5b13adcd362, test acf0612b4c6548e9ef9fea3b1ab456546138d031, notes 1e5ad23d248375ec54cbbaf2c2a35f14b6a3ee9e; PROMIBARB R02 header a8d34c4234be04263aaa2a5c8219dd4891ff8c03 and test c86a8081382d994650eae892752fc7e82c83e1db inspected. Word is count + five U64 durations, not packed bits; Frame is source,cycle,count,total_units,32 words. Payload is source,cycle,count,32 abstract symbol values. Nonzero source and cycle, count 1..32, zero inactive slots. Active duration must match a literal HEXABET word exactly, including zero unused marks. This reinspection also confirms ITEM05 and ITEM08 AF literal frame field layouts and total 17 units are consistent with R01, not native compile receipts. No historical file changed.

| Symbol | Morse | Units including internal gaps |
|---|---|---:|
| 0 | ----- | 19 |
| 1 | .---- | 17 |
| 2 | ..--- | 15 |
| 3 | ...-- | 13 |
| 4 | ....- | 11 |
| 5 | ..... | 9 |
| 6 | -.... | 11 |
| 7 | --... | 13 |
| 8 | ---.. | 15 |
| 9 | ----. | 17 |
| A | .- | 5 |
| B | -... | 9 |
| C | -.-. | 11 |
| D | -.. | 7 |
| E | . | 1 |
| F | ..-. | 9 |

Dot duration 1, dash 3, internal gap 1, intersymbol gap 3, no trailing gap. Total = sum literal per-word units + 3*(count-1). A0F=39, AF=17, 32 zeros=701, 32 E=125; all sixteen once in order=182+45=227. Oracle uses literal word arrays and timing table, not production bit pattern or encode() to derive expected output. The symbolic HEXABET alphabet does not establish HEXIBITE bit width, byte packing, actual clock, RF waveform or Ethernet framing/FCS.

## Direct regression accounting

512 repeated-symbol frames cover all sixteen symbols at each legal count 1..32; 256 ordered two-symbol frames cover all pairs. Sixteen same-symbol pairs overlap the repeated corpus, so 768 authored round trips represent 752 distinct payload arrays within these families. Each uses two encode calls and one decode call, comparing every represented field with literal canonical oracle (including source/cycle, all padding and total units). Decoder receives independently constructed frame rather than trusting encoder output. Dirty output seeds must be replaced on success and retained on rejection.

Single-word matrix: eight count tokens 0..6 and U64MAX, five duration tokens 0,1,2,3,U64MAX at each of five positions, 25000 combinations. Sixteen exact canonical words admitted, remaining 24984 rejected; matched word gets literal timing, unmatched word gets zero total. This challenges the combined word/frame predicate, not isolation of timing from word validation for every invalid word. Independent finite author-side enumeration confirmed counts. Separate valid-frame mutations for every count: zero source/cycle, count 0/33/MAX, timing +/-1, first word count 0/6/MAX, illegal mark 2, nonzero unused mark; for lengths below capacity also nonzero inactive word count or duration. 446 expected rejects. Payload mutations at each count: zero source/cycle, count 0/33/MAX, symbol 16/MAX; for lengths below capacity nonzero unused symbol. 255 expected rejects. All rejection comparisons preserve full represented prior output, not padding bytes.

| Direct authored runtime calls | True / canonical | False / invalid | Total |
|---|---:|---:|---:|
| word() lookup | 16 | 4 empty words | 20 |
| encode()/decode() round trips | 2304 | 0 | 2304 |
| decode() single-word matrix | 16 | 24984 | 25000 |
| decode() frame mutations | 0 | 446 | 446 |
| encode() payload mutations | 0 | 255 | 255 |
| evaluate() integrated gate matrix | 72 | 0 | 72 |
| Total | 2408 | 25689 | 28097 |

word() returns a record, not bool; "canonical/invalid" column counts describe its expected nonempty/empty word. Internal calls excluded. Compile-time anchors overlap these corpora, except the A0F reference, which was already covered historically; not included in direct runtime counts. No global deduplication or native pass count implied. R01's 256 historical pair cases retained; they overlap these ordered pair inputs. All test counts are authored, not actual execution receipts.

## Logical CAST boundary

Three routes (K passive, Ka N/G, Ka N/B) x two declared energy modes (passive, powered) x three frame forms (canonical AF, wrong total, nonzero inactive duration) x two integrity declarations (declared valid, invalid) x two balanced energy dispositions (REVIEW, STOP) => 72 structurally evaluable cases. Expected decoded-valid 24, local admission eligible 12, final payload eligible 6, modeled CAST 4, passive evaluations 24 and passive CAST 0. Invalid frame can yield structurally successful evaluate() with decoded_valid=false and no eligibility; preserve original malformed frame, do not confuse structural return with admission. Correct frame with declared invalid integrity still decodes but cannot be eligible. Powered receiver does not imply intentional transmission; logical Ka and passive energy mode coexist in frozen reference, not hardware policy. No actual transmission, packet construction or FCS computation. Flags HEXIBITE_WIDTH_DEFINED and ETHERNET_FCS_IMPLEMENTED remain false, physical timing/RF unknown. The newer BUTTERFLY orientation label NORTH BY NORTH BY NORTH-SOUTH-WEST is a separate prospective user designation; no new numeric angle or frozen rotation adopted here. ITEM11 malformed Duplex finding unchanged.

## WIDE64 / qualification

[Fixture](../../../tests/BIOFIZZ_QUASTAR_HEXIBITE_ITEM12_R01_test.cpp) uses bounded U64 counts before indexing oracle arrays; literal valid p.count 1..32, symbol 0..15, max total 701, mutated total <=702, no arithmetic on MAX malformed tokens. All direct reference generation called only on bounded literal corpus. No standard headers, heap, live networking, new dependency, production registration or workflow edit. Native Windows MSVC C++20 Win32/AMD64 /Od and /O2 on approved offline host; exit 0 expected, 1 flags, 2 symbol/roundtrip, 3 word matrix, 4 invalid mutations, 5 gate matrix, 6 final flags. Native NOT_TESTED; compiler/linker/source/binary hashes, actual CRE/STD/CRT/POSIX imports/defaultlibs/startup/ISA, aggregate 4 GiB/4096-byte-page admission, assistive checks and independent PENCE pending. Textual table and exit meanings supplied. Canonical root 0BSD PENNYWORTH and actual blob attribution appended.

Entry PR open/draft/unmerged; no reviews returned; two successful, two in-progress and one failed EXCITE workflow. No manual dispatch/rerun, no native receipt. Preserve 37-item inventory, 18 core lots /36 gates /57 edges, four math lots, 15 SDC lots and six BT02 supplements. New amplitude/ternary/KLAXON and OSI/Lorenz/helium proposals separate. Item13 WEST GROUND / SPIKE remains next. BR02-01/I and BR02-02/I HOLD. Chosen, never assumed. RELEASE HOLD.
