<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR X/Y complementary encoding / ITEM20 author challenge R01

Entry PR #703 branch bleeding/universal-bleed-r01 HEAD 98fd1aec4654378daa09b7dfab3b22beed610e87, tree f81be2e1f1723e8ef48bb7c0e3c0a16b0d1fa69a, parent 2e9b570bdae3f83b917826214ba81c75e3749ee2. Explicit user authorization: additive BT02-04 LAB ITEM20 only; preserve ITEM01-19, frozen production, inventory and 63 inherited attribution discrepancies. No new acceptance or release.

## Authority, candidate and counterpoint

[Inventory R03 ITEM20](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be states X/Y complementary encoding, candidate redundant decoding, no throughput proof; it does not specify a complement operator or alphabet. [HEXIBITE R01](../../../shared/BIOFIZZ_QUASTAR_TONAR_HEXIBITE_R01.hpp) 1a11eb893267611e7f96d01c474be5b13adcd362; [PROMIBARB R02](../../../shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp) a8d34c4234be04263aaa2a5c8219dd4891ff8c03; [ITEM19](QUASTAR-PROFILE-LABELS-ITEM19-R01.md) c1bef8b665f68d99cc1fbd334104c3227e52e939; [ITEM18](QUASTAR-EXACT-RATIO-ITEM18-R01.md) d10253b1a6fb78a0fefadb72ea738a9409f28904. Root AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11, STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a, LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No applicable nested AGENTS found. No external code copied.

Author-selected toy model only: s in {0,...,15}, X=s, Y=15 XOR s. Independent arithmetic oracle Y=15-s on this bounded domain; complement twice gives s. Each record individually yields a candidate s; agreement requires X=15 XOR Y. This is a synthetic symbol experiment, not an interpretation adopted for the user's unspecified X/Y operator, a HEXIBITE bit width, byte packing, a physical modulation or an actual redundant transport. Frozen MORSE/NATO/combined 20/40/80 MHz label proposal and ITEM19 validation remain independent. No clock, bandwidth, radio configuration, throughput, recovery probability, cryptography, FCS, live traffic or external data capture implemented.

Two record identities are distinct by declared source, ordered roles X and Y, same nonzero cycle and protocol. Author-selected provenance fields are local; separate IDs are not evidence of independent measurements, authorization, replay protection or authentication. Context IDs may alias source IDs. Invalid request or pair returns false without changing output; caller must honor returned status rather than stale output. Structurally valid pair with disagreeing candidates returns true, retains both originals and both candidates, State::disagree and available=false; do not choose one. Agree yields available=true for local consistency only. Zero symbol is valid; empty witness and malformed stale flags are not fresh evidence or NORP NULL. No connection to TONAR payload admission or BULLSEYE thresholds adopted.

WIDE64: U64 values validated at 0..15 before XOR, complement arithmetic or comparison oracle; MASK-s bounded 0..15; bit flips use 1,2,4,8 and remain within domain; IDs are metadata, MAX minus 1..3 bounded. No division, floating point, rounding, overflow or narrowing. Numeric U64 indices bounded by corpus. The 16-symbol toy domain is not a claim of physical bit width. No source optimization or production change.

## Frozen author corpus

[ITEM20 fixture](../../../tests/BIOFIZZ_QUASTAR_XY_COMPLEMENT_ITEM20_R01_test.cpp) blob bbc6043010b53e59deac1e787bcc83a5c61d20b3. Anonymous-namespace encode20/decode20 are test-local candidate functions; arithmetic oracle and expected fields separate. Encode matrix: 18 values (0..15,16,U64MAX), eight provenance patterns (baseline, upper-bound distinct, context/source aliases, missing cycle, missing protocol, missing X source, missing Y source, duplicate sources), three output seeds (empty, valid, deliberately malformed). 432 calls, 144 true, 288 false. Check all represented fields of original request and resulting or retained output; no padding comparison.

Decode matrix: every ordered X and Y value from same 18-value set, three valid provenance patterns, fourteen metadata variants (valid plus thirteen independently malformed), three seeds. Malformed variants: missing X/Y cycle, mismatching cycle, missing X/Y protocol, mismatching protocol, missing X/Y source, duplicate source, wrong X role, wrong Y role, unknown X role U64MAX, unknown Y role zero. Mismatching cycle chosen distinct even at U64MAX. 18*18*3*14*3=40824 calls; 144 agree, 2160 disagree, 38520 structural false. Valid disagreement replaces stale output, structural false retains it. All represented input/witness fields compared. All 256 ordered bounded value pairs covered, not all malformed 64-bit inputs or combined metadata corruption.

Roundtrip: every 16 valid symbols x three provenance patterns; 48 encodes, each followed by exact decode and four one-bit changes separately on X, Y, and both coherently (13 decodes per encode). 624 structurally true decodes: 48 clean agree, 384 single-record changes detected as disagree, 192 coherent matched flips agree on a different symbol. This explicitly demonstrates a blind spot, not successful recovery: two consistent wrong records cannot be distinguished by complement alone. No error correction or authenticity claimed. In the toy domain, valid pairs have minimum binary Hamming distance two; single bit error detectable, not correctable without additional evidence. Coherent flips are an authored adversarial control, not measured error rates.

| Test-local function / corpus | Calls | Structural true | Structural false |
|---|---:|---:|---:|
| encode20 matrix |432|144|288|
| decode20 matrix |40824|2304|38520|
| encode20 roundtrip |48|48|0|
| decode20 roundtrip |624|624|0|
| Total |41928|3120|38808|

Decode totals: 41448 calls; 2928 structural true (384 agree, 2544 disagree); 38520 false. Encode totals: 480 calls; 192 true, 288 false. Author-side cardinality enumeration and independent arithmetic one-bit/coherent flip control checked, before provenance replication 128 single-record disagreements and 64 coherent wrong agreements. Compile-time anchors excluded from runtime counts; no C++ execution. Direct production API occurrences added: 0. Cumulative 2613948 direct authored production API occurrences unchanged, 20/37 inventory items. ITEM19's 10737 and ITEM20's 41928 test-local occurrences separate from production denominator. No throughput proof or physical independence established.

## Attribution and qualification

Entry registry 038425dfda6735887854ffac5507126e8de10e55; 2359 latest-per-path entries checked, 41 ITEM01-19 rows match. Inherited 63 discrepancies (62 differing tracked blobs, one absent path) unchanged since ITEM18 tree, outside scoped source/policy/gates. Self-hash exclusion remains, sidecar matches root LICENSE. Preserve all historical rows, append actual new identities only; independent PENCE HOLD. Full canonical notice on both new files.

Native Windows MSVC Win32/AMD64 C++20 /Od and /O2 intended. No new std headers, heap, CRT math, POSIX, runtime network, build registration or manual dispatch. Exit 0 expected; 1 entry flags; 2 encode matrix; 3 decode matrix; 4 roundtrip; 5 final flags. Text names and exit meanings independent of color; native accessibility pending. Native NOT_TESTED, executed 0; CRE/STD/CRT/POSIX closure, PE/COFF/defaultlib/imports/startup/ISA and aggregate 4GiB/4096-page admission not proven. Entry QUADDI NI and DIAERY success, EXCITE failure, Checks and PR-PARITY in progress; no submitted reviews, combined status empty. Core 18 lots/36 gates HOLD NOT_TESTED/57 edges; independent BR02-01/I and BR02-02/I HOLD; four math, 15 SDC and six supplemental lots unchanged. No production edits, optimization, merge, force push or release. UZUMAKI, PEACH, 901, Z-PLANE 12:8:4 and Pentagonal-NORP 3Pi remain separate exploratory proposals; no new operator adoption. Next ITEM21 AIRGRAP CENTRIX ROMBUS, reflected 24:32:40 candidate; reserve ITEM22 edge equations and piecewise quadratic. Failure never becomes policy. RELEASE HOLD.
