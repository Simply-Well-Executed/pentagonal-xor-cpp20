# BLOCKCHANGE PAGEFILE
SPDX-License-Identifier: 0BSD

Baseline PR #451 eb57d029c5250d2d912f5c6267a3b6abac08a049.
User directed Windows reference limits. x64 reference page 4096 bytes;
allocation granularity 65536 bytes (distinct from page size). Host values
must be verified natively. Ordinary Windows system-managed pagefile sizing
uses max(3 x RAM, 4 GB), normally capped at one eighth of volume; crash dump
requirements can override that. Project applies a conservative cap also
bounded by available space, using binary units and page rounding.
This is not an absolute Windows maximum or access to pagefile.sys.
Source: https://learn.microsoft.com/en-us/troubleshoot/windows-client/performance/how-to-determine-the-appropriate-page-file-size-for-64-bit-versions-of-windows

Journal records 144 bytes: 112-byte canonical body and SHA-256 seal.
Intent/commit bind full datum identity, sequence, generation, page offset,
logical frame extent and digest. Recovery checks aligned 4096-byte allocation
against supplied budget. Verified prefix stops at first gap or contradiction.
Existing compact frame remains 33–41 bytes; allocation and logical extent
are distinct. Existing page table remains unchanged; pagefile-wide allocation
collision checks and durable storage integration outstanding.
FUDGEMEAL and MEMORYGON original headers not found at queried paths;
this is a local contract, not direct integration. No native durability,
eviction authority, CTest registration or execution. RELEASE HOLD.
