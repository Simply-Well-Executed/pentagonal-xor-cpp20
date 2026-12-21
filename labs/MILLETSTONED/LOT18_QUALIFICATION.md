# LOT 18 — native regression custody
SPDX-License-Identifier: 0BSD

RELEASE HOLD. Parent reconciled: 9875e1cd820278ae8f7aa55bdd656fd767e26c3f.
R07 is additive. Existing labs and regression targets retained.

Source compatibility review at parent:
- shared/GLONASS_COOKING11_T_REEL_TIME.hpp: logical journal, explicitly volatile.
- shared/GLONASS_COOKING11_T_MEMORYGON_PREFIX.hpp: independent expected
  manifest, exact verified prefix and partial/conflicting tail distinction.
- shared/THAIZARKEEPERS_RECOVERY.hpp and shared/OPTIMAL_NATIVE_SAVE.hpp:
  immutable generations, recovery distinct from acknowledged save.
- native/BLOCKCHANGE_THAIZARKEEPERS_NATIVE_ARCHIVE.cpp: CREATE_NEW,
  flush, exact readback and retain uncertain files.
R07 follows these contracts but uses a new receipt-specific wire format;
not binary compatible with those existing journals or archives. Direct
adapter integration and independent source review remain open.

Schema: 200-byte canonical little-endian body, 32-byte SHA-256 seal.
Fields include generation, claimed UTC Unix seconds, compiler, target,
FP control, probe/test masks, source HEAD, prior seal, build and test digests.
These fields are caller-supplied claims, not authenticated attestation.
Existing JSTAR independent SHA-256 implementation reused unchanged.
WAL appends a 32-byte commit marker after flushing intent, then flushes
again and reads back. CREATE_NEW prevents overwrite by this API.
Single cooperative writer and trusted private local directory required.
Recovery needs independently supplied expected receipt and predecessor;
readable data never proves earlier flush acknowledgement.
No deletion, repair-in-place, truncation or promotion of partial tails.

Fixtures: every partial prefix length (0..263) and every single-byte
bit-zero corruption (264 positions), plus native duplicate generation,
torn generation and prior generation preservation. Native files use
synthetic claims only, never production receipts. Test directory and
placeholder retained; no cleanup/deletion. Native test not executed.
FP rounding check plus existing probes; full compiler/target/control
capture, authenticated artifact hashes and actual evidence issuance open.
FlushFileBuffers and write-through are OS-level requests, not proof of
power-loss durability. Native crash/power-loss and filesystem qualification
remain mandatory. No automatic release or merge.
