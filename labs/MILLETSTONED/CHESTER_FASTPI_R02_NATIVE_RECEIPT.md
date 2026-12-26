# CHESTER FASTPI R02 native receipt
SPDX-License-Identifier: 0BSD

RELEASE HOLD. PR #458 tested source HEAD e2db72df740df79523d189ec7a4347f105577b5f. Native receipt UTC 2026-12-26T04:21:43.0760679+00:00. Source ZIP observed SHA256 CC7DE2BC2F570A8BDFF86B1E571D8EF93AED3751AD5CC93B007230EED0F375EF (console report only).

## Independent archive and binary review
Uploaded CHESTER-FASTPI-R02-EVIDENCE.zip SHA256 7F2F7D27D76330C89A915DDCA0E3EF6882EA70EE714EAE2ACD14E02EBCA719CF. Manifest SHA256 00362F0CC012877773C8CE4F1B4829AFB7F548158E0287274CB04C6E4BD692CC. Both match native receipt. ZIP CRC clean, 113 entries, 112 unique manifest records, all sizes and SHA256 matched, no unlisted entries besides manifest. Eight reported source blob IDs match files read from tested GitHub HEAD; no full-tree attestation. All five compile and 25 inspection exit records are zero; native execution not independently replayed.

| Candidate | Object bytes | Code bytes | Undefined external entries | Distinct import-prefixed names | Compile ms (one observed sample) |
|---|---:|---:|---:|---:|---:|
| DUAL | 63366 | 8242 | 16 | 10 | 1008.4831 |
| R01_CONTROL | 40959 | 5096 | 10 | 4 | 869.2307 |
| FASTPI_ONLY | 44151 | 5054 | 10 | 4 | 865.1700 |
| FASTPI_KERNEL | 7519 | 1024 | 0 | 0 | 504.1091 |
| SHORTESTPI | 1608 | 161 | 3 | 0 | 392.6129 |

Independent standard AMD64 COFF parse reproduces code sizes and code SHA256 (length-prefixed raw IMAGE_SCN_CNT_CODE sections in section-table order):
- DUAL F46926BF5F9DE12D8922F669341BE60C4E27AADDBB7AF153F7867995DD66FACC
- R01_CONTROL C95B211A96BF1501D46F163CCED949D6417CB89606621EC569A0DFDE1915F778
- FASTPI_ONLY C7DF4458DB02DCF33726079A618441423600B529D83CF8F5C822ECDBCFD8B19A
- FASTPI_KERNEL 7BFC792EB43A9F6D88B8D597B1B619CAAD2F118336678045148EC60D96E9BAE7
- SHORTESTPI 4D800A574BF877B745BA74AB4F228C76AEC02733C9AF35A6DC0C5D7B24234ACD

All five .drectve raw sections consist of three spaces. FASTPI_KERNEL has no observed ordinary undefined externals. SHORTESTPI has three: __GSHandlerCheck, __security_check_cookie, __security_cookie. Do not equate zero Windows imports with zero external dependencies. DUAL and both full FASTPI variants retain WATCHGUARD_COUNTER, WATCHGUARD_MAIN, memset and the three GS-related references. R01_CONTROL and FASTPI_ONLY retain exactly GetStdHandle, WriteFile, VirtualAlloc, VirtualFree as import-prefixed references. No SDK or runtime binaries committed.

## Interpretation
Native object qualification EXPECTED_OBJECT_IMPORT_SETS corroborated by independent binary inspection. Successful compilation establishes authored static assertions for tested headers passed, including 243-state SHORTESTPI ICHOR5 fixtures; no actual runtime invocation of the gate is evidenced. FASTPI_ONLY emits 42 fewer raw code bytes than R01_CONTROL (~0.82%), but its total object is 3192 bytes larger. DUAL versus FASTPI_ONLY import-name reduction 6/10=60%; DUAL is not a same-policy performance control. One compile timing per configuration does not rank execution speed. No runtime samples.

Next: preserve current source and evidence, establish independent toolchain/full source/runtime/CRT admission and aggregate 4 GiB enforcement before native link/run; then use existing opt-in chester_fastpi_r02_witness test (four routes, 17 lengths, two rejected-option cases). Measure same-policy R01 versus R02 with repeated counterbalanced trials, separately reporting transform cycles, observation cost and whole-process duration. Do not promote default policy or infer release acceptance from compile-only results. LOT41 and BUILD-01 remain unaccepted; LOT42/43 dependencies and separate LOT44 preserved.
