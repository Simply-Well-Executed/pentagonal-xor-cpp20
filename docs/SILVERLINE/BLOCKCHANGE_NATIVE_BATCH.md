# BLOCKCHANGE native fresh batch
SPDX-License-Identifier: 0BSD

Baseline PR #451 ae5254b380e3cb098a9cb8ba3bc2806e89d52ca0.
4 GiB logical data capacity, 4096-byte pages unchanged.
Native Windows adapter connects the existing SESSION and writeback
contracts to one exclusively opened backing file and immutable sequential
journal files. Fresh trusted empty private local directory only; stable
parent path and immutable input are caller preconditions. No reparse
point or directory provenance discovery is supplied here.

Preflight validates all frames, consecutive sequences, distinct physical
allocations and full datum keys before file creation. Batch limit 4096
transactions, separate from the 1048576-slot address space. No dynamic
sizing or heap allocation. Holds on first uncertain transaction; preserves
all files and returns observed prefix count. No retry, deletion, reopening,
eviction or OS pagefile access.

Existing first-write inspector does not qualify a multi-sequence store.
Native multi-sequence inspection, CMake registration, MSVC compilation,
CTest execution and power-loss evidence outstanding. No LOT assigned.
RELEASE HOLD.
