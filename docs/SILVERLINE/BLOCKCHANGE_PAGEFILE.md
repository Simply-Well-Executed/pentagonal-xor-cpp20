# BLOCKCHANGE PAGEFILE
SPDX-License-Identifier: 0BSD

User-directed fixed design constraint, 2026-12-14.
PAGEFILE_BYTES = 4294967296 (4 GiB); PAGE_BYTES = 4096;
PAGE_COUNT = 1048576. No RAM, volume or free-space sizing formula.
Allocation granularity remains 65536 bytes, distinct from page size.
This is an application design limit, not a Windows OS maximum or access
to pagefile.sys. Physical allocation can still fail.

Supersedes the dynamic sizing policy at commit
307dd013c5d4c5204271b609d72c4424e2f39768. Previous source and fixtures
remain in Git history; new boundary fixtures are not comparable to the
superseded sizing policy.

Journal records remain 144 bytes: 112-byte canonical body and SHA-256 seal.
Intent/commit bind full datum identity, sequence, generation, page offset,
logical frame extent and digest. Recovery checks aligned 4096-byte allocation
against the fixed 4 GiB boundary. Verified prefix stops at first gap or
contradiction. Existing compact frame remains 33–41 bytes.
Pagefile-wide allocation collision checks and durable storage remain outstanding.
FUDGEMEAL and MEMORYGON direct integration, native MSVC and CTest
registration/execution remain outstanding. No eviction authority.
RELEASE HOLD.
