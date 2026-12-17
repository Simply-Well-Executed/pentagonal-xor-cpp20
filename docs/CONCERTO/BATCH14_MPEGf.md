# Batch 14: CONCERTO MPEGf / BLOCKCHAIN / ATOMIC
SPDX-License-Identifier: 0BSD

Baseline 2c3bf0a4c87d5f0acfe2784aa0f3ca90fc31657e.
Separate CONCERTO envelope, not a mutation of existing SILVERLINE
312-byte envelope. Ten LE64 words plus index-root and chain-tip digests
make a 144-byte body; 32-byte body SHA256 gives 176 bytes. Recompute
MPEGp index against independent anchor, journal receipt and history
payload against retained evidence, complete DIMEPIECE chain and payloads,
and require terminal journal root equal to index commitment. Verify
envelope against independently retained body seal and recomputed bytes.
ATOMIC means transactional publication of in-memory output only.
Synthetic index descriptors and receipts are not native evidence.
D07/D08 source availability, domain checks, authenticated actors,
physical archive emission and crash-safe persistence remain separate.
Existing SILVERLINE protocol and historical LOT roster unchanged.
No native MSVC or CTest execution. RELEASE HOLD.
