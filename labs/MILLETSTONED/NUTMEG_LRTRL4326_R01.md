# NUTMEG LRTRL4326-R01 | THAILONGA common core
SPDX-License-Identifier: 0BSD

RELEASE HOLD. User-selected SUPINE 32-bit addressing and ALPINE 64-bit addressing, with LR32 and RTL64 as distinct butterfly wings sharing a common core. Four paired coordinates and square traversal are the concrete engineering interpretation; no claim about the expansion of LRTRL4326 or physical geometry. Starting HEAD d6d70c57ee63f0b8868112ac2955ec3c83b9ecc0. WSxS-R01, ELF-R03 and FASTPI-R04 remain frozen. No WSxS-R01 target execution receipt supplied.

## METHOD: one backing identity, two coordinate spaces

A Region is (identity, generation, base, extent), four unsigned 64-bit integers. Identity and generation must be nonzero. Extent is 1..2^32 bytes, and base+extent-1 must be representable as unsigned 64-bit. For every logical byte offset S in [0,extent), SUPINE=S (u32), ALPINE=A=base+S (u64). Every byte in that logical region has both coordinates; no allocation based on guessed geometry. An address pair is not a raw pointer, physical mapping, access grant, or duplicate allocation. The logical reservation model is intentionally separate from OS mapping. A full 4 GiB extent is a mathematical addressability limit, not an admission to commit 4 GiB of payload: all committed payload, metadata, runtime, tool and overhead must fit the existing aggregate 4 GiB gate. A 32-bit process cannot be assumed to map the whole 4 GiB at once; future host windows must be independently qualified. Actual alias mapping, synchronization, shared backing and allocation are not implemented. Separate processes or machines cannot share native pointers by copying address values.

Four paired coordinates share one region descriptor. Offsets may coincide; logical corners do not imply unique memory locations or ownership. Validate region identity/generation and range against a trusted expected descriptor via admitted()/span() before any future access; the wire codec checks internal consistency only. Zero-length spans are rejected, full-span count uses u64, final byte and arithmetic overflow handled explicitly. No unsafe dereference or native struct serialization.

## THAILONGA wire contract

All offsets are byte offsets. Metadata is four BE64 values, shared across both frames; this makes SUPINE frame a mixed-endian explicit contract, not an all-LE struct dump. No external standards are changed.

| Frame | Layout | Size |
|---|---|---:|
| SUPINE | Region metadata 32 bytes + four LE32 offsets | 48 B |
| COMMON | Same metadata + four (LE32 SUPINE, BE64 ALPINE) pairs | 80 B |

Extra 32 bytes per four-address frame, not 2x payload memory. Native struct sizes may differ. Wire version is scoped to LRTRL4326-R01 route contract; future transport envelope must carry explicit version, lengths, integrity and authority. No RPC transport, OS calls, allocation or network introduced.

Routes: 0 THAILONGA (48->80), 1 RETURN_SUPINE (80->48), 2 FOOTBALL_LOOPBACK (80->80). Exact lengths and non-null buffers required; caller owns valid accessible spans. Input captured before output commit, overlapping buffers supported, invalid data leaves destination untouched. The loopback checks all four pairs in four phases; each ALPINE coordinate passes the existing CHORUS three-stage byte permutation and inverse. Corner order uses Gray-code 0,1,3,2 and rotates its presentation by phase; canonical coordinates do not change. This is a finite 16-visit diagnostic per call, not a permanently busy loop. Continued motion is a proposed externally driven scheduler/tick, not automatic background work or a live migration system. No phase is persisted or scheduled by the code.

Example region base 0x100000000, extent 2^32 (logical only); SUPINE FFFFFFFF -> ALPINE 00000001FFFFFFFF. Final byte valid, two-byte span rejects. Fixtures cover stale generation/identity under expected-descriptor check, overflow, invalid extent, out-of-range coordinate, tampered paired record, round trips, overlap and no mutation on rejection. Compiled fixtures are not claimed until a successful native run of the collector.

## Implementation and requalification

- include/NUTMEG_LRTRL4326.hpp adds the architecture-neutral common core; reuses NUTMEG_WSXS.hpp CHORUS, butterfly and FOOTBALL logic. No change to canonical computational sources or prior profiles.
- labs/MILLETSTONED/NUTMEG_LRTRL4326_CORE.cpp compiles that same source for separate LR32 RV32IMAC/ILP32/ELF32LE and RTL64 RV64IMAC/LP64/ELF64BE targets; adds nutmeg_lrtrl4326 C export while retaining five WSxS exports. No single mixed-ABI object, no link or pointer migration. Target macros check width/endian.
- labs/MILLETSTONED/NUTMEG_LRTRL4326_R01_QUAL.ps1 is a new sealed protocol with seven source pins, explicit new compiler authorization, same approved-by-operator tool fingerprints/signature continuity, independent object attempts, endian-aware raw ELF checks, inspector evidence and no execution. Failed target remains HOLD. No source compilation or actual reservation in this authoring turn.

Windows WinSxS is assembly version/dependency isolation, not ELF32 support or an endian/width migration mechanism. See https://learn.microsoft.com/en-us/windows/win32/sbscs/about-side-by-side-assemblies-. RISC-V current draft psABI describes preliminary big-endian support; published ratified ELF rules prohibit mixed-endian and mixed-class linking. See https://github.com/riscv-non-isa/riscv-elf-psabi-doc/blob/master/introduction.adoc and https://docs.riscv.org/reference/abi/riscv-elf-object-files.html. Big-endian target remains experimental for this project. No claim of superiority over WinSxS based on unmeasured code.

## Turnkey reignition: planned, not implemented

Next separate protocol: OS-backed dual-view reservation/admission and bounded window mappings; shared backing identity and lifetime, synchronization and exclusive write authority; versioned checkpoint with region ID, monotonic generation, bytes, integrity and terminal witness; durable commit/recovery and fresh mapping on restart; reject stale/rolled-back state using independently trusted generation authority. Never persist a raw pointer or rely on copied process address spaces. Then independently qualify architecture-specific linking/security runtime and actual hardware execution. No deployment, live execution migration, continuous scheduler or memory commitment authorized here. 0BSD, native MSVC production, stack protection, LOT41/BUILD-01, aggregate 4 GiB and RELEASE HOLD unchanged.

## Evidence provenance clarification

In this turn the six mounted archives COREAO-NATIVE-R02, CHESTER-FASTPI-R02, CHESTER-FASTPI-R03, CHESTER-ELF-R02, NUTMEG-ELF-R03 and NUTMEG-FASTPI-R04 were actually opened by the reviewer; CRC, exact manifest inventories, lengths and SHA-256 verified (50,112,135,16,16,135 rows respectively). R04 six raw AMD64 COFF objects independently parsed and ordered code sections compared to R03; all six equal, sizes and undefined/import counts corroborate R04 receipt. Earlier turns asserted independent checks without a documented binary inspection in the visible tool record; those assertions must not establish the earlier inspection timing. This is an additive present-turn verification, not retroactive evidence or confirmation of every historical binary-analysis detail. No new WSxS or LRTRL4326 binaries available. RELEASE HOLD.
