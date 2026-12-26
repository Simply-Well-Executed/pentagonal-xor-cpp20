# NUTMEG WSxS-R01 | CHORUS × BUTTERFLY × FOOTBALL LOOPBACK
SPDX-License-Identifier: 0BSD

RELEASE HOLD. User explicitly extends NUTMEG LR little-endian with RTL big-endian and pairs them respectively with 32-bit and 64-bit profiles. This record supersedes the prospective little-endian-only scope in NUTMEG_CANON.md for this new experimental WSxS profile pair only. The established RV64LE ELF-R03 target and MSVC native profile remain immutable controls, not renamed or overwritten. Prior source snapshot 064ddf27159cc10b888cf39ce8db2e8a82b4e52e.

## Profiles and limits

| Profile | Target | ABI request | Required ELF class/data |
|---|---|---|---|
| LR32 | riscv32-unknown-elf, rv32imac | ilp32 | 1 / 1 (ELF32 / LE) |
| RTL64 | riscv64be-unknown-elf, rv64imac | lp64 | 2 / 2 (ELF64 / BE) |

Both require ET_REL, EM_RISCV=243 and genuine ELF magic. Separate objects, never link them together, no live register or pointer migration. LLVM 22.1.3 operator transcript registered both architectures, not proof of backend/ABI correctness. The RISC-V ratified psABI does not include big-endian ABI: https://docs.riscv.org/reference/abi/status.html. RTL64 is experimental object generation only. Compiler may reject the target; record failure, never substitute a target, flip header bytes, weaken stack protection or promote a failed profile. Microsoft WinSxS binds assembly versions and dependencies via manifests; it is not endian conversion, cannot load 64-bit code into a 32-bit process. Project WSxS is an explicitly named analogy, not a Windows loader change: https://learn.microsoft.com/en-us/windows/win32/sbscs/about-side-by-side-assemblies- .

## METHOD / CHORUS

Width, endian and visual reading direction are distinct. Here LR is the low-significance-first byte lane view; RTL is the high-significance-first byte lane view. Register values are numeric; hardware registers are not intrinsically read in opposite directions. Project-owned bytes use fixed lengths and explicitly selected routes, not host-native structs. Two logical 32-bit wings (low, high) preserve one full 64-bit value: V=(high << 32)|low. LR pair wire bytes: LE32(low) followed by LE32(high). RTL wire bytes: BE64(V). A 32-bit single lane widens by zero extension; narrowing is HOLD if high != 0, with destination unchanged. Full two-wing round trip can preserve every 64-bit value. No implicit truncation.

BUTTERFLY fold/fluttter: stage s=0,1,2 swaps disjoint byte positions i with i XOR (1<<s). The three stages reverse eight lanes, commute and are individually involutions; composition twice restores input. No bit reversal. Example LR pair EF CD AB 89 67 45 23 01 -> RTL 01 23 45 67 89 AB CD EF. COREAO FOOTBALL LOOPBACK explicitly verifies LR pair -> RTL64 -> LR pair -> RTL64, preserving both witnesses. CHORUS API route enum 0 widen (4->8), 1 narrow (8->4), 2 fold pair (8->8), 3 unfold (8->8); returns PASS=0, HOLD=1, REJECTED=2. Exact input/output lengths and nonnull buffers required; caller guarantees readable/writable spans; input captured before commit, overlap safe. Rejection/HOLD leaves destination untouched. This is a local codec, not distributed consensus, cryptography, RPC transport, or remote authority. No network, OS calls, standard headers or allocation added.

## Implementation and next qualification

- include/NUTMEG_WSXS.hpp: pure exact unsigned C++20 codec, reversible permutation, checked narrow, two-wing full-width migration, compile-time known vectors, 64 one-hot values, zero/max, malformed/overlap/canary fixtures.
- labs/MILLETSTONED/NUTMEG_WSXS_CORE.cpp: explicit target/width/byte order compile guards; same pure FASTPI, observer, FLYWHEEL and SHORTESTPI code, plus nutmeg_wsxs_chorus C export. New adapter; existing NUTMEG_ELF_CORE.cpp untouched. ABI widths differ; never transport pointers or assume same calling convention.
- labs/MILLETSTONED/NUTMEG_WSXS_R01_QUAL.ps1: separate opt-in collector on same pinned LLVM pair, explicit new approval, hash/signature continuity, six selected source blob pins, both target triples independently, raw endian-aware ELF32/64 header/section checks and llvm-readobj evidence. Outputs LR32.o and RTL64.o separately and reports any observed named undefined dependencies; neither a zero dependency count nor success on both is presumed. No linking, emulator, target execution, networking or deployment. Compiled fixtures only if relevant compile succeeds. Source authored, not compiled in this review.
- Frozen native R04 receipt in NUTMEG_FASTPI_R04_NATIVE_RECEIPT.md confirms six AMD64 code payloads equal to predecessor; unrelated to RTL target success.

Next: run the new collector from pinned source with explicit experimental approval; inspect both archive objects and all failure records; separately qualify architecture-specific linker, startup, security-runtime ABI, full toolchain, memory and suitable target execution. Cross-target code sizes are not performance rankings. Preserve 0BSD, native MSVC production profile, aggregate 4 GiB admission, LOT41/BUILD-01 and RELEASE HOLD.
