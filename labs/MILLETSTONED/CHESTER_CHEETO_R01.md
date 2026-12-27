# CHESTER CHEETO R01 | PENTAGONAL-XAND C++20 | FASTPI / STATPI

SPDX-License-Identifier: 0BSD

RELEASE HOLD. New branch from merged main 960d7bf92521af1a838ffe09b7489129f57cd9a4. PR #454 remains historical and merged. No edits to frozen native R02 evidence.

## Source evidence

COREAO-NATIVE-R02 receipt UTC 2026-12-26T03:58:06.3338785+00:00. Archive SHA256 5D7984A6A386B58C9A477B4D0D09031D4FA1A0AF6C20CB29B21A852B0F794560; manifest SHA256 6105CDFD7B6F7A9C8408CFB64719E55053615B0F440EDD49BA8643259321EFBC. Independent archive inspection: CRC clean, 51 entries, 50 unique manifest records all match lengths and SHA256, no unlisted entries besides manifest. Both AMD64 objects independently parsed, raw code section witness matches native receipt.

| Object | Code bytes | Object bytes | Undefined external entries | Import-prefixed entries |
|---|---:|---:|---:|---:|
| COREAO_MAIN.obj | 4266 | 32001 | 16 | 10 |
| COREAO_UTF8.obj | 642 | 2979 | 0 | 0 |

MAIN still has observed memset, stack-security and WATCHGUARD dependencies. Object imports are not the entire executable import table and do not establish runtime cost. No executable linkage or native application run occurred.

## Native boundary and adopted policy

The user requests main.h, pentagonal-xand-cpp20 and wider FASTPI adoption. Here FASTPI and STATPI are proposed CLI-local scheduling/report policies only; do not alter geometric FASTPI/LONGPI or invent a STATPI mathematical constant. C++20 does not require a main header. main.h is a project organization and specialization decision; no intrinsic speed claim for the header itself.

| R02 import | Proposed FASTPI-only source treatment |
|---|---|
| GetCurrentProcess | Omit optional priority request in this translation unit |
| GetCurrentThread | Omit optional priority/affinity requests |
| SetThreadPriority | Omit optional priority request |
| SetPriorityClass | Omit optional priority request |
| GetCurrentProcessorNumberEx | Omit optional affinity selection |
| SetThreadGroupAffinity | Omit optional affinity request |
| GetStdHandle | Retain actual output authority; one lookup per successful FASTPI report |
| WriteFile | Retain actual output; bounded report batching and partial-write progress checks |
| VirtualAlloc | Retain actual OS page allocation beyond fixed 16 MiB buffer |
| VirtualFree | Retain matching OS release |

Do not invent successful priority, affinity, file output, memory, timing or security results. Retain 256 MiB payload limit, WATCHGUARD entry, security instrumentation, original XOR arithmetic, existing STATPI default, untrusted trial semantics. FASTPI rejects explicit strict affinity rather than ignoring it. FASTPI-only also rejects STATPI. Other translation units can still require any of these APIs. No direct syscalls, replacement Windows ABI stubs or CRT/security bypass.

## Implementation

- src/main.h: local policy and parsing; bounded report buffer; checked Win32 publish boundary; reuse the existing five-input GLONASS::J3W5LA::PENTAGONAL_XAND (not XNOR); fused scalar expected-byte validation and legacy witness. Header fixtures cover all 32 local Boolean gate combinations, numeric/hex formatting, capacity rejection, witness and corruption.
- src/main.cpp: compile-time specialized FASTPI/STATPI paths. FASTPI bypasses optional scheduler hints, merges verification/witness passes and batches successful report output. Local XAND requires arguments, bounded buffer, byte correctness, valid WATCHGUARD counter and report capacity before normal report publication. Actual output success is an additional postcondition, not proof of transactional I/O. No report is guaranteed atomic on OS write failure. Legacy STATPI transform and reporting remain the control.
- Optional CMake target chester_cheeto_fastpi with SWE_CHESTER_FASTPI_TARGET=ON; compile definition SWE_CHESTER_FASTPI_ONLY=1, /GS /Ob0 /options:strict /WX. Existing /O2 CMake configuration and runtime linkage policy retained; no assertion of CRT-free executable.
- Native witness CMake test is separately opt-in with SWE_CHESTER_RUNTIME_TESTS=ON and BUILD_TESTING=ON only after external admission. It compares 11 lengths across three routes and rejects incompatible options. Source fixtures and test authored, not run.
- labs/MILLETSTONED/CHESTER_FASTPI_QUAL.ps1: pinned source/toolchain continuity, same strict /O2 /Ob0 settings for dual and FASTPI-only object builds, import delta, COFF code witness, UTC and manifest readback. It is diagnostic only; no link or execution.

## Handoff and acceptance

From a byte-exact source archive of this branch, run labs/MILLETSTONED/CHESTER_FASTPI_QUAL.ps1 with native x64 MSVC Developer PowerShell. The script uses its own repository-relative source path, writes a fresh CHESTER-FASTPI-R01 evidence directory under HOME/sf05, and does not overwrite predecessor evidence. Expected direct import set is 10 for dual and 4 for FASTPI-only; deviation is review, not forced success. Runtime comparison must use same engine, lengths, measured workload and repeated order, distinguishing compilation time, transform cycles and end-to-end cost; FASTPI skips scheduling hints, so runtime conditions may differ. No runtime superiority claimed.

Independent toolchain trust, full tree attestation, CRT authorization where applicable, aggregate 4 GiB admission (including observer/launcher), native linking, lifecycle and BUILD-01 remain outstanding. Existing LOT41/42/43 sequence preserved; LOT44 separate. Release HOLD.
