# THAIZARKEEPERS canonical observation archive
SPDX-License-Identifier: 0BSD

Baseline f0c029765429fa4d3302c3314dfaebf535324022.
Fixed 4 GiB / 4096-byte pages unchanged.
Canonical 176-byte diagnostic receipt: 144-byte little-endian body and
32-byte SHA-256. Encodes logical clock, source/revision, expected count,
observed counts, QJECTS conservation and qualification state.
Rejects inconsistent accounting and checksums. Caller-declared coordinates
are not authenticated; checksum is not a signature. No disk publication,
native acknowledgement or restart permission. Fixture covers roundtrip,
every byte position and inconsistent reserved extent. Native MSVC/CTest
execution outstanding. RELEASE HOLD.
