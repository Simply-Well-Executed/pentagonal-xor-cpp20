# MPEGf immutable native envelope custody
SPDX-License-Identifier: 0BSD

Baseline a01ca412f25a8979661d6de77b0a392369333861.
Windows MSVC only. Content-addressed mpegf-<envelope SHA256>.envelope
in caller-owned stable private directory. CREATE_NEW exclusive handle;
exact 312-byte write, flush, seek, extent check, readback, structural
decode and byte comparison, close. Existing names conflict; partial
objects retained. Retrieval is read-only and rejects reparse files,
multiple links, non-disk files and incorrect digest. Output unchanged
on failure. Parent-directory stability is a caller precondition.
Structural envelope agreement is not full coordinator qualification.
No rename, overwrite, deletion or automatic recovery. A truncated object
is uncertain, never silently repaired. Automatic fixture covers invalid
inputs and linkage without disk writes. Actual disk fixture and native
execution remain outstanding. Power-loss durability not established.
RELEASE HOLD.
