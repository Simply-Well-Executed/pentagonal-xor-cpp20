# BLOCKCHANGE native Windows first-write backend
SPDX-License-Identifier: 0BSD

Baseline PR #451 5fafd18f6b8f8eb8f4bf2bf08e8763e203b1345c.
Fixed 4294967296-byte logical file; 4096-byte blocks. Native Windows MSVC
only, no STL or network. Explicit fresh private local directory contract.
Never opens the OS pagefile. CREATE_NEW only, permanent lock marker,
no deletion, replacement, automatic retry or reopening for writes.

Order: create fresh custody marker, create data file, set exact logical
extent and flush, publish immutable intent with flush/readback, write and
flush full block, read and compare all bytes, close data, publish commit
with flush/readback. Interrupted or ambiguous objects remain preserved.
Only sequence one supported. OBSERVED is not power-loss qualification.
Directory provenance/reparse-point checks are caller preconditions,
not implemented discovery; use only a trusted empty private directory.

This source is not yet registered in CMake or compiled. Native inventory
enumeration, multi-page admission, independent durable evidence, fault
injection and CTest execution remain outstanding. No restart authorization
or eviction. RELEASE HOLD.
