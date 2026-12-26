# CHESTER R03 native object receipt
SPDX-License-Identifier: 0BSD

RELEASE HOLD. Tested PR #458 HEAD b2660c61ea8617506d065758dfb63e82105bad9e. UTC 2026-12-26T04:51:58.2862862+00:00. Downloaded source archive SHA256 reported 2670070AFDC4815B617024041A1FA1E8E1437004C7A07A2ED95C1AEAC1B7B93C; source archive itself not supplied.

Independent review of supplied CHESTER-FASTPI-R03-EVIDENCE.zip: SHA256 13A69CF0B7DB525890D726529D9D4DBBC826EA29A12225118AC545EF3A711279; manifest SHA256 CE3215E8EF63D504BA89C183D7A8BB43E2FD80F649F25736229FDB45EB884ACD. ZIP CRC clean; 136 file entries, 135 distinct manifest rows, all byte lengths and SHA256 match, manifest only unlisted entry. 36 compile/inspection exit receipts zero. Nine selected source pins match prior tested HEAD; full source/toolchain trust not established.

| Candidate | Code bytes | Object bytes | Ordinary undefined external entries | Import-prefixed entries |
|---|---:|---:|---:|---:|
| R02_CONTROL | 5068 | 44330 | 10 | 4 |
| R03_MAIN | 5145 | 46606 | 10 | 4 |
| C_ENTRY | 5145 | 46610 | 10 | 4 |
| FASTPI_KERNEL | 1114 | 8553 | 0 | 0 |
| SHORTESTPI_PACKED | 54 | 1874 | 0 | 0 |
| FLYWHEEL | 225 | 2017 | 0 | 0 |

All six actual binary headers machine 0x8664 (AMD64 COFF). Independent section/symbol parsing reproduced code bytes and observed undefined names (all zero symbol values). Code witness is SHA256 of little-endian 32-bit raw section lengths plus raw code in section order:
- R02_CONTROL 67A3F8DDAD54B3FAB65C5583A84123D6285B52758F8C6FF32882895FCE7FE7A1
- R03_MAIN and C_ENTRY 3571EBF32447E478C8C6D089A1016ADC96126662E1B8FB7FDC92481A54B5A142
- FASTPI_KERNEL 9D6986D7FD681055FAF7B5D7CE341D1F89B40805E6FF7E4F68170C9521DD1A8C
- SHORTESTPI_PACKED 46FDFC6C91FB9E419CC88E7500C5C3E65FC8DE91BE677FD2ED697AEA8321BC42
- FLYWHEEL 07001F0DE250FA1BB0A304880A801C8EC7E8EF330C6BC1DF6E8D4348F2716C1C

R03 packed SHORTESTPI reduces raw code from historical R02 161 to 54 bytes (66.46%), with zero observed external symbols under /GS. Probe contract changed from five-byte input pointer to packed scalar; table occupies 256 raw .rdata bytes; total object grew from 1608 to 1874 bytes. This is not a runtime ranking. R03_MAIN increased raw code by 77 bytes versus rebuilt R02_CONTROL, ~1.52%; the C_ENTRY raw code witness matches R03_MAIN but object SHA differs. All three full main objects still reference __GSHandlerCheck, __security_check_cookie, __security_cookie, memset, two WATCHGUARD symbols and four Windows imports. Do not remove protection. No actual application execution, link, performance, aggregate admission or release approval. Preserve historical R03 and R02 receipts and LOT41 gates.
