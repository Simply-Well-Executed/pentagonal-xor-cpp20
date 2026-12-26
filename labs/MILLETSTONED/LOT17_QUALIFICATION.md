# LOT 17 — binary64, reduced-width and regression custody
SPDX-License-Identifier: 0BSD

RELEASE HOLD. Reconciled parent b77c0c6f9e00b29fb7bef45cad85135da7692f17.
All prior source and targets retained. R06 adds runtime probes for binary64
width, selected nearest-even ties, subnormal arithmetic and precision.
These are behavioral probes, not complete environment attestation.
Native compiler version, target, FP control state and build/test receipts
remain mandatory. No actual native execution claimed.

Independent enclosure witnesses use exact dyadic addition/multiplication,
square range samples, 999 power-of-two root inputs, and a closed-form
derivative case. These are finite witnesses, not a general proof of outward
padding, derivative propagation or platform conformance.

Reduced-width verification exhausts 255 x 255 = 65025 operand pairs
for multiplication and division using direct integer vs serial arithmetic
at six fractional bits. Also embeds each pair exactly into full Q62 and
compares production vs oracle for both operations. 260100 comparisons
in total, excluding earlier tests. Reduced-width quantization is tested
separately; no claim that double rounding is equivalent. Full 64-bit
operand space is not exhausted. No native results yet.

Regression custody stages a complete in-memory receipt and publishes
only after all four groups pass. Rollback, stale sequence and partial
mask rejection fixtures included. This is not durable storage, crash
recovery, cryptographic attestation or release authorization.
COREAO YIN ECONOMICS, YANG AQUAPHORE, concealed CORE unchanged.

The initial LOT 17.04 write returned HTTP 409 because its expected parent
was 41c1c74d400bfee35920238bf8ad87bc4c1b89c0 but the branch was at
b9c3ee4399d4ad02d768e15af27828774f82a721. PR readback and the new
Q62_REDUCED_R06.hpp blob read confirmed 17.03 before retrying 17.04.
The retry was acknowledged at 55df070bf98c3087144663a03c48e3d2837e4144.
No force push or history rewrite used.
