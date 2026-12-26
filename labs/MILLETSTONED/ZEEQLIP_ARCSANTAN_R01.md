# ZEEQLIP R01: protected-linkage evidence and ArcSanTan LAB
SPDX-License-Identifier: 0BSD

PR #454; predecessor HEAD d536052035b6dca2a2a2a041c4f09cdff1ac1a6d.
RELEASE HOLD. Additive diagnostic record only; no frozen source, build gates, or charter changes.

## Evidence checkpoint
Native receipt 2026-12-26T03:00:16.6322108+00:00. Uploaded ZEEQLIP-PROBE-08-10-EVIDENCE.zip SHA256 196CC19E82E1BC57F95FE3AB529D977DF3218FB5C0E7911F1ED7BFD09DB7805E independently matched; ZIP CRC clean. All 54 manifest-listed files matched size and SHA256.
- PROBE-08 (10): 21BC8814C7A13684FE8EEDA6A0FDFE36C16EBF026B17811C353C4E3EA2C4234B
- PROBE-09 (11): F78B9BBA7830F2471A7492A71F2E1273FE4605199F8AF1B495DC97A47EF9583E
- PROBE-10 (33): 3346E6C5150211A56DF68181859DE78D36862E6D089F4CDEA9F019544B98D89B

PROBE-05 protected candidate /O2 /GS /Zl preserves security references while omitting observed default library directives. PROBE-08 reports 34 direct externals (29 Win32 imports, four security symbols, __ImageBase). PROBE-09 reports 29/29 indexed SDK providers; subsequent console preflight reports three additional providers (GetCurrentThreadId, GetSystemTimeAsFileTime, QueryPerformanceCounter). These are not linked imports.

Independent binary COFF symbol-table parsing of the five uploaded AMD64 objects confirms seven required definitions and the following undefined external sets. Archive offsets are reported provenance, not independently checked against the original full LIBCMT archive.

| Member | Offset | Bytes | SHA256 | Undefined externals |
|---|---|---:|---|---|
| CHECK | 0x4AAD9A | 2026 | E1FAB05BA1A00C28D86ABE7AEAF332F792BED823FA84DB08EB8AA86D0E1E1E15 | __security_cookie; __report_gsfailure |
| COOKIE | 0x53589C | 1506 | E16CD421C3D9B958540F4E64EF7AC33250FFA68F297C78A8A955FB8DB4223AFC | none |
| HANDLER | 0x4BE8BE | 31803 | 656920EDEBE53C92272893A542706AF7FCFC8972525BAC1EA88588631DAF06D1 | __security_check_cookie; __ImageBase |
| INIT | 0x52C6EE | 17337 | F5AADAB198573D8E5F50AF63E656C2EE893D1E8A3CCC691CF2052FE9974F9D7A | __imp_QueryPerformanceCounter; __imp_GetCurrentProcessId; __imp_GetCurrentThreadId; __imp_GetSystemTimeAsFileTime; __security_cookie; __security_cookie_complement |
| RANGE | 0x530AE4 | 19835 | 3FEC3F5C9802E578CC9DA9F974EA49E53FA752E0FA0BD17763F798FDB817C923 | none |

RANGE defines __report_rangecheckfailure and __report_gsfailure; COOKIE defines __security_cookie and __security_cookie_complement; CHECK defines __security_check_cookie; HANDLER defines __GSHandlerCheck; INIT defines __security_init_cookie. Total payload 72507 bytes. Symbol-name closure candidate only; linker, relocations, weak symbols, runtime behavior and initialization not qualified. Extracted Microsoft CRT objects remain CRT-derived; do not commit proprietary binaries or assume redistribution/CRT authorization.

## ArcSanTanSinSanSinSanTan (EXPLORATORY)
User-defined angular domain [-45,180] degrees inclusive; reject 181 and values below -45. SAN equilateral reference 60 degrees, squared sine 3/4, squared cosine 1/4, squared tangent 3. Inverse sine alone is ambiguous beyond 90 degrees; proposed branch witness is cosine sign. Tangent singular at 90 degrees; do not divide by zero. Geometry does not resolve PE linker symbols.
User-defined percussion clock 900 BPM and four-step chant to nine-move dance charter, inspired by Single Ladies choreography (no reproduction). Assuming equal slots and one beat per chant step: 15 Hz, beat 200/3 ms, charter 800/3 ms, slot 800/27 ms, move frequency 135/4 Hz. Ratio 9/4 = 2.25, distinct from 9 3/4 = 39/4 = 9.75. Platform Nine and Three-Quarters is a fictional naming analogy, not a mathematical identity.
User's V8 ENGYNES / YIN-YANG COREAO model: V1 through V16 scaling around V8, paired V16 -> V32 candidate. Proposed discrete levels 1,2,4,8,16,32 (doubling/halving); not evidence of physical cylinder counts, aircraft architecture, or engine performance. Actual mapping between 9/4 dance ratio and power-of-two levels remains undefined. Preserve independent identities and routes; no substitution for measured process state.

## Next gates
1. Verify raw archive provenance and SDK architecture/coverage; independently approve complete compiler/linker/toolchain trust inputs.
2. Decide CRT policy explicitly; no silent exception, no dummy security functions, no /GS- production promotion. Design a separate protected startup candidate with correct cookie initialization before entering protected code; preserve frozen JobHost source.
3. Only under authorized dependency policy, link a new diagnostic candidate and inspect map/imports/relocations and security initialization; do not infer execution from linking.
4. Native aggregate 4 GiB admission (including observer/launcher scope), two-sweep ZEEQLIP lifecycle, scoped custody and anti-rollback evidence, then BUILD-01 and existing LOT41 acceptance gates. Preserve LOT42/43 dependency order and proposed LOT44 separation. No native execution or acceptance claimed.
