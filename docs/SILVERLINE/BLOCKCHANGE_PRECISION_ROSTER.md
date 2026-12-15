# PRECISION canonical target roster
SPDX-License-Identifier: 0BSD

Baseline bb006b8dfa4a5fe6d75e1b4063a1c8817c84d56e.
CMake roster is the source of truth for automatic target names and
generated C++ name table. Existing order preserved; new roster test
appended. IDs 1..22, manual disk target ID 65535. Two pass coordinates
per target. Manual labels are evidence coordinates, not CTest entries.
Never reorder/reuse IDs within this protocol; changes require a new
protocol commitment. Registry digest includes ordered IDs, names and
automatic/manual distinction, not the complete environment or corpus.
Exact name matching, duplicate detection and roundtrip regression added.
22 automatic targets, 44 automatic registrations, one manual target
and two proposed manual runs. Native compilation and execution not
performed. No network, no new workflow, no storage mutation by tests.
RELEASE HOLD.
