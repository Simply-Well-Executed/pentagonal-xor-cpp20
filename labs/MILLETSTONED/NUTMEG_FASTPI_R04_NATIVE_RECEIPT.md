# NUTMEG FASTPI-R04 | native object receipt
SPDX-License-Identifier: 0BSD

RELEASE HOLD. Tested source 064ddf27159cc10b888cf39ce8db2e8a82b4e52e. Operator UTC 2026-12-26T05:27:21.4883822+00:00. Operator reports six expected import sets, nine selected source blobs, /GS, no link or execution.

Actual uploaded NUTMEG-FASTPI-R04-EVIDENCE.zip independently opened in this review. SHA256 C0F05657787E536C0F18D9E3176831E5A93BED5EA5FCDD390EAF58E499F74764. CRC clean, 136 entries, 135 manifest rows; exact inventory and all lengths/hashes match. Manifest SHA256 F9DB8BCB2A14C4163EC5ABD202948F07012ADCDC519B82CD195A3F834464A33F. All 36 compile/inspection exit receipts zero. Independently parsed raw COFF headers, sections and symbol table for six AMD64 objects, corroborating the recorded code hashes and distinct undefined/import-prefixed counts. Compared actual ordered executable section byte arrays with mounted CHESTER-FASTPI-R03 objects: each of six matches exactly.

| Candidate | Code bytes | Object bytes | Distinct undefined | Import-prefixed |
|---|---:|---:|---:|---:|
| R02_CONTROL | 5068 | 44224 | 10 | 4 |
| R03_MAIN | 5145 | 46487 | 10 | 4 |
| C_ENTRY | 5145 | 46495 | 10 | 4 |
| FASTPI_KERNEL | 1114 | 8521 | 0 | 0 |
| SHORTESTPI_PACKED | 54 | 1869 | 0 | 0 |
| FLYWHEEL | 225 | 2009 | 0 | 0 |

Earlier provenance note: this review actually opened the mounted COREAO-NATIVE-R02, CHESTER-FASTPI-R02, CHESTER-FASTPI-R03, CHESTER-ELF-R02 and NUTMEG-ELF-R03 archives and checked all 50/112/135/16/16 manifest rows and CRCs respectively. This establishes the checks at this review, not the timing of any earlier claim. Raw ELF code hashes independently recomputed for both ELF objects: FC5BFA82FFC7BB4D3E4DD706C6DD5F6A5E2DECC261E8B324F28BDC8D1E07E5FD. Other historic details not rechecked retain their limitations.

Native regression passes the reported object import sets and independent code comparison. Compiler/source archive bytes, whole tree, full toolchain, linked image and runtime are not attested by this ZIP. Preserve /GS, all release gates and prior evidence. No runtime ranking or link acceptance.
