<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# ATOMIC BOND / ALONZ fingerprint custody

EXPLORATORY | RELEASE=HOLD | 2026-12-05

[Atomic bond custody](../shared/atomic_bond_custody.hpp) composes the actual BOND::ALARM, ATOMICTOOLONG::HUALAO and ALONZ ACORN/TREE byte inspection contracts. The existing atomic display marker is U+2263; it is not an occurrence identity. The exact identity tuple is issuer, stream, sequence, all nonzero. The versioned 100-byte fingerprint includes this tuple, continuity handles, protocol, both restoration states, and the original ATOMICTOOLONG source/display/key/validity fields plus presence flags. No native padding, normalization, truncation or hash collision assumption. Distinct registered tuples have distinct encodings; issuer/stream allocation and nonreuse must be established by an external registry. No global uniqueness claim without that registry.

The bounded serialized ledger accepts new IDs, recognizes exact replay, rejects conflicting reuse, holds invalid records and refuses capacity exhaustion. It preserves the original record without overwrite/erase methods. Failed continuity may be retained as evidence. This is a logical append-only API, not indestructible storage, cryptographic authenticity, concurrent atomic publication or a durable journal. Caller must supply synchronization, durable append, crash recovery, backup, authorized retention and independent verification. Ephemeral computation may emit a durable receipt only after that external commit succeeds. ALONZ compares the exact envelope and requires separately supplied Jig and protocol evidence; synthetic fixtures do not establish either for real observations.

[LOIAG](../shared/loiag_custody.hpp) requires the fingerprint's continuity record to match the evaluated witness and the ALONZ envelope to be accepted before positive consolidation. No automatic ledger publication or registry binding is implied. Original BOND, ATOMICTOOLONG and ALONZ algorithms unchanged. No human tracking or ownership semantics. Native MSVC compile, integration, persistent storage and independent rights review HOLD.
