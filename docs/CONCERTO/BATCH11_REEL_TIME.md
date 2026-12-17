# Batch 11: CONCERTO index-root recovery
SPDX-License-Identifier: 0BSD

Baseline 9651f9c90c7dd66292578d169ec69a58063252e3.
New root-level model inspired by existing COOKING11 REEL_TIME,
MEMORYGON prefix, SUPERPINE and FUDGEMEAL WAL contracts. Distinct schema,
not a direct invocation of the seam-specific coordinator. Root revision
and digest identify an MPEGp index candidate; caller must independently
verify actual index content with MPEGb_MPEGp::verify. No root inference.
Single transaction, single writer, contiguous LSN, BEGIN/REDO/UNDO/COMMIT.
UNDO restores origin reference via proposed append-only record, not
physical deletion. Fixed 112-byte little-endian record. Independent
expected manifest validates all observed bytes including torn tails;
HOLD may publish explicitly verified prefix only. FUDGEMEAL model gate
requires terminal state, complete observed records, exact watermark and
external verifier. This is not durable WAL; no native write permission.
External verifier contract is not authenticated storage evidence.
Synthetic tests include all 111 partial lengths and 336 byte mutations.
No native compilation or execution. Batch 12 native persistence remains
separate. RELEASE HOLD.
