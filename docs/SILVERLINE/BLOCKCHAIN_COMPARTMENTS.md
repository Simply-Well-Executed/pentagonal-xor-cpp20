# MPEGf compartment persistence binding
SPDX-License-Identifier: 0BSD

Baseline 7c622f269bc13eb6f33410c6980c149222a7ea19.
New detached proof protocol: domain LE64 0x534c434f4d500001,
magazine digest, LE64 count, canonical book-major INTENT frames.
Each row requires explicit expected journal coordinate, matched intent
and commit, exact full compartment identity and seal, valid BINDER
payload, canonical 4096-byte block and zero padding. Duplicate physical
offsets or full keys rejected. Exact payload and reservation accounting.
Independent commitment required; no changes to existing 200-byte MPEGf
wire or frozen corpus. This is a separate evidence commitment, not yet
embedded in MPEGf. No proof of actual disk reads or durable persistence.
Native compilation and execution outstanding. RELEASE HOLD.
