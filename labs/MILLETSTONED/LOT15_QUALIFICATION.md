# LOT 15 — COREAO numerical propagation
SPDX-License-Identifier: 0BSD

RELEASE HOLD. Parent f0885bf15eef2907346a803aa56ba13950eaab83.
Existing lots remain historical and executable; no old test is silently replaced.

Scale root by exact powers of four into [1,4), bracket root in [1,2],
and rescale by powers of two. Conditional on binary64 round-to-nearest,
gradual underflow and strict operations, interval arithmetic propagates
elementary enclosures through c, c' and c''. Reject singular or poorly
conditioned distance intervals. The midpoint ambiguity radius 2^-46 is
conservative for the normalized square; formal native environment and
proof review remain required. This is not a completed machine-checked proof.
The interval product of a repeated operand may be wider than its true square.
Root interval clamps its lower endpoint to zero for known nonnegative radicands.

Q62 addition/subtraction are exact in range. Multiplication/division use
integer intermediates and one nearest ties-to-odd quantization, not exact
real-valued results when unrepresentable. Symmetric range excludes INT64_MIN.
No saturation or partial publication. Existing unsigned TOOLONG records remain
distinct. 49/5 stays rational. Expanded exhaustive differential testing remains open.

ZED semantic scope and coordinate sector are separate fields; the four physics
scopes are the user's model, not a standard physical classification.
COREAO retains YIN ECONOMICS and YANG AQUAPHORE, concealed CORE presentation.

Native MSVC /fp:strict, CTest and repository-wide integration unverified.
No release authorization. Prior LOT 14 documentation's Taylor remainder claim
requires audit: use explicit factorial bounds rather than assuming 1e-20;
the existing polynomial enclosure is not accepted until corrected/requalified.
