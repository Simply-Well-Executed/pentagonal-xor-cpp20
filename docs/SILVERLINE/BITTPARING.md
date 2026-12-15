# BITTPARING
SPDX-License-Identifier: 0BSD

Exploratory station: PACKED × PARing → BITTPARING → ZIPPER → BACKCAP → cGMPx.
Source baseline PR #451 ec6029267504127b0d9b7c420be1169c35250755.

PACKED and PARing are conceptual references; their original implementations
were not located at the queried paths. No replacement identity is asserted.

Protocol v1: pair two unsigned values of declared equal width 0..32 bits,
interleaving A at even positions and B at odd positions. Frame stores one
width byte followed by ceil(2n/8) little-endian bytes; padding is zero.
Decode rejects noncanonical lengths, padding and aliased outputs. No
truncation of input values. Width 32 produces a nine-byte frame.

Exact frame sizes against explicitly chosen 16-byte fixed-field baseline:
width 0: 1 byte; width 8: 3 bytes; width 16: 5 bytes; width 32: 9 bytes.
These are calculated extents, not measured storage or compression receipts.
Identity, revision, framing and custody overhead beyond this standalone
pair frame must be included in any complete archive measurement.

SILVERHAND fixtures propose exhaustive widths 0..4 (341 pairs), maximum
width, canonical known vector, malformed padding, capacity and alias rejection.
No native MSVC or CTest receipt; no build registration yet. No canonical LOT
assignment, ZIPPER compression promotion, or release authorization.
RELEASE HOLD.
