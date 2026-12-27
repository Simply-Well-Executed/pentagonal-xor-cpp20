<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# TARGETTING MINIMA SIMPLA V03

RELEASE HOLD. Parent 8ca7d0ffd038ca484b0910904ba06c6b9b183c3a, PR #458. User requests i486 preferred and no unnecessary SSE2 shortcuts. V03 supersedes V02 as prospective minimal scalar profile; V02 and V01 remain historical source/receipt records. Scope TARGETTING/PRECISE and its selected numerical source closure only, not a repository-wide ISA migration.

Choose exact scalar integer C++20, ALONZ WIDE64, compact bounded fields, ordinary arithmetic and existing validation. No explicit SIMD intrinsics, vector-specific numerical algorithms, GPU dependencies, new ISA dispatch or binary translation in this profile. No change to signed residuals, prediction, tolerance, BULLSEYE/BULLHORN/MISS, source identity or security checks. A 64-bit integer can be represented as two 32-bit limbs on a legacy CPU; that is an arithmetic lowering principle, not a claim that an AMD64 executable transcodes itself into i486. MSVC may generate helper routines; dependency and instruction evidence remain mandatory.

Use separate native builds from identical source. Primary AMD64 has no explicit /arch flag in this candidate, but MSVC's default SSE2 baseline is retained by the compiler; removing the explicit flag does not disable SSE2 or prevent vector instructions in codegen, copies, runtime or OS. Legacy MSVC x86 requests /arch:IA32, the documented non-enhanced instruction selection. i486 remains the preferred minimum compatibility objective; i586 is a fallback only with explicit evidence and review. Neither is qualified. No exact i486 target option in documented MSVC /arch selection. A genuine i486 does not execute x86-64 machine code or SSE2 instructions; any actual binary translation would be a distinct technology outside this scope. No change of compiler, OS, native-only policy or release gate.

New isolated ci/biofizz_targetting_minima_simpla_v03 uses V01 regression fixture blob 319f8a935c3a7a61aba62c934b734cba5354da0a, CMake 3.30.0, explicit 32/64 selection, same security and language flags, separate build trees. Existing fixtures may be constant-folded; native qualification must also exercise runtime-dependent inputs and independently inspect generated code and helper/CRT/OS dependencies. Verify effective command lines including inherited options, PE architecture and instruction closure. For a claimed scalar-only numerical path, audit actual generated instructions; no assertion that all compiler output is SIMD-free. For any i486 claim, verify actual minimum instruction set, OS/runtime support and execution on admitted hardware. If this is incompatible with the pinned modern native MSVC environment, HOLD rather than silently switching toolchains or weakening security. Existing 4 GiB aggregate admission and independent PENCE unchanged.

No new numerical experiment, no arithmetic source mutation, no native compile/link/CTest or disassembly; NOT_TESTED. No claim of speed improvement, native i486 support, completed transcode, or SIMD-free binary. No new workflows or lots.

Public compiler documentation verified: https://learn.microsoft.com/en-us/cpp/build/reference/arch-x64 (SSE2 default) and https://learn.microsoft.com/en-us/cpp/build/reference/arch-x86 (IA32 option).
