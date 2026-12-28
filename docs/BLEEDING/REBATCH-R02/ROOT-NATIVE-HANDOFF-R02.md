<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# SILVERLINE R02 | BR02-01 / BR02-02 native root handoff

Entry PR703 e1f0ba4d93889185c57b2eec2411cfa2e918532f, tree b4e5ea5241733debb603a46d62dbb172c3c20144. User requests return to main open-PR points. Select the two zero/one roots, rather than extending CRYSTAR or bypassing predecessors. No independent review submissions at entry. [Gate register](GATES.tsv), [root handoff R01](../DEBATE_B01_ROOT_REVIEW_HANDOFF_R01.md), [runtime R01](../DEBATE_B01_ROOT_RUNTIME_R01.md), [standalone build](../../../ci/biofizz_debate_b01_root_r02/CMakeLists.txt). No source/corpus mutation, new acceptance gate, top-level registration, workflow edits or dispatch.

## X1 exact source and runnable handoff

Re-read original L01 header 469a0c12a386df0deb3392183bbd0723e3e09ac0, L01 fixture e8d4576f512ed34a63ca7ca55cfd33f720ccce99, L03 fixture d19b9aeeeb5e048f3ef6c513d0804b467e6a464c, runtime fixture b14ed99d612376a2fde42f0be4a30ed43b26162c and root review links. Runtime header names and flags match; L01/L03 document links and L03 fixture pin verified. Corpus Git blob 66155503367df0b36f741b3837dd9b2142e9a686; SHA-256 8e6baa6aaf95b152ebe4cc5b169a38f5fc97595473cfd06d5162633c3140ad2a; 109046 ASCII bytes including existing line endings. Same-author SHA-256 transcription checked against empty and abc known answers before hashing; local file hash must independently match before admission. A frozen corpus's identity is not evidence of correctness.

Add isolated CMake 3.30.0 project with native Windows MSVC only, explicit width and pointer-width guard, /O2 /W4 /WX /GS /permissive- /Zc:__cplusplus /utf-8 and /arch:IA32 on Win32 only. Existing source guards restrict x86/AMD64; x64 implicit ISA baseline not i486 proof. Three targets use original unmodified fixtures; register two static tests and 1,308 externally driven author-corpus cases per architecture. Corpus digest, header, unique ID, field widths and exact uppercase transport verified before registration. Recomputed author-side classifications: 1,308/1,308 agree, CONTROL=16, OCTET=256, NULL_MUTATION=1020, SENTINEL=16; no new independent cases. RUN_SERIAL and sequential runner reduce overlap but do not prove aggregate memory. CTest only verifies expected zero exits on these corpus rows; it does not prove actual selector, independent oracle, or runtime argument preservation for empty strings. Existing 24 transport challenges stay separate, to be executed with approved argument-preserving runner and exact exit checking. No CMake or native execution performed this turn.

After external verification of exact offline compiler/SDK/linker/PowerShell/CMake/CTest pins, actual aggregate 4GiB incl restart overlap/4096-page admission, fresh approved output paths and independent reviewer-owned post-build expectations, example commands (not executed):
```powershell
cmake -S ci/biofizz_debate_b01_root_r02 -B out/b01-x86 -G "Visual Studio 17 2022" -A Win32 -DB01_BITS=32
cmake --build out/b01-x86 --config Release --parallel 1
ctest --test-dir out/b01-x86 -C Release -j 1 --output-on-failure --no-tests=error
cmake -S ci/biofizz_debate_b01_root_r02 -B out/b01-amd64 -G "Visual Studio 17 2022" -A x64 -DB01_BITS=64
cmake --build out/b01-amd64 --config Release --parallel 1
ctest --test-dir out/b01-amd64 -C Release -j 1 --output-on-failure --no-tests=error
```
Generator shown is illustrative and must match approved installed compiler. Stop on mismatch, no alternative compiler/download/retry. Capture full raw CTest logs, effective commands, actual binary hashes, PE architecture, imports/ISA, actual resource measurements and UTC ZULU per original handoff. Compare each target separately against reviewer expectations. No new native result or root approval.

## X2 current gate evidence (entry HEAD, not new commit)

GitHub PR/push census: 5 successes, 3 failures, 3 pending at retrieval. No interpretation of pending as PASS. PR events may test merge candidates; preserve distinct source identity. [EXCITE](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/52256809368) job 161600817369: 2026-12-28T08:29:29.6706243Z JSTAR process-integrity HOLD, six unverifiable descendant executable paths (cmd, conhost, cmake) after recorded build exit 0. File laps report zero failures; TRIFORCE held; downstream EXCITED skipped. Do not equate successful build exit with process integrity. Next: inspect independently captured process path/lifetime provenance and distinguish absent snapshot from disallowed executable; no weakening the existing fail-closed rule. [HEXADI](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/52256797263) job 161600772868: 2026-12-28T08:28:11.4276932Z offline_pinned_archive_not_staged. Missing archive is not observed wrong digest; stage only independently approved bytes offline. [LADDERDI](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/52256797175): 1 successful rung (UnDecaDi), 8 failed; six diagnostics for OctaDi, EnneaDi, DecaDi, HenDecaDi, DoDecaDi, TriDecaDi show pinned_tool_version_required. HeptaDi raw log inspected separately; NonaDi job 161600772669 shows SELF_EXCLUDE active_node_candidate_exit=1. Preserve exclusion and version gates. No fabricated stage acceptance; EXCITED downstream success does not override earlier native failure. [Checks](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/52256809577) and both [PR-PARITY PR](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/52256809444) / [push](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/52256797271) pending with empty returned job lists at inspection. Historic findings remain separate; no rerun requested.

## X3 disposition

BR02-01/I and BR02-02/I remain independent decisions. Root execution entry package now has a standalone candidate target; no claim of executed CTest, approval, PENCE or actual memory measurement. /V gates remain blocked, then BR02-03/I requires both roots. 0/18 core lots, 0/36 constituent gates, 0/4 LAB lots accepted. No CRYSTAR, original LOTS/VECTORS or SDC mutation. Accessibility: textual IDs, explicit commands and exit expectations, actual assistive review pending. Same-author preparation only; RELEASE HOLD. Failure never becomes policy.
