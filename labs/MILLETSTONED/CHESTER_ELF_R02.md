# CHESTER ELF-R02 | LR
SPDX-License-Identifier: 0BSD

RELEASE HOLD. Starting verified HEAD 7fbfd29de7e23fae4df99ea34578d13348169707. User approved LR as the compact project-facing designation and requested a fresh ELF revision and PowerShell pre-flight. Prior CHESTER_LR_R01.md and ELF-R01 protocol remain immutable.

## Explicit delta
- LR is the display alias only. No expanded meaning is assumed. Standard ELF identification remains 7F 45 4C 46. The final byte is F, not R; no standard header bytes are removed or replaced.
- New CHESTER_ELF_R02_QUAL.ps1 preserves the R01 target, compiler flags, five source blob pins, structural checks and independent inspector requirements. New protocol and output paths CHESTER-ELF-R02 and CHESTER-ELF-R02-EVIDENCE.zip under HOME/sf05. Receipts record DisplayDesignation=LR and required canonical magic; successful object inspection additionally records observed magic.
- New CHESTER_ELF_R02_PREFLIGHT.ps1 inventories clang.exe and llvm-readobj.exe from PATH and conventional Windows LLVM/Visual Studio installation roots. Reports paths, file-version metadata, SHA256 fingerprints, same-directory pair count and UTC with +00:00 offset. Does not launch candidate executables, compile, install, download, grant trust, or test RISC-V target support. Discovery is limited to checked locations; absence is not proof of noninstallation.
- No changes to C++20 computational sources, source pins, existing MSVC builds, canonical XAND, ELF-R01, or historical native evidence. No compiler or inspector execution in this authoring turn.

## Handoff
Run the pre-flight from PowerShell 7; return the candidate inventory. The experimental compiler exception remains explicit and limited to the ELF track. Independently approve compiler/inspector paths and SHA256 values and review their DLL/toolchain closure before qualification. Do not equate observed hashes with trusted hashes. Run CHESTER_ELF_R02_QUAL.ps1 with -AuthorizeExperimentalClang and all four approved path/hash arguments only after that approval. RV64IMAC LP64, ELF64 little-endian ET_REL EM_RISCV=243. No WSL, containers, link or execution in this protocol. Generated main.o is the pure core, not a Windows CLI or executable. Source and object acceptance, aggregate 4 GiB admission and runtime ranking remain unestablished. RELEASE HOLD.
