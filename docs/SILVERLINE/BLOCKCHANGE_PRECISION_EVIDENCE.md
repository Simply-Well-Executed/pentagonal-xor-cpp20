# PRECISION exact-HEAD evidence admission
SPDX-License-Identifier: 0BSD

Baseline 212a4eaaaa9e0898908d074e77c3f6d2037c8c26.
Machine-readable bounded C++20 model for detached qualification receipts.
Commit/tree use 20-byte Git SHA-1 identifiers; configuration, protocol,
executable and log commitments use SHA-256. Numeric target identifiers
must be bound by the externally frozen protocol to exact test names.
Two pass coordinates per target supported; caller supplies complete roster.
Reject duplicate/unknown receipt coordinates and incompatible executable
digests across repeats. Distinguish not-run, passing, failing, invalid and
missing evidence; conserve totals. No mutation of output on roster rejection.
Synthetic fixture covers all five outcomes, duplicate and binary mismatch.
This is admission consistency, not evidence collection or authentication.
A supplied log digest and exit code are claims until independently verified.
No changes to existing frozen corpora. No native results obtained.
After registration: 20 automatic executables, 40 automatic runs and one
manual disk executable with two proposed runs. Six native translation units.
4 GiB / 4096-byte design unchanged. RELEASE HOLD.
