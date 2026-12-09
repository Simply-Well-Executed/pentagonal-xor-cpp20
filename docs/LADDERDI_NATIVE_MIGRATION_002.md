# LADDERDI-002 native migration contracts

SPDX-License-Identifier: 0BSD

Historical dispatch authority: `36d00f9188c23b49be6b7b067c8a2d41993a5b8b`, `ci/Invoke-LadderDiQualification.ps1` blob `80a8d5d3aeb8333375500c01b2f4e6decc6882fc`. The successor removes six foreign execution branches and the workflow's independent Go download/version invocation. Native migration is a new qualification protocol, not an equivalent historical PASS.

| Lane | Original source | Original Git blob | Current status |
|---|---|---|---|
| HeptaDi | heptadi/HeptaDiLua3L.lua | 1053f24c0af8f0c3dffe885552fa0c9b0615cbba | HOLD / NOT_EXECUTED; custody MATCH |
| EnneaDi | enneadi/EnneaDi.rs | 110a2dd27960fb847419f814c99e15e6496d42fe | HOLD / NOT_EXECUTED; custody MATCH |
| DecaDi | decadi/DecaDi.go | a665e6a7c214a6d1ac36964e42749ec75b06dc12 | HOLD / NOT_EXECUTED; custody MATCH |
| DoDecaDi | dodecadi/DoDecaDi.pl | fa3745ec383b406c6c5c677bba5cf0763d9531ca | HOLD / NOT_EXECUTED; custody MATCH |
| TriDecaDi | tridecadi/TriDecaDi.ml | 2bd7a1595276ddfac5eb4ee5f45aeb9be2d6e70e | HOLD / NOT_EXECUTED; custody MATCH |
| HenDecaDi | hendecadi/HenDecaDi.R | 9c1e53ec7d645f9190ce72168a3e3e846af53da7 | HOLD / NOT_EXECUTED; custody MATCH |

Each lane requires an explicit C++20 replacement, preserved input/output semantics, independent known-answer and negative fixtures, exact source and executable provenance, native MSVC compilation and runtime evidence, and explicit review before admission. No environment-variable override or foreign fallback is provided. Missing historical source stays HOLD. The All selector still requires nine receipts. NonaDi exclusion and UnDecaDi MSVC/MASM lanes retain their original dispatch; OCTADI remains HOLD pending native evidence. Existing CI source transport is not an airgap runtime claim. Historical source files remain tracked until separately authorized retirement. No native run is asserted.
