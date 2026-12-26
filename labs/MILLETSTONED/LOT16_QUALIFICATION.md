# LOT 16 — adversarial qualification
SPDX-License-Identifier: 0BSD

RELEASE HOLD. Reconciled PR 454 parent: 4d19a3b169d54a04190229062ff6e7df4b045aa3.
R05 supersedes R03/R04 numerical claims for new qualification only.
Historical source and fixtures remain unchanged.

The earlier 1e-20 remainder assertion and 4^34/34! < 1e-17 comment are
not valid conservative bounds. R05 computes 4^35/35! and 4^34/34!
by outward-rounded recurrence. Taylor theorem applies on |x|<=3.142,
with the intervening zero coefficient included. The resulting bound
covers truncation, while the primitive padding is conditional on
binary64 nearest, gradual underflow, no overflow and strict operations.
No native environment attestation or machine-checked proof exists.
Derivative R05 uses nonnegative square enclosures and rejects singular
intervals before division. Existing scaled-root implementation reused.

Q62 oracle uses bit-serial product and wide numerator long division,
independent of production limb product and quotient initialization.
225 boundary pairs and 4096 deterministic pseudorandom pairs compare
both multiplication and division including failure output preservation.
This is authored coverage, not executed evidence or exhaustive proof.
Symmetric range and ties-to-odd retained. COREAO mapping unchanged.
Native MSVC /fp:strict and CTest required; no alternate compiler used.
