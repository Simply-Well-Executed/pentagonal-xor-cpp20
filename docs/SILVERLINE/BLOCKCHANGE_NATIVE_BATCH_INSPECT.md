# BLOCKCHANGE native batch inventory
SPDX-License-Identifier: 0BSD

Baseline PR #451 b8b379a2b2a71b4dbd68b288bf552c58759d6f2c.
4 GiB / 4096 bytes fixed. Enumerates up to 4096 journal sequences,
then streams one page at a time under exclusive read handles. Preserves
known allocations after gaps, detects duplicate full datum identity and
physical offsets, distinguishes verified count from contiguous prefix.
Unknown filenames, missing evidence, read failures or invalid extent
prevent consistent observation. No writes, reclamation or retry.
Caller must ensure trusted stable directory and exclusive namespace
custody; directory races and independent authentication not qualified.
No restart write permission. Native compilation, CMake registration,
fault injection and CTest execution remain outstanding. RELEASE HOLD.
