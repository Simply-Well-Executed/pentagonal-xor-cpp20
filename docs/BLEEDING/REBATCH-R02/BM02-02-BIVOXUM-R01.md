<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# BM02-02 step 5: BIVOXUM reverse Z-CLINE and separate SEED shadows R01

Entry HEAD f8f10717f54f76efe9ea5ba8c89850e56c91ed74, tree dafce5d7e4a7ce5373df01a87613ddfeb3e51d19. User specifies 34 minus two SEED identities, reverse Z-CLINE to 64, separately SHADOW A and B and omit their self shadows to obtain 62, then reserve 0 ROOT and 1 PARENT. [DUPLEX](BM02-02-DUPLEX-DISTURBED-R01.md) remains frozen at 90d94dff8c3385e8600ac10810af8281402f3b5f. [Overlay](../../../shared/BIOFIZZ_BM02_02_BIVOXUM_R01.hpp) and [fixture](../../../tests/BIOFIZZ_BM02_02_BIVOXUM_R01_test.cpp). Prior [VOXUM CAT qualification](../DEBATE_VOXUM_CAT_QUALIFICATION_R02.md) remains separate. This is a proposed project-local address realization, not established numerical Z-CLINE, transport, physical topology, or production adoption.

## Separate accounting

The historical 34 is a count of nonzero (pair,equation) contrasts across 120 pairs, not 34 unique identities. Fresh inspection of that scalar sign-census formula gives eight Boolean ID1 contrasts and 26 algebraic contrasts; neither SEED is itself an equation contrast. Do not subtract seeds from that evidence ledger. Instead define an independent 34-record logical namespace per admitted pair: 2 seed descriptors plus 32 route-cell addresses (16 AB and 16 BA). No claim that numerical values or equations are unique. The full DUPLEX 41-equation record, original routes, source, matrix and historical census remain unchanged.

## BIVOXUM address algorithm

Original payload k=16*r+c, r=0 AB or 1 BA, c=row-major cell 0..15. Reverse Z-CLINE here means address involution x -> 63-x, not rotation or waveform evaluation. Direct expanded IDs 0..31 and shadow IDs 32..63 are disjoint; decode mirrored ID to original route/cell without changing coordinates. Preserve seed descriptors A and B separately. Choose A's self shadow on AB at 63-a and B's self shadow on BA at 47-b. These addresses are distinct even before considering the distinct-cell admission rule. Exclude precisely these two shadow addresses from the active projection, retain their explicit address/tombstone metadata; no physical deletion or erasure. The other 62 route/shadow identities enter active slots 2..63 in ascending expanded-address order. Active slot 0 ROOT, slot 1 PARENT are role markers, not evidence or aliases for either seed. Expanded addresses and active slots are distinct namespaces. ROOT/PARENT do not establish an owner or human relationship. No new journal, BUS, or authority. Source data and role identity remain separately bound.

For A=M02 and B=M20, a=2,b=8, excluded shadows are expanded 61 and 39. Original 32 payload addresses remain, 30 other shadows remain, and two reserved roles make 64 active addresses. Decode preserves route/cell, and inverse lookup returns original expanded ID for all active payload/shadow slots. Both excluded IDs remain in the audit. For the same seed coordinates in opposite declared order, the route labels swap and projection is recomputed; never treat the two route histories as identical. The exact disturbed matrix remains the DUPLEX witness, not a manufactured matrix from the index.

## Evidence and limitations

Executed same-author address model for 240 ordered distinct seed pairs: 15360 expanded addresses, 14880 retained payload/shadow addresses, 480 excluded self-shadow instances, 7680 direct-to-shadow involution checks; each layout has 64 unique active IDs (including roles). This is scheduling arithmetic, not new residual experiments. Native fixture authored complete per-pair address round-trip and guard census, plus one real DUPLEX integration challenge. No native execution, performance, memory or independent oracle claim. No STD/POSIX, allocation or I/O. W64 coordinate math bounded 0..63, guards before index operations. Actual offline MSVC x86/AMD64, independent PENCE, 4GiB aggregate and 4096-byte admission and accessibility pending. No changed lot gates or original source. All prior 34 contrasts are retained. Native NOT_TESTED, acceptance and release HOLD. Chosen, never assumed.
