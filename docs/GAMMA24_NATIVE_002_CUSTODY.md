# GAMMA24 historical custody and NATIVE-002

Historical corpus commit: `0179dc7de04c74637bfcf3d8da39b2d7fc0ef16f`. Manifest and historical scanner authority: `990611471af4377152e6afd45255c6dcd478dd02`, blobs `be69bbc2bd34ba0fd8d2102692777efdf4191cf6` and `cf5b50d141cf0a9c099d9163e9f2ded33aac74cc`. All 24 corpus paths retrieved at the historical commit in three batches; no execution. Historical scanner must be used with that historical corpus in a separate local source snapshot and explicit manifest path. Never run historical corpus as active successor.

| Index | Path | Git blob |
|---|---|---|
| 1 | .github/workflows/LADDERDI.yml | 2e1db8b52e66bbe859d2d364b0371341afec4bd1 |
| 2 | .github/workflows/OCTADI-G-TABLE.yml | 4f9d5cb12f43168bbe2f09813fa8d939ffc6e016 |
| 3 | .github/workflows/quaddi-ni-oracle-cpp20.yml | 17cbdd82fe057875463d5af63492deb3b579cd0f |
| 4 | .github/workflows/magiccomb-headtail-oracle27-dotnet11-ps77.yml | 3e9eadb6bf7d7d497e6ce4140a244e5efdfcce81 |
| 5 | ci/Invoke-MagicComb.ps1 | d9e613fa34b6c81251c180906a297c4145962317 |
| 6 | ci/Invoke-CoreaoAirgapMagicCombV1.ps1 | 44eee1136dbaf48de1eefb90f3c2233fa695787f |
| 7 | ci/Invoke-LadderDiQualification.ps1 | 6f0efb7d5bc7ba4276f2b47f9c46f6e9d2940a76 |
| 8 | ci/Invoke-TriforcePipeline.ps1 | 744348ede9091f4203521a6ff7595c80f4309606 |
| 9 | octadi/G.py | 3059a98cef677366a8719e88581b7de6e3d9a4ba |
| 10 | octadi/Invoke-OctaDiGTable.ps1 | 9be9371d0e719858f40602d66fcc8fac0cb3f17b |
| 11 | octadi/Invoke-OctaDiWhitespaceMatrix.ps1 | cd7200e3ab7874247e52e2ce537e62713e3db91d |
| 12 | quaddi-ni/Invoke-NativeQualification.ps1 | 949177106f7bdc62fe7316029052ded273e9af0f |
| 13 | quaddi-ni/Invoke-OracleNativeParity.ps1 | 6f7b28effcc2a4403da5f6e5bb36569836875625 |
| 14 | quaddi-ni/QuadDiNI.cpp | 5e32b7469d4b26bea19f39903c60386d3645b84e |
| 15 | shared/gammagamma.hpp | 0e9f2cf30d82fe6671c3b235e31eccf8827c040d |
| 16 | shared/handi_sigmapi.hpp | f74cdcd838f19c0a7638012eb1e058b052af6d00 |
| 17 | shared/pi_precision.hpp | e02ce548b98da61efc095173cc433d2e343e27ac |
| 18 | shared/euler_pi_inverse_square.hpp | b0a75f512a9a3587c16e493f570e34d898544c73 |
| 19 | tests/gammagamma_pi_precision_test.cpp | b46f4bb80be3c13819fe42aaf593116b89eb9f6e |
| 20 | tests/handi_sigmapi_test.cpp | d84d47ca10b5b10c4f1c58cd7cbc4e45b83b8e96 |
| 21 | docs/GAMMAGAMMA_PI_PRECISION.md | 750e47709996119ff643e4bf129ed552d1a60e25 |
| 22 | docs/HANDI_SIGMAPI_COREAO_V8.md | c501c46d1e6ce2c8107596e97110695fa4fd58c5 |
| 23 | docs/OCTADI_G_TABLE.md | ec950d032630c0af5480d3986ad36abb0dd9478b |
| 24 | docs/tree-leaves/PR-95-LEAF.md | 47cde856e0ec016e3cf2cfd3c53f27a6c9d0ecc8 |

NATIVE-002 uses `ci/GAMMA24_NATIVE_002_PATHS.txt` (blob `a58b6d6489f59524a922e0e8a127b1a724d535e4`) and `ci/Invoke-GammaMagicComb24Native002.ps1`. Separate receipt and identity sidecar; historical comparisons INVALID. Native denotes successor corpus, not a C++ implementation of the PowerShell inspector. Run only against a local snapshot with fresh external evidence directory. Source snapshot identity must be independently recorded by operator. No execution or release qualification asserted.

Original G.hpp preserved at `79cb877fb14ebb9c7f86cf47eee3651d91cd96c7`, blob `41ec21ecd5d767ebc443d61288c6b888178a45ff`. Active retirement authorized; no history rewrite.
