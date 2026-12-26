# COREAO native boundary R01
SPDX-License-Identifier: 0BSD

RELEASE HOLD. Starting PR #454 HEAD a517b0a0846e516f150b54dbf868002799593ee8.
Native LINKBUS-R01 console receipt 2026-12-26T03:36:54.6472541+00:00; manifest SHA256 00B306CFA3A6FD0B9AB964F1638006C25F5AB22837F6E3B01664C5CB4E6B8C7D; ZIP SHA256 1DEDA8EA936F17E888CDC84FBB9A8471AE2627E90E9A3205A8AFB1D6F6DD6113. Transcript reviewed; ZIP not supplied for this checkpoint. Reported 273 predecessor records, 9 objects, zero undefined-symbol deltas, B/C textual relocation delta zero, A/C 2231, zero unresolved/multiple providers, 64 toolchain binaries inventoried. Index coverage is not executable linkage or trust approval.

## Implementation
- include/pxor_coreao_r01.hpp: five 256-byte lanes per 1280-byte tile, scalar tail; same periodic LUT, no allocations or OS calls in transform. Compile-time source fixtures for boundary lengths, unaligned storage, canaries, involution and scalar expected byte check. No native compilation claimed.
- src/main.cpp: opt-in --bytes N --coreao, optionally --strict-affinity. Default legacy transform and WATCHGUARD entry retained. Exact expected-byte check outside timed transform. Failure returns 5 to WATCHGUARD. Existing byte limit retained. Reported process cycles are not elapsed wall time or isolated instruction counts.
- include/pxor_utf8_r01.hpp: independent explicit-length UTF-16 to UTF-8 converter candidate, rejects invalid surrogates and insufficient capacity before writes, sizing query, no implicit NUL. Not drop-in Win32 ABI, no ACP/flags/last-error equivalence. No integration into JobHost until actual source/call contract reviewed; no existing imports removed. Fixtures authored, not compiled.

## Native authority boundary
32 distinct indexed Windows imports (33 occurrences including shared GetCurrentProcessId) are real OS services, not stubs. Preserve process creation/termination, job assignment/limits, handle lifecycle, disk flush, process accounting, clocks and cookie initialization. Do not emulate success, replace kernel enforcement with arithmetic, or bypass supported interfaces. Optimize user-mode pure work and reduce redundant calls only after profiling and preserving semantics. No changes to frozen JobHost, security objects, default flags, CMake gates, 4 GiB admission, native execution or LOT41 acceptance.

## Handoff
Build existing pentagonal_xor_cli target from this PR source in approved native MSVC environment, pinned CMake 3.30.0, fresh build directory, existing gates. Compare baseline vs --coreao at 0,1,255,256,257,1279,1280,1281,65536,16777216 and 16777217 bytes. Check exit statuses and exact witness, record cycles separately, repeat counterbalanced runs before performance ranking. The extra candidate verification is outside transform timing but inside WATCHGUARD overall measurement. No speed claim until native evidence. Standalone UTF8 header compile-only qualification is separate. No new release authorization.
