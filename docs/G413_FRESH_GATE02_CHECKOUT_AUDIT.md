# G413 FRESH — raw checkout custody audit

SPDX-License-Identifier: 0BSD

Audited ref: `8fcf553d2d063d19fd6a3063b02601a6a74fa3f5`. Scope: precisely the 24 historical archive paths in `include/FRESH_GitBlob_Historical.hpp` and `docs/G413_FRESH_GATE02_ARCHIVE_CUSTODY.md` (blob 41abece6f5461ff458dc5cea8d4172eb89665b38).

## Observed Git object evidence

Retrieved all 24 paths at the audited ref in Base64. Decoded payloads without text normalization, counted bytes, LF, CRLF, standalone CR and NUL; reconciled each returned blob identity with the prior ledger. All 24 matched their expected blob IDs and byte lengths, all begin with bytes 23 21 2F 62, all end in LF; zero CR, CRLF and NUL throughout. This is not independent SHA-1 recomputation.

Root .gitattributes blob a5135bc1b56493c66e68de8eaa112ad3215ca7fe contains only LICENSES/** -text and LICENSE -text. GitHub returned 404 for Archive/.gitattributes, Archive/Retired/.gitattributes, Archive/Retired/ci/.gitattributes and Archive/Retired/ci/docker/.gitattributes at this ref. No matching tracked rule was found for any audited archive. Local info/attributes, global/system attributes, filters, working-tree encoding, Git configuration, and actual checkout bytes were not inspected.

| ID | Archive path | Expected Git blob | Bytes | LF | Predicted bytes if every LF becomes CRLF |
|---|---|---|---:|---:|---:|
| P01 | `Archive/Retired/ci/t-cross-posix.sh.txt` | `e2d949f719f4d3d23106e53f2db554723a518aac` | 14163 | 324 | 14487 |
| P02 | `Archive/Retired/ci/Build-PlatformMatrix.sh.txt` | `a02f5185182836422a60d94def0edb8dd9080359` | 4955 | 114 | 5069 |
| P03 | `Archive/Retired/ci/Run-GitHubCloud-Gamp4.sh.txt` | `4d202ba79a80fd6e7759c11a7019c7b60fc37b25` | 6126 | 124 | 6250 |
| P04 | `Archive/Retired/ci/Run-Native-Macos-Gamp4.sh.txt` | `1910defc7140ad98f858e256156b78abbfa980c4` | 5387 | 117 | 5504 |
| P05 | `Archive/Retired/ci/Assemble-Gamp4-Release.sh.txt` | `1f2cadfe17b79270207af7ec73e4e90e8c78f245` | 5895 | 105 | 6000 |
| P06 | `Archive/Retired/ci/Export-StdFreeInventory.sh.txt` | `b86344a9027254967bbb4196a145f5a0d0488f2e` | 3323 | 69 | 3392 |
| P07 | `Archive/Retired/ci/MagicComb-LicensePolicy.sh.txt` | `42fe70200a75801fb0682fa1c4fc3047333aab3f` | 5148 | 74 | 5222 |
| P08 | `Archive/Retired/ci/Build-Release-OciPayload.sh.txt` | `2c1f31d88f61538ed250af3380c7312328e509f3` | 2129 | 40 | 2169 |
| P09 | `Archive/Retired/ci/Invoke-LocalDocker-Gamp4.sh.txt` | `758417d2ff83b7a8c634e23c2ac09f3ef274036f` | 6710 | 126 | 6836 |
| P10 | `Archive/Retired/ci/docker/Build-Android-NDK.sh.txt` | `b8b51e4dfe32baf1eb93540d59d8a4d30a54141b` | 3543 | 74 | 3617 |
| P11 | `Archive/Retired/ci/docker/Run-Gamp4-Container.sh.txt` | `7a1317b01eefb89a0cd18e51d43e21eba5a76f73` | 4709 | 102 | 4811 |
| P12 | `Archive/Retired/ci/Run-CloudMagicComb-HeadTail.sh.txt` | `4c55dccd10394bc5d967662fd3d53f7d6e31d05c` | 12254 | 225 | 12479 |
| P13 | `Archive/Retired/ci/Assert-AndroidLinux-NoPython.sh.txt` | `f9c073b3bb49c7fe426b54cc08c58c0c02fc8255` | 3051 | 51 | 3102 |
| P14 | `Archive/Retired/ci/Mirror-AndroidSourceStudy-GHCR.sh.txt` | `e1c711b6e9f24486d0d93b739e83d62b9bc32491` | 5137 | 76 | 5213 |
| P15 | `Archive/Retired/ci/Cloud-Repush-AndroidSourceStudy.sh.txt` | `09e385fe5a6c36d3136ae5eb70311de7ddca789b` | 5657 | 90 | 5747 |
| P16 | `Archive/Retired/ci/Build-GitHubCloud-AndroidLinux-NoPython.sh.txt` | `52c02dd1d2c3b259e64f31fbad5f276e02bd002e` | 6943 | 113 | 7056 |
| P17 | `Archive/Retired/ci/Promote-VerifiedAndroidLinux-ToDockerHub.sh.txt` | `970d68eb2cee567026747782e6e89248bf13a075` | 8919 | 155 | 9074 |
| v1 | `Archive/Retired/ci/FRESH-GammaGamma.art-eye-v1.sh.txt` | `670ec9d5e1ce0f9e3f815df63ebbb883b37d4fca` | 2886 | 72 | 2958 |
| v2 | `Archive/Retired/ci/FRESH-GammaGamma.art-eye-ping-v2.sh.txt` | `f1870c1169ccdbb72f39a917dfa292a1b53c3f59` | 5004 | 138 | 5142 |
| v3 | `Archive/Retired/ci/FRESH-GammaGamma.art-eye-ping-v3.sh.txt` | `0efd33eb495d951137e7181d44f659a447067110` | 5172 | 138 | 5310 |
| v4 | `Archive/Retired/ci/FRESH-GammaGamma.art-eye-ping-v4.sh.txt` | `804472e09d501d3357a652f94d790c28135f30a3` | 5172 | 138 | 5310 |
| v5 | `Archive/Retired/ci/FRESH-GammaGamma.art-eye-gamme-v5.sh.txt` | `128eded7189fae4842e997b81686a33968f95035` | 27508 | 362 | 27870 |
| v6 | `Archive/Retired/ci/FRESH-GammaGamma.art-eye-alternation-v6.sh.txt` | `1fd7aa477c470e8ea3c79f71f8e23bd37cc653b4` | 28628 | 362 | 28990 |
| v7 | `Archive/Retired/ci/FRESH-GammaGamma.coreao-heart-v7.sh.txt` | `6e6cbbfaa17f72f8b14dd387b57e49c7efaffe4c` | 41550 | 488 | 42038 |
| TOTAL | 24 paths | 24/24 identity matches | 219969 | 3677 | 223646 |

## Decision

A complete LF-to-CRLF checkout conversion adds 3677 bytes and causes all 24 exact-length native manifest checks to fail. This is a modeled consequence, not an observed Windows checkout result. Git text attributes are unspecified by tracked rules for these paths, so effective conversion is configuration-dependent. Reference: https://git-scm.com/docs/gitattributes and https://git-scm.com/docs/git-config.

Recommend a separately reviewed attributes-only change specifying exact manifest paths with -text -filter -ident !working-tree-encoding !eol, preserving existing license rules. Do not renormalize, rewrite, delete, or automatically repair historical files. Higher-precedence local attributes may override tracked rules; verify effective attributes and actual raw bytes in a trusted offline checkout before native qualification. Existing modified working trees are not repaired by adding attributes alone. A dedicated evidence checkout or raw object extraction must be independently verified; do not normalize within the verifier.

Audit only: no .gitattributes or archive source modification, no checkout, no historical script execution. Native runtime receipts remain 0/24 observed. RELEASE=HOLD.
