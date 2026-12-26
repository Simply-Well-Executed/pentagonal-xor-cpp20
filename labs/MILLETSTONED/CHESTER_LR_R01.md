# CHESTER LR | presentation designation
SPDX-License-Identifier: 0BSD

RELEASE HOLD. Additive nomenclature record, following CHESTER ELF-R01 HEAD 2f8214d2f905130236e545569873b2cdcc81c44b.

User requested the compact designation L R and removal of DEL and E. Adopt LR as the project-facing display alias only; do not silently redefine the standardized object format. No expansion of the letters LR is assumed.

Canonical wire identification, unchanged:
- Offset 0: 0x7F
- Offset 1: 0x45 (E)
- Offset 2: 0x4C (L)
- Offset 3: 0x46 (F, not R)
- Format: ELF64 little-endian, ET_REL; machine EM_RISCV (243).
- Target: RV64IMAC, LP64. Output filename main.o.

Deleting or substituting any of the four required magic bytes invalidates the ELF signature. A literal LR header (4C 52) would require an independently specified custom format and reader; it is not ELF and is not implemented or authorized as a replacement here. Openness and 0BSD licensing are independent of the identification bytes.

The existing CHESTER-ELF-R01 collector, source pins, binary validation, compiler exception requirement, artifact paths and evidence protocol remain unchanged. LR is not a protocol rename or a change to machine instructions, offsets, security, custody, acceptance criteria or runtime authority. No binaries generated or edited. No compilation or benchmark in this turn.

Specification: https://gabi.xinuos.com/elf/02-eheader.html (ELF identification, magic numbers).
