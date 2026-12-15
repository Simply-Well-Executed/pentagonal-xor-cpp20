# MPEGf / BLOCKCHAIN canonical composite frame
SPDX-License-Identifier: 0BSD

Baseline 7f5873d5b399bdef93dce8adc36dd5dd476ff95a.
200 bytes: 13 little-endian U64 words (104), magazine SHA-256 (32),
DIMEPIECE SHA-256 (32), composite SHA-256 (32).
Body is exactly the existing BLOCKCHAIN commitment preimage.
Validation includes canonical PR/LOT partition, nonzero source/route,
checked accounting subtotal and nonzero evidence references.
Decode is structural only. Detached verification requires independent
composite digest; does not validate underlying media or authenticate origin.
Synthetic roundtrip, existing word-stream equivalence and 200 single-byte
bit flips. No native execution evidence. New protocol fixture, old unchanged.
RELEASE HOLD.
