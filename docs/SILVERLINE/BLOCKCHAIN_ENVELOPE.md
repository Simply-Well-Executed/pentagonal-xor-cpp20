# MPEGf composite evidence envelope
SPDX-License-Identifier: 0BSD

Baseline ff89b6e4451071a961c0d9c57a8b4dadecff60cc.
Versioned 312-byte envelope: 8-byte schema, intact 200-byte MPEGf
frame, 32-byte compartment commitment, five LE64 coordinates
(ledger, chain count, pages, reserved bytes, payload bytes),
32-byte SHA-256 trailer. Body 280 bytes.
The MPEGf custody seal must equal the independently reviewed chain tip.
Compartment report commitment and all three accounting coordinates
must agree. Detached independent envelope and composite commitments
required. Reports are not authentication tokens; actual underlying
review and evidence custody remain necessary. No historical payload
reread or actual native observation implied. Synthetic fixture tests
roundtrip, 312 bit flips, missing chain, wrong tip and reservation.
Existing 200-byte format unchanged. Native execution absent.
RELEASE HOLD.
