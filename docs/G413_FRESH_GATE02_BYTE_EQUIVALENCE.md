# G413-FRESH GATE 02 — direct historical byte equivalence

SPDX-License-Identifier: 0BSD

Scope: 17 original wrappers and seven discovered archived FRESH versions (24 pairs). Prior archive receipt ledger: a516524be0b19be637bd1aeeb60f5f94aefce06b, docs/G413_FRESH_GATE02_ARCHIVE_CUSTODY.md (canonical path/blob mapping). Archive retrieval ref: 9f9e1487c9821f5db13f00b24c8e6324f962846f.

Method: retrieve both original and archive in Base64 via GitHub, remove transport whitespace only, compare encoded payloads exactly, compare returned Git blob IDs and calculate decoded byte length from padding. No source normalization, no POSIX execution, no repository toolchain execution. 24/24 exact payload matches, 24/24 blob-ID matches. Independently recomputed cryptographic hashes and exhaustive recursive tree enumeration are NOT established. This is direct byte equivalence for the enumerated pairs, not proof of all repository history or commit ancestry edges.

## Original wrappers
Original ref for every row: 39ab0e4268133425e2dcc2c5df0af164ea8db79f (pre-retirement custody index, blob d26de014326bca9eeec3aa901f9df541f992b7d7). All 17 index original IDs agree with archive and original retrieval. Archive batch commits: 442d9b1ec3872ad8a55b3f067ba6f0697dadcce6; 93095987e02cfe5a900d832139466f1014aa1056; 39ab0e4268133425e2dcc2c5df0af164ea8db79f. Retirement commit f104f0e11e27f03d11d10a0fcbead3fff7e4fd2e.

| Original under ci/ | Bytes | Payload | Blob ID |
|---|---:|---|---|
| Assemble-Gamp4-Release.sh | 5895 | MATCH | MATCH |
| Assert-AndroidLinux-NoPython.sh | 3051 | MATCH | MATCH |
| Build-GitHubCloud-AndroidLinux-NoPython.sh | 6943 | MATCH | MATCH |
| Build-PlatformMatrix.sh | 4955 | MATCH | MATCH |
| Build-Release-OciPayload.sh | 2129 | MATCH | MATCH |
| Cloud-Repush-AndroidSourceStudy.sh | 5657 | MATCH | MATCH |
| Export-StdFreeInventory.sh | 3323 | MATCH | MATCH |
| Invoke-LocalDocker-Gamp4.sh | 6710 | MATCH | MATCH |
| MagicComb-LicensePolicy.sh | 5148 | MATCH | MATCH |
| Mirror-AndroidSourceStudy-GHCR.sh | 5137 | MATCH | MATCH |
| Promote-VerifiedAndroidLinux-ToDockerHub.sh | 8919 | MATCH | MATCH |
| Run-CloudMagicComb-HeadTail.sh | 12254 | MATCH | MATCH |
| Run-GitHubCloud-Gamp4.sh | 6126 | MATCH | MATCH |
| Run-Native-Macos-Gamp4.sh | 5387 | MATCH | MATCH |
| docker/Build-Android-NDK.sh | 3543 | MATCH | MATCH |
| docker/Run-Gamp4-Container.sh | 4709 | MATCH | MATCH |
| t-cross-posix.sh | 14163 | MATCH | MATCH |

## FRESH historical versions
Original path ci/FRESH-GammaGamma.sh at each listed ref. Archive path and blob IDs in prior ledger.

| Version | Original commit | Bytes | Payload | Blob ID |
|---|---|---:|---|---|
| v1 | a63da626eb22c72b71352167f4f65dd73f43c14f | 2886 | MATCH | MATCH |
| v2 | c9ac166c73ce6711ccbb1f450859e638ac706e29 | 5004 | MATCH | MATCH |
| v3 | 5106a2f04198186558148066fa611c07f6e00c64 | 5172 | MATCH | MATCH |
| v4 | 46202c914d9a528b4a21e94371de01664aadd38b | 5172 | MATCH | MATCH |
| v5 | 8e40d40d8929ee932bfac74a4b4c9d16e70f0439 | 27508 | MATCH | MATCH |
| v6 | 43a068f6efd92cb17f3833a4f9baca1cee56ecb2 | 28628 | MATCH | MATCH |
| v7 | e0ed0cfe6e3c0368023d0bcf9d1c678d422fd4a0 | 41550 | MATCH | MATCH |

Total original payload bytes compared: 219969 (104049 wrapper originals + 115920 FRESH versions). CURRENT and v7 are distinct blobs; no claim of equality between them. No archival mutation. Pre-write main base 4a2c8e459d786cc93791f397e080d980fe08aa96; PR #410 HEAD cc1b2e6bbcaa2c54072a2fe51912075a1aad2cf9. RELEASE=HOLD. GATE 02 enumerated historical byte-equivalence PASS; native independent hash and exhaustive discovery pending.
