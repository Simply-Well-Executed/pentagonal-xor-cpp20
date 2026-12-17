# Batch 08 catalog materialization and recovery
SPDX-License-Identifier: 0BSD

Baseline e6100a0c28bcf9e95c4b24824c47ce365c3a6e10.
Materializes the existing WIRE_CATALOG commitment stream, not a new
schema: 16-byte header and ordered 64-byte descriptors. SHA256 of
materialized bytes must equal existing catalog digest. Decode requires
independent expected commitment, exact count/extent and valid unique
links. Caller-owned immutable input and disjoint output; no allocation.
All checks precede output publication. Structural admission only;
existing domain decoders and authorization remain required.

DOGMA accounting now optionally includes the catalog itself:
152 + 352*n + sum(sidecar extents) + (16+64*n) + external payload.
No double counting embedded temporal frames. External commitments
and storage framing must be separately accounted for if persisted.
Synthetic fixture tests byte mutation, truncation, resealed duplicate
link and wrong extent, missing seal, capacity, and arithmetic overflow.
No durable persistence, native MSVC or CTest execution asserted.
LADDERDI reference sources unchanged. RELEASE HOLD.
