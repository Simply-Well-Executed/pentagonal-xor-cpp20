# BLOCKCHANGE qualification registration
SPDX-License-Identifier: 0BSD

Baseline PR #451 36373078f8a15678b8286bdc069f2c44ec2cfa27.
Fixed 4 GiB / 4096-byte design unchanged. Eleven executable fixtures,
two runtime registrations each (22 tests), four native translation
units in one static library. Native link fixture invokes invalid inputs
only and must not create files. Existing aggregate PRECISION dependency
discovery includes these targets when BUILD_TESTING is enabled.
No new workflow, network dependency or alternate compiler.
Two passes are repeatability only, not independent builds.

Required receipts: exact commit/tree, native Windows MSVC version,
CMake configuration, target build results, CTest inventory and both
runtime passes with exit status. Native storage roundtrip, power-loss
fault injection, full hierarchy roundtrip, independent review and cGMPx
reconciliation remain separate outstanding requirements.
Registration is not execution; no native evidence obtained.
RELEASE HOLD.
