# BITTPARING × ZIPPER × BINDER
SPDX-License-Identifier: 0BSD

Baseline: PR #451 5c34006fc5ea0f55c99de654b9d71563dcf6ba12.
New subframe protocol; existing BINDER schemas unchanged.

Canonical layout: four LE64 words (schema, source record, revision,
folded payload extent), then ZIPPER-folded BITTPARING frame.
External independently retained SHA-256 commitment required for recovery.
Hash consistency is not proof of independent custody or authenticity.
No native disk writes; no mutation of original input; publish only after
identity, extent, seal, inverse fold and canonical pair validation.

BACKCAP calculated subframe comparison uses 48-byte fixed-field baseline
(32-byte header + 16-byte values). Width 8/16/32 yields 35/37/41 bytes.
Outer BOOK/MAGAZINE archives, external seals and persistence overhead
are excluded; these are not measured compression ratios.

SILVERHAND fixture: maximum width roundtrip, missing seal, revision
mismatch, one-bit alteration at each byte, every truncated prefix,
exact extent and invalid-width accounting. Fixture-generated hash
is synthetic evidence only. Native MSVC/CTest not executed or registered.

Integration boundary: standalone BINDER subframe, not yet wired into
BOOK_ARCHIVE_BINDER or cGMPx receipt admission. No canonical LOT assigned.
ZIPPER remains a permutation; no compression qualification.
RELEASE HOLD.
