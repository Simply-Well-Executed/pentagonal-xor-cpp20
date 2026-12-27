# CHESTER ELF-R01 | open-format, open-ISA feasibility
SPDX-License-Identifier: 0BSD

RELEASE HOLD. User requests genuine ELF rather than AMD64 COFF. R03 tested HEAD b2660c61ea8617506d065758dfb63e82105bad9e remains frozen, with independent native receipt added in b7072c03351df9829ccd88c698bcb0fa741f82b5.

ELF (Executable and Linkable Format) and AMD64 (x86-64 instruction-set architecture) are orthogonal. ELF may carry x86-64, RISC-V or other machine code. Microsoft /Fo changes the file name, not the format. Microsoft PE/COFF is publicly documented; neither format determines source licensing. To satisfy both the open-format and non-AMD64 intent, propose RV64IMAC, LP64, ELF64 little-endian, relocatable ET_REL, EM_RISCV=243. RISC-V is an open standard ISA, not a guarantee that every hardware implementation is open source.

## Implementation boundary
- src/main.hpp adds opt-in SWE_CHESTER_ELF_CORE to expose the same pure SHORTESTPI/XAND code without CLI Win32 headers and reporting. No XAND implementation duplicated; main.h and canonical shared XAND unchanged. Default Windows CLI includes its original host dependencies. Native R03 receipt remains historical; new header needs fresh native regression. Do not run the historical R03 collector against the changed HEAD.
- labs/MILLETSTONED/CHESTER_ELF_CORE.cpp is a freestanding C++20 adapter for the actual R02 transform, R03 observer, reversible FLYWHEEL and packed SHORTESTPI. Four C-linkage exports, no standard headers, no POSIX interfaces, no OS calls. It is not main.cpp, a complete OS application, a Windows replacement or a bootable executable.
- labs/MILLETSTONED/CHESTER_ELF_R01_QUAL.ps1 prepares a real target compilation with a Windows-hosted LLVM Clang and llvm-readobj, if independently approved. Explicit -AuthorizeExperimentalClang and separately supplied SHA256 pins required. Existing native MSVC-only restriction remains in force for production and historical protocols. This isolated exception must be chosen by the operator, not assumed from tool presence. No downloads, containers, WSL, automatic installation, linking, emulation or target execution. Stack protector retained (-fstack-protector-strong); no promise of zero undefined symbols. No new compiler invoked in this authoring turn.
- Runner checks actual ELF magic, ELFCLASS64, little-endian encoding, ET_REL, EM_RISCV, header and section boundaries, executable section bytes and independent llvm-readobj reports, and the presence of four exports. It records tool hashes, selected source pins, arguments, symbol/relocation reports, UTC, manifest and ZIP. This is structural object inspection, not full ABI/relocation or runtime certification. Review external dependencies and compiler DLL closure independently. On success the genuine main.o is emitted into a new HOME/sf05/CHESTER-ELF-R01 directory, never overwrites R03. It cannot be linked into the existing Windows executable and cannot natively run on x64.
- No third-party source imported or binary committed; 0BSD remains. Neither the MSVC profile nor release gates changed. The cross-compiler is not an equivalent substitute for V16/V15; compare within separately frozen target protocols only.

## Primary references
https://learn.microsoft.com/en-us/windows/win32/debug/pe-format/
https://learn.microsoft.com/en-us/cpp/build/reference/fo-object-file-name
https://gabi.xinuos.com/
https://docs.riscv.org/reference/abi/riscv-elf-object-files.html
https://riscv.org/about/faq/
https://clang.llvm.org/docs/CrossCompilation.html

## Next steps
Approve the narrowly scoped alternate compiler before running the ELF collector, independently pin its binaries and relevant dependencies, download a pinned source snapshot and execute only the object collector. Native MSVC regression remains separate. Future RV64 link, startup and security-runtime contract, independent byte-level oracle execution on suitable hardware, toolchain attestation and aggregate admission require separate protocols. No release approval or runtime ranking. RELEASE HOLD.
