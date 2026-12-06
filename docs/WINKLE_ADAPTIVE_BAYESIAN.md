<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# WINKLE adaptive Bayesian recovery

Baseline e821a9c8023f2c6a7b2c66e667baa4bc7acca0b0; PR #395. EXPLORATORY; native NOT_TESTED; release HOLD.

[Adapter](../shared/winkle_adaptive_bayesian.hpp) reuses the bounded exact posterior from five_mathematical_models.hpp. Each mechanism identity/revision/protocol has an independently supplied prior and cumulative success/failure history. The posterior mean is (alpha+s)/(alpha+beta+s+f), under a fixed exchangeable Bernoulli mechanism. Different revisions or protocols do not inherit counts automatically. No rounding or floating-point conversion.

Registry capacity nine is an explicit prototype limit, not a retry budget. Append copies the caller-owned snapshot; rejected input returns the original snapshot. Duplicate mechanism keys and reused source/review receipts are rejected. Selection is read-only; switching preserves prior records. No in-place count update or same-key revision replacement is implemented; subsequent evidence for an unchanged mechanism requires a future versioned history contract. Distinct nonzero author and reviewer IDs and receipt IDs are necessary structural checks, not proof of actual independent review or authenticated evidence. Registry-wide invalid input fails closed. Supplied aggregate counts are not independently reconstructed from individual attempt events.

The witness retains the entire existing LANDING by value, including checkpoint and generation custody. It does not certify supplied LANDING authenticity, call LAND/RETAIN, authorize a retry, schedule action, or implement durable storage. Probability never overrides custody; a successful posterior is not release authority.

## Nine synthetic regression fixtures

W01 exact posterior numerator and denominator; W02 separate mechanism selection and cross-mechanism rejection; W03 revision mismatch; W04 protocol mismatch; W05 missing source receipt; W06 missing reviewer receipt, self-review and HOLD; W07 preservation of old snapshot and rejected duplicate; W08 quarantine and checkpoint/generation preservation; W09 no retry authorization even with valid estimate. Nine distinct constexpr functions and static assertions, not executed native tests.

Source: user-supplied recovery paper excerpt Figure 3 and equations 3–5, bibliographic identity unknown; the registry and custody contract are original project-local design, not claimed findings of the paper. No external code or paper text imported. No dependencies, workflows, hardware operation or changes to parent PR #394. Native MSVC compilation, attempt-level custody, durable storage, and independent reviewer authentication remain HOLD.
