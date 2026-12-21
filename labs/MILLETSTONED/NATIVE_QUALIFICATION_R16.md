# SILVERHAND native acceptance requirements
SPDX-License-Identifier: 0BSD

RELEASE HOLD. Native Windows MSVC C++20 only, CMake 3.30.0, offline build and execution, 0BSD project code. No alternate toolchain or container substitution.

Configure: cmake -S labs/MILLETSTONED -B build/milletstoned
Build: cmake --build build/milletstoned --config Release
Test: ctest --test-dir build/milletstoned -C Release --output-on-failure

Capture immutable HEAD, UTC +00:00, compiler and CMake versions, architecture, flags, binary hashes, complete configure/build logs and all CTest results. Preserve failed logs and frozen references. Require independent authentication and native persistence fault-injection evidence, property dataset qualification and AIRGAP closure before release. Synthetic receipts are not execution attestation. No native execution observed.
