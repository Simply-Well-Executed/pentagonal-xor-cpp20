# OCTANE V16 x V15: R03 qualification
SPDX-License-Identifier: 0BSD

PR #454; predecessor HEAD 18ef21e4bda9ba09c3b4a8244ae9fbaf658e27ac.
RELEASE HOLD. Additive LAB evidence and opt-in candidate specification, not a production build flag change.

## Native receipt and independent inspection
UTC 2026-12-26T03:30:27.7254897+00:00 (native receipt).
Archive OCTANE-V16-R03-EVIDENCE.zip SHA256 34B839391150615A46722EC464A7E0DDA71805B6A02B5A18777DBB86B1DC51E3.
Manifest SHA256 E90DD3B74C0C7E53CCCA50FF72CAE0FFD8B4D1DC7E00DAA6A0BACCB2042D7ED2.
Independent ZIP inspection: CRC clean, 203 entries, 202/202 manifest records matched lengths and SHA256, no unlisted files besides manifest. All nine AMD64 COFF objects independently parsed. Native predecessor verification 857 records is reported, not independently rerun here.

| Candidate | Flags | Matches | Median compile ms (native recorded) | Raw code bytes |
|---|---|---:|---:|---:|
| A-ORANGE | /O2 /options:strict | 3/3 | 247.2737 | 15365 |
| B-ORANGE | /O2 /Ob0 | 3/3 | 192.0178 | 9760 |
| C-GREEN | /O2 /Ob0 /options:strict | 3/3 | 188.584 | 9760 |

Code witness: concatenate each IMAGE_SCN_CNT_CODE section's little-endian uint32 raw size and raw payload in section-table order, then SHA256. A (all three) CDD59BFE5ADEE8AA1071F7DD9C3256574D58A68E15F508F9622B86740180A75E. B and C (all six) CA26F580EE3737F7FF88CD3110254C1DFB1AAFB06275B9C2EDFD91A9F7A197B2. Independent COFF symbol parsing observes 34 undefined external entries in every object, including security cookie and check references. This is not proof of relocation equivalence or security correctness.

## Candidate profile
V16 strict boolean + V15 compact code: /TP /std:c++20 /Zc:__cplusplus /GS /Zl /WX /O2 /Ob0 /options:strict.
Compile-only laboratory uses /c and /Fo; unified executable candidate may omit /c and pass explicitly authorized linker inputs. Do not replace historical objects or promote candidate to default before acceptance. V13 (/O2 /Os, 8926 code bytes in reported R02) remains a geometry/reference control excluded from preferred selection by user choice, not proven defective. R02 reports repeated /O2 and ignored /OO /O0 /O3 /O4 sequences match O2 code payload; strict variants reject. Do not promote unsupported flags. R01/R02 evidence remains frozen.

## Shared LINK bus next
Treat C-GREEN as a proposed optimization profile in a new experiment ID, not a mutation of the frozen R04 27-cell matrix. Use fresh per-cell directories, explicit shared linker provenance, /GS and /NODEFAULTLIB. Re-census undefined symbols and relocation/provider obligations for candidate before any link. Preserve CRT authorization and independent toolchain trust gates; do not substitute stub security routines. No CRT-derived binaries committed. Native build timing is not runtime performance; 3 samples per route are preliminary. No native linking, application execution, aggregate 4 GiB admission, two-sweep ZEEQLIP lifecycle or BUILD-01 acceptance established. Preserve LOT41 prerequisites and LOT42/43 dependency order; LOT44 separate. Release HOLD.
