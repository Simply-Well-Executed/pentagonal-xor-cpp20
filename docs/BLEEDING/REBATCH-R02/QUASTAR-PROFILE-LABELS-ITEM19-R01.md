<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# QUASTAR MORSE/NATO/combined profile labels / ITEM19 author challenge R01

Entry PR #703 branch bleeding/universal-bleed-r01 HEAD 2e9b570bdae3f83b917826214ba81c75e3749ee2, tree 647711c840761e8f51fcbb6e633351fc93e717ad, parent e8d91de2e723186dde7716eb4b6748a7a091f49f. Explicit user authorization: additive BT02-04 LAB ITEM19 only; preserve ITEM01-18, all frozen production, inventory and 63 inherited attribution discrepancies. No new acceptance, physical configuration or release.

## Authority, units and counterpoint

[Inventory R03 ITEM19](QUASTAR-ADDITIVE-INVENTORY-R03.md) 5a5833fedc15ee160ac01b381c5e913505b9b4be is the source of the local 20/40/80 MHz proposal. Frozen [HEXIBITE R01](../../../shared/BIOFIZZ_QUASTAR_TONAR_HEXIBITE_R01.hpp) 1a11eb893267611e7f96d01c474be5b13adcd362 and [notes](QUASTAR-TONAR-HEXIBITE-R01.md) 1e5ad23d248375ec54cbbaf2c2a35f14b6a3ee9e; [PROMIBARB R02](../../../shared/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp) a8d34c4234be04263aaa2a5c8219dd4891ff8c03 and [notes](QUASTAR-TONAR-PROMIBARB-R02.md) 235442f3abf0734c0c4da29cc8e61bc5f56cef31; [ITEM18](QUASTAR-EXACT-RATIO-ITEM18-R01.md) d10253b1a6fb78a0fefadb72ea738a9409f28904. Root AGENTS 9f2cc02ef594bbf1444fa2dfc773631bb6d61d11, STANDARD/1 42019a6458ec9447b12ffa64d68f415eb2d06f6a, LICENSE cb3bd41a4da3c784be3c3367db3272f4b6a7e693. No applicable nested AGENTS in full tree. No external code copied.

| Local profile | Raw label (MHz) | Exact derived label (Hz) |
|---|---:|---:|
| MORSE |20|20000000|
| NATO |40|40000000|
| Combined |80|80000000|

MHz means 10^6 Hz; the integers label the proposal, not measured occupied bandwidth, center frequency, bit rate or channel configuration. 80 is a separate combined-profile label, not 20+40=60; no physical aggregation or doubling of throughput inferred. The local identities are not IEEE Wi-Fi mechanisms, conventional NATO phonetic alphabet modulation, or the frozen Wireless N/G/B/A/AC enum. HEXIBITE R01 retains abstract Morse timing without a selected clock unit; KEYSVINLINE and TONAR numeric flags remain false. The two inspected frozen TONAR headers do not supply an ITEM19 label validator. This is not a repository-wide absence claim. Do not infer a radio channel, deployment, receiver setting, authorization or operational behavior. X/Y complementary encoding and redundant decoding are reserved for ITEM20.

## Test-local candidate, not adopted production contract

[ITEM19 fixture](../../../tests/BIOFIZZ_QUASTAR_PROFILE_LABELS_ITEM19_R01_test.cpp) blob 32a3cf135243c485fecd9832ab09d8c1a2d07f20. Author-only project19() in an anonymous namespace maps the three profile identities to canonical MHz input and exact derived Hz label. IDs 1/2/3, unit tags MHz=1 and Hz=2, nonzero cycle/protocol/source fields, and exact-match rejection semantics are test-local author choices, not a production API, wire format or newly adopted policy. Hz input is deliberately rejected even when physically equivalent to a valid MHz label; this candidate preserves the inventory's canonical raw notation. A successful witness retains all original fields, label availability true, physical_verified false. Missing context/source, unknown profile, unit mismatch and value mismatch return false without changing output. Local context identifiers may equal each other; no global uniqueness, replay, source authentication or provenance authority inferred. A stale true flag after rejection is retained history only. No arithmetic on rejected inputs. WIDE64 multiplication occurs only after exact match 20/40/80, max 80000000 <= signed W64MAX; compile-time proof authored, no rounding or overflow. No production header changed.

## Frozen author corpus R01

Profiles 0,1,2,3,4,5,U64MAX; values W64MIN,-1,0,19,20,21,39,40,41,60,79,80,81,20000000,40000000,80000000,W64MAX; units 0,1,2,3,U64MAX. Six provenance patterns: baseline, upper-bound distinct IDs, missing cycle, missing protocol, missing source, all three IDs equal. Three prior seeds: empty, valid combined, deliberately malformed stale available/physical_verified true. Independent literal table predicts outcomes; 7*17*5*6*3=10710 calls, 27 true and 10683 false. All represented input and output fields checked; no padding comparison. Nine ordered profile pairs each execute accepted first, rejected mismatched raw 60, accepted second, with two different provenance patterns and stale initial seed; 27 calls, 18 true and 9 false. Six static predicate anchors excluded from runtime counts. Finite corpus only, not exhaustive across all 64-bit identities or arbitrary combinations of provenance corruption. Author-side exact cardinality enumeration agrees with expectations; no C++ compilation or execution.

| Test-local project19() | Authored runtime occurrences | Expected true | Expected false |
|---|---:|---:|---:|
| Label/unit/provenance matrix |10710|27|10683|
| Ordered transitions |27|18|9|
| Total |10737|45|10692|

Direct production API occurrences added: 0. Cumulative 2613948 direct authored production API occurrences remains unchanged, 19/37 inventory items. Do not add test-local validator counts to production denominator or claim measured performance, unique input count or native passes. No new independent acceptance. ITEM18 exact ratio and raw marker semantics unchanged; UZUMAKI, PEACH, 901, Z-PLANE 12:8:4, Pentagonal-NORP 3Pi stay separate exploratory proposals and do not set label values, thresholds, bandwidth or admission.

## Attribution, qualification and handoff

Entry registry 90e4500bf639a7bcf64ee95e26affda9a2d576b1; 2357 latest-per-path entries checked, all 39 ITEM01-18 rows match. Inherited 63 discrepancies (62 differing tracked blobs, one absent path) unchanged since ITEM17 tree, outside scoped source/policy/gates. Self-hash exclusion remains; sidecar matches root LICENSE. Preserve registry prefix, append actual new identities only, independent PENCE HOLD. Full canonical notice on both new files.

Native MSVC Windows Win32/AMD64 C++20 /Od and /O2 intended. No new std headers, heap, CRT math, POSIX, runtime network, build registration or manual workflow dispatch. Exit 0 expected; 1 entry flags; 2 matrix; 3 sequence; 4 final flags. Text labels and exit meanings for accessibility; native accessibility pending. Native NOT_TESTED, executed 0; CRE/STD/CRT/POSIX closure, PE/COFF/defaultlib/imports/startup/ISA, aggregate 4GiB/4096-page admission not proven. Entry QUADDI NI and DIAERY success; Checks, PR-PARITY and EXCITE failure; no reviews returned and combined status empty. Core 18 lots/36 gates HOLD NOT_TESTED/57 edges, independent BR02-01/I and BR02-02/I HOLD; four math lots, 15 SDC and six supplements unchanged. No production edits, optimization, merge, force push or release. Next ITEM20 X/Y complementary encoding, candidate redundant decoding; no throughput proof. Failure never becomes policy. RELEASE HOLD.
