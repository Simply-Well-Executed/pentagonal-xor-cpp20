# G413-FRESH GATE 01 — source identity ledger

SPDX-License-Identifier: 0BSD

Source commit: `9f9e1487c9821f5db13f00b24c8e6324f962846f` (PR #413).

Status: 18/18 reported source paths read and blob IDs retrieved via GitHub; not an independent recursive tree inventory or local hash recomputation. First 17 are retired HOLD wrappers transferring to FRESH via sh. Last is literal transcript: 482 records (178 PING, 126 COREAO, 126 ART, 52 other), exit 42. No shell execution. Archive verification is GATE 02 and pending. No release authorization.

| ID | Source path | Git blob SHA-1 |
|---|---|---|
| P01 | `ci/t-cross-posix.sh` | `9ae8cb94a9804c98c12a0fd03f736150c45778ed` |
| P02 | `ci/Build-PlatformMatrix.sh` | `c31331c8b91c84768c0981902f079bff6bba328e` |
| P03 | `ci/Run-GitHubCloud-Gamp4.sh` | `7fa06ac9f631928d5232ea33397ebf90089bd55b` |
| P04 | `ci/Run-Native-Macos-Gamp4.sh` | `c53dcd100cf5b55faec28364a48862479f8488a4` |
| P05 | `ci/Assemble-Gamp4-Release.sh` | `4f11526cf79cfbcff748dae574b4e7a23a5d5b40` |
| P06 | `ci/Export-StdFreeInventory.sh` | `7560a302ec4cedd9afa4bbdfea904289ab176c0d` |
| P07 | `ci/MagicComb-LicensePolicy.sh` | `4bf8ca683b912ce3941594132ff30158f56276c7` |
| P08 | `ci/Build-Release-OciPayload.sh` | `e71e39b65730fef985190f44977cbb7d4ca953bb` |
| P09 | `ci/Invoke-LocalDocker-Gamp4.sh` | `0efe2e54c0bc4bab962d3652851bfc0a2ac00b09` |
| P10 | `ci/docker/Build-Android-NDK.sh` | `a0777f016a0b4b4bd862a7347c8efa6a477c1cd8` |
| P11 | `ci/docker/Run-Gamp4-Container.sh` | `d5f1f078838a1dee5621e980a2bd631ad6b95a88` |
| P12 | `ci/Run-CloudMagicComb-HeadTail.sh` | `36a09919471e99ae125831a8cb394f4129a40394` |
| P13 | `ci/Assert-AndroidLinux-NoPython.sh` | `b5c079b36bc3ba4efda81a766ae4b62bb548daba` |
| P14 | `ci/Mirror-AndroidSourceStudy-GHCR.sh` | `1c4684dfb4e3097d86f0e39d4d0fead47edd6220` |
| P15 | `ci/Cloud-Repush-AndroidSourceStudy.sh` | `b1fef2752ef1c478ec433593cee4c923ac7c051e` |
| P16 | `ci/Build-GitHubCloud-AndroidLinux-NoPython.sh` | `40e2b07904b9c695a7a2a1e0dcf1e3eb45cd0c9a` |
| P17 | `ci/Promote-VerifiedAndroidLinux-ToDockerHub.sh` | `72e7f13058afa40b4b0dacd786746e635b95e9b0` |
| P18 | `ci/FRESH-GammaGamma.sh` | `0a9cea633ca0b3fa2cf2b4b7a98776a7765d6289` |

Preserve original and archived bytes. No deletion, history rewrite, or modification of main or frozen PR #410. RELEASE=HOLD.
