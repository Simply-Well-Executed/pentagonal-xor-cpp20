# PRECISION offline detached evidence importer
SPDX-License-Identifier: 0BSD

Baseline 3af04cfcbdb5208d45ad2eea9e1f1e786be6e6ec.
Bind an operator-observed exit code to exact generated roster label,
expected executable digest and read-only retained log hash.
Reject absent execution assertion, mismatched label, binary mismatch,
out-of-range exit status and failed hashing; preserve output on rejection.
No process launch, shell, network, or automatic publication. Native
adapter uses existing hash_file. Import is not proof of actual execution;
operator custody and independent log/process verification remain required.
Synthetic injected hasher fixture, no filesystem writes.
RELEASE HOLD. Native compilation and runtime results outstanding.
