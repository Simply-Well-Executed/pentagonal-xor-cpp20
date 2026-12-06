<div align="center">

# ⬟ PENTAGONAL XOR

### Native C++20 parity engine with canonical UTF-8 source.

**Simply Well Executed** · **0BSD** · **Native runtime imports under audit**

**Local native verification:** [PowerShell + MSVC + CTest](ci/Invoke-NativeCore.ps1) (no hosted runner)
[![Releases](https://img.shields.io/github/v/release/Simply-Well-Executed/pentagonal-xor-cpp20?include_prereleases&label=release)](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/releases)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?logo=cplusplus)](CMakeLists.txt)
[![License: 0BSD](https://img.shields.io/badge/license-0BSD-9cf)](LICENSE)
[![Platforms](https://img.shields.io/badge/platforms-Windows%20%7C%20macOS%20%7C%20Linux%20%7C%20Android-blue)](docs/NATIVE_PLATFORM_MATRIX.md)

**[⬇️ Browse downloadable releases](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/releases)**  ·  **[Run local native C++20 verification](ci/Invoke-NativeCore.ps1)**  ·  **[🛡️ Security policy](SECURITY.md)**

</div>

---

## Exploratory calculus operator lexicon: three independent modes

The [experimental operand protocol](docs/EXPLORATORY_OPERAND_MODES.md) preserves exact operators such as `=`, `;=`, `[=`, `]=`, the ten original COREAO PlusStar spellings and the user's additional gain/dispersion/stability modes. Every one of the **14 underlying operand identities** has **three conceptual mode slots**, giving **42** slots. The separate STD-free C++20 [lexicon](shared/quantum_operand_lexicon.hpp) stores 24 exact spelling records, including standalone `+`, newly specified `+=`, the historical distinct `+;`, `+'`, `+-` tokens, and `+p/-p/=p`, `+P/-P/=P`, shift-up `+/` and shift-down `+\`.

The directly listed `+=` occupies an Equality operand gain-prefix **syntax slot only**. Its numerical, assignment, and comparison semantics are not inferred. Standalone `+` is a separate unassigned-mode literal, not an alias of `++`.

The proposed counterparts `-/`, `=/`, `-\`, and `=\` have explicitly **inferred notation**; their three semantic modes are user-specified, but the exact written forms are not yet independently confirmed. Association of shift up with inverse-square law and shift down with the root-of-square theorem is **descriptive**, not a complete numerical function. Nothing here claims a new quantum-physics law or performs an unreviewed calculation.

The [exact-token test](tests/quantum_operand_lexicon_test.cpp) is registered as `quantum_operand_exact_symbol_registry`, and the optional STD-free core archive statically imports this lexicon. The original parity engine and release/GAMP4 process are untouched.
## Offline STD-free core and native multi-OS matrix

[Native platform matrix](ci/native-platform-matrix.yml) now declares locally buildable C++20 static-archive profiles for **macOS arm64 / x86_64 / universal**, **Windows x86 / x64 (AMD64) / ARM64**, **Linux x86 / x86_64 / ARM64**, and **Android arm64-v8a / armeabi-v7a / x86 / x86_64**. The macOS 32-bit Intel profile is explicitly unsupported on modern macOS, not silently marked green. See [OS/ABI setup and operator commands](docs/NATIVE_PLATFORM_MATRIX.md).

The opt-in `-DSWE_STD_FREE_CORE_ONLY=ON` CMake path compiles the [STD-free portable core probe](tests/std_free_portable_probe.cpp) into a static archive and installs ten native STD-free public headers, including the existing DecaSigma/TriPi/COREAO/gain/stereo/Stability10D math contracts. It skips unrelated legacy projects **only for this explicitly scoped build**; the normal full build remains available. The local [POSIX builder](ci/Build-PlatformMatrix.sh) and [Windows PowerShell builder](ci/Build-PlatformMatrix.ps1) perform no network fetch, package installation, hosted runner execution or container launch. Their local YAML reports say `ARCHIVE_BUILT_NOT_RUNTIME_TESTED`, not a claimed application pass.

The independent [STD-free parity CLI](src/parity_std_free_main.cpp) reuses the original five-feature probability function and has six comparison CTests. It is not yet promoted over the [original parity CLI](pentagonal_xor_cpp20.cpp); its strict ASCII decimal parser does not claim full `std::stod` grammar/locale equivalence. The existing legacy headers, tools and tests still contain standard-library dependencies, so **the entire repository is not yet STD-free**.

Generate the current complete source inventory using `sh ci/Export-StdFreeInventory.sh > .iron-std-free-inventory.yml`. The POSIX T-CROSS default also writes this inventory and a Git-derived `+/-DIFF` YAML before enforcing strict gates. No source deletion or replacement of mathematical definitions is performed to manufacture a green result.

## PENTAGONAL SUITE: nine native C++20 operations

The additional [Pentagonal Suite header](include/pentagonal_suite.hpp) supplies **XOR, OR, AND, NAND, NOP, NIL, NAN, COR and VISTA** as an independent operation family. It reuses the original pentagonal numeric source and bytewise XOR implementation rather than duplicating either. The suite includes [an independent Windows/Linux/macOS CLI](src/suite_main.cpp) and [compile-time plus runtime regression cases](tests/pentagonal_suite_test.cpp); it does **not** replace the established five-feature parity CLI or the original throughput benchmark.

These three new suite C++ files use **zero C/C++ standard-library headers, zero `std::` references and zero code comments**. See [operation mapping and overflow/NAN contracts](docs/PENTAGONAL_SUITE.md). A new local T-CROSS gate checks comment-free source, and the existing STD-free source and binary-import gates now include the suite. Exact-seeded transforms and 256-byte-periodic LUT transforms remain distinct; NIL zero-fill is not a guarantee of secure memory erasure; NAN boxing stores integer bit patterns rather than floating-point secrets.

The newly added suite target and its tests have not been independently built or executed in the actual PR checkout. The strict whole-repository STD-free and residual historical-source gates remain blocking. The PR remains draft and unmerged.

## STD-free throughput engine (exploratory PR #19)
<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->

<div align="center">

# ⬟ PENTAGONAL XOR

### Native C++20 parity | exact integers | compiler interoperability | continuous improvement

**Simply Well Executed** | **0BSD covered first-party code** | **Source-preserving research**

[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?logo=cplusplus)](CMakeLists.txt) [![0BSD](https://img.shields.io/badge/license-0BSD-9cf)](LICENSE) [![PR 95 draft](https://img.shields.io/badge/PR%2095-draft-orange)](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/pull/95) [![HOLD](https://img.shields.io/badge/RELEASE-HOLD-red)](docs/RELEASE_PREFLIGHT.md)

**Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824**

[Live PR checks](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/pull/95/checks) | [Core source](pentagonal_xor_cpp20.cpp) | [License](LICENSE) | [Security](SECURITY.md) | [Releases](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/releases)

</div>

> **Recovery laboratory review: PR #338.** The PR #95 roadmap below is retained as historical project context; its check links are not current evidence for PR #338. These additions are not automatically merged to the default branch. Every test result belongs to its exact commit. A failure remains evidence even after a corrected new run. **RELEASE=HOLD. Chosen, never assumed.**

## Safety warning: SURRENDER

> YOU CAN ONLY TURN SOMETHING PHYSICAL FROM CONCEPTUAL THROUGH SURRENDER, TO THE BEST OF MY KNOWLEDGE COMPUTING IS PHYSICALLY POWERED AT MOST BY AN INTEL i9 ARCHITECTURE WHICH CAN DEMONSTRATE IN 9-DIMENSIONS, TO TURN THIS REAL IT CAN CREATE AN 8-DIMENSIONAL MODEL. THAT IS ALWAYS YOUR MAX LIMIT UNLESS YOU ARE USING TECHNOLOGY I AM NOT AWARE ABOUT IN THIS PRESENT MOMENT.

**Author-defined project principle, not a verified hardware limit.** The 9D conceptual / 8D physical-model boundary is a proposed conservative review constraint. Intel Core i9 hardware has no established maximum mathematical dimension of nine or eight. A conceptual model is not physical validation or permission to actuate. Physical realization remains HOLD pending independent evidence, applicable safety review and explicit authorization. See [SURRENDER safety boundary](docs/SURRENDER_SAFETY.md).

## Engineering ethics

Read the [engineering coworking charter](CODE_OF_CONDUCT.md). Public safety, honest evidence, fair treatment, accessibility and nonretaliation govern project review. Unresolved material concerns remain HOLD. Computational shortcuts and symbolic models may simplify routes, never people: dignity, agency, consent, individual identity and equal protection remain outside optimization, and no model result authorizes persecution, collective punishment, genocide, enslavement or protected-class discrimination.

## Attribution and documentation

[File attribution inventory](LICENSES/ATTRIBUTION.tsv) | [Contribution requirements](CONTRIBUTING.md) | [License registry](LICENSES/README.md)

## Accessibility and documentation

[Accessibility statement](ACCESSIBILITY.md) | [Documentation index](.wiki/Index.md) | [Contribution guide](CONTRIBUTING.md)

## 🧭 Project map

| Project area | Source or engineering record | Scope |
|:--|:--|:--|
| **SDLC / BEST_EFFORT** | [Lifecycle and provenance](docs/SDLC_BEST_EFFORT_001.md), [C++20 source](shared/sdlc.hpp) | Exact rational spectrum, independent documentation axes, review-only safeguards; native verification pending |
| **Physics laboratory** | [FORMULIUM guide](docs/PHYSICS_LAB_FORMULIUM.md), [geometry](shared/physics_lab_geometry.hpp), [discrete mathematics](shared/physics_lab_formulium.hpp) | FHERE, CREST, reversible transformations and exact-mask experiments; native verification pending |
| **Original CORE** | [Five-input C++20 parity source](pentagonal_xor_cpp20.cpp) and [CMake](CMakeLists.txt) | Authoritative original implementation, unchanged by experimental modes |
| **QuadDi** | [Four-lane workflow](.github/workflows/quaddi-ni-oracle-cpp20.yml) | C++20, Oracle JDK, XHTML Strict profile, C11 |
| **PentaDi** | [Dependent fifth-lane workflow](.github/workflows/pentadi-delphi7-asm.yml) | C11 assembly and branch record validation; Delphi 7 DCC32 remains HOLD |
| **PentaPi** | [Five-gate audit](pentadi/Invoke-PentaPiLapAudit.ps1) and [TCP255 method](docs/PENTAPI_TCP255_LAP_001.md) | Evidence grading, local TCP witness, human-reviewed next-lap proposals |
| **Hulao chaos** | [255-round exhibit](docs/PENTAPI_HULAO_GATE_255.md) and [fault-model source](pentadi/Invoke-HulaoChaos255.ps1) | 17 in-memory fault classes over 15 rounds; fictional Lap 256 |
| **BITFLYING** | [C11/C++20 shared ABI](shared/bitflying_c_abi_001.h) and [language test matrix](docs/BITFLYING_C11_CPP20_LANGUAGE_MATRIX_001.md) | Shared subset, not identical languages |
| **Exact Labrockets** | [1D to 100D to 1D ledger](docs/SOVIETA_SCIENCE_LABROCKETS_BIDI_100D_001.md) | Exact integer append and reverse, with separate symbolic operator metadata |
| **Micro widths** | [16-width and NOP register](docs/SOVIETA_SCIENCE_LABROCKETS_WIDTH_MATRIX_001.md) | Numeric 0/1/2/4/8/16 through 512-bit capacities; guarded NOP identity |
| **Rights and custody** | [LICENSE](LICENSE), [license registry](LICENSES/README.md), [rights and marks](docs/LICENSE_AND_MARKS.md) | Original code versus third-party rights and unknown terms |
| **Historical README** | [Preserved 624-line prior README](docs/README_SNAPSHOT_PRE_CURRENT_MAP_20261123.md) | Historical documentation retained, not current instructions by default |

## STARYA routing laboratory

[![STARYA trident topology](docs/STARYA_TRIDENT.svg)](docs/STARYA.md)

Exploratory five-input flank parity and centrix binding; native qualification HOLD.

## Physics laboratory | PR #338

[Open the laboratory guide](docs/PHYSICS_LAB_FORMULIUM.md) · [Review PR #338](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/pull/338) · [PR #338 checks](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/pull/338/checks)

| Protocol | Current research surface |
|---|---|
| FORMULIUM-1 | Fractional arithmetic, Boolean evidence masks, reversible positional sampling |
| FHERE-1 | Source-preserving radial projection, crown containment, structural release and prescribed gravity |
| CREST-1 | Quadratic variable isolation, nine crests, punched center, five-stage negation and reversible XOR |

The canonical bias is MCLEAVE::ISOLATE. Historical aliases do not duplicate arithmetic. Experimental geometry and symbolic legal models are not validated physical or legal decision systems. Native verification and release approval remain outstanding; consult the guide for exact coverage and limitations.

## 🏁 Hulao Gate illustrated race circuit

[![Hulao Gate fantasy racing pentagon, five engineering gates, and a distant fictional final sanctuary](docs/pentapi_hulao_gate.svg)](docs/PENTAPI_HULAO_GATE_255.md)

**[Explore all 255 simulated chaos laps](docs/PENTAPI_HULAO_GATE_255.md)** | **[Open the scriptless 256-lap XHTML source](docs/PentaPi_Hulao_256.xhtml)** | **[View the SVG poster](docs/pentapi_hulao_gate.svg)**

<details>
<summary>🔥 What happens during the 255 modeled Hulao laps?</summary>

The [bounded chaos engine](pentadi/Invoke-HulaoChaos255.ps1) checks known steady state, one deliberate in-memory fault, detection, and exact recovery for every simulated lap. Its 17 fault categories include packet drop, latency, duplication, reordering, payload/frame corruption, stale provenance, checksum faults, nbit overflow, GLINTING loss, conflicting ownership, branch oscillation, out-of-range rel8, malformed TSV, and rejected remote endpoint data.

The Hulao Gate, Lü Bu, Lu Zu, Myron remembrance, fire and sanctuary are fictional storytelling. **Nobody and no production system is attacked.** The artistic Lap 256 is not a software certification, an afterlife claim, or permission to release.

GitHub Markdown displays SVG artwork and expandable sections but does not execute arbitrary interactive webpages. Save the adjacent XHTML and SVG files and open XHTML locally in a browser for clickable round navigation.

</details>

## 💎 QuadDi → PentaDi → PentaPi

The order is enforced by the [QuadDi workflow](.github/workflows/quaddi-ni-oracle-cpp20.yml). Only a successful QuadDi job permits its [PentaDi dependent workflow](.github/workflows/pentadi-delphi7-asm.yml), which then performs the PentaPi and controlled chaos-model checks.

| Lane | Required positive witness | Explicit boundary |
|---|---|---|
| **1 | C++20** | MSVC optimized native mathematical and guard checks | No unmeasured performance or repository-wide STL-free claim |
| **2 | Oracle Java** | Pinned vendor, JDK archive digest and independent parity | Oracle vendor licensing is not covered by the project's 0BSD grant |
| **3 | XHTML 1.0 Strict** | Strict DOCTYPE, XML namespace and bounded XML/profile checks | **Full external W3C DTD validation is not proven** |
| **4 | C11** | Same MSVC toolchain, different language mode; positive/negative tests | C11 and C++20 are not identical programming languages |
| **5 | PentaDi** | C11 compiler-generated raw assembly listing, guarded branch records and MASM reference | **Proprietary Delphi 7 compiler has not been independently executed** |

The fifth lane includes the [C11 source records](pentadi/PentaDiC11BranchRecords.c), [one canonical nine-record ledger](pentadi/PentaDiC11BranchRecords.reference.tsv), [Pascal branch-pin module](pentadi/BranchPinToTsht.pas), [pipe runner](pentadi/Delphi007PinPipe.dpr), and [verified source-custody script](pentadi/Invoke-PentaDiQualification.ps1). MSVC produces the assembly listing, **not** Delphi 7. The [hand-authored reference ASM](pentadi/PentaDiRel8_reference.asm) is independently identified.

The original user-supplied [keep.pass](pentadi/keep.pass) is preserved separately from [BuildSpeedProfiler.pas](pentadi/BuildSpeedProfiler.pas). Build profiling does not function as a compiler. The proposed speed-mode range, overflow, and I/O disabling is **not** allowed to bypass branch-safety qualification.

**PentaPi** reads the five-gate evidence, retains source hashes and proposes the next lap for review. Its [loopback TCP test](pentadi/Invoke-PentaPiTcp255.ps1) sets **initial IPv4 TTL 255** before connecting to 127.0.0.1, exchanges a framed nine-byte payload and checks the echo. TTL is a hop limit, **not a 255-year timer**, nor proof of on-wire TTL at routers. The [255-round simulation](pentadi/Invoke-HulaoChaos255.ps1) modifies only disposable modeled values, not real packets or services.

**Current result must be checked on the exact PR head:** [PR #95 live CI](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/pull/95/checks). An earlier green subgate does not override a later failure.

## 🔢 Mathematical and native research

The original [five-input parity engine](pentagonal_xor_cpp20.cpp), [Pentagonal Suite](docs/PENTAGONAL_SUITE.md), [PENTAGONAL control experiments](docs/PENTAGONAL_GATE_CASCADE.md), [VISTA 9×9](docs/VISTA_9X9.md), [Stability10D](docs/STABILITY10D.md), [COREAO +9 dBi example](docs/COREAO_GAIN.md), and [TOOLONG/DecaSigma](docs/TOOLONG.md) are separately sourced.

The [exact 100D Labrockets ledger](docs/SOVIETA_SCIENCE_LABROCKETS_BIDI_100D_001.md) preserves the full decimal series, appending nine-digit blocks on the **right** and validating the reverse division. The rocket is LEFT; the nine-single-digit NASCAR car is RIGHT. Significant bit width, decimal precision, and register capacity are distinct properties.

The [expanded 16-width matrix](docs/SOVIETA_SCIENCE_LABROCKETS_WIDTH_MATRIX_001.md) covers NOBIT (numeric zero-capacity), 1, 2, 4, 8, 16 and the historical 32 through 512-bit capacities. **NOP is an operation, not a width.** No real hardware register is claimed to store unlimited software memory. The [exploratory operator lexicon](docs/EXPLORATORY_OPERAND_MODES.md) preserves source spellings without mistaking experimental symbols for C++ syntax.

## 🔧 Local native verification

Use installed and source-verified native toolchains. Review the [PowerShell verification entrypoint](ci/Invoke-NativeCore.ps1), [platform matrix](docs/NATIVE_PLATFORM_MATRIX.md), [build-evidence policy](docs/BUILD_EVIDENCE.md) and [release preflight](docs/RELEASE_PREFLIGHT.md) before selecting a build. The CMake/CTest pipeline has platform-dependent targets and must be validated for each environment; a successful Windows job is not certification of all operating systems.

Compiler optimization for qualifying native code uses MSVC /O2 or approved-toolchain -O2, without claiming an unmeasured speedup. Experimental YAML jobs do **not** automatically publish or merge releases.

## ⚖️ Copyright notice, 0BSD and legal boundaries

**Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824**

The notice above is the requested first-party text already present in the root [LICENSE](LICENSE). **C5824 is preserved as supplied**, without representing it as a verified court case, registration, or exclusive judicial finding. Under U.S. copyright law, eligible original authored work generally gains protection once fixed in a tangible medium of expression; a lawsuit may adjudicate rights but is not the prerequisite for creating them. The [U.S. Copyright Office](https://www.copyright.gov/what-is-copyright/) and [17 U.S.C. section 101](https://uscode.house.gov/us/usc/119-118/t17/s101/) explain fixation. Losing a court case does not by itself automatically transfer an otherwise owned copyright.

The repository's **0BSD license remains a separate operative permission grant** for first-party works covered by that license, not ownership of all dependencies. Third-party files and product names require their own rights review. Read the [rights and marks note](docs/LICENSE_AND_MARKS.md), [local license ledger](LICENSES/README.md), [source-custody protocol](docs/LOCALITY_FIRST_SOURCE_CUSTODY.md), and [current dependency restrictions](docs/GNU_POSIX_ZERO_APPROVAL_POLICY.md). Oracle and Borland/Delphi products retain vendor-specific terms; no unverified binary is redistributed under 0BSD. Unknown/mixed terms remain **HOLD / REVIEW**.


## DEKATONA: SIMPLEX and HAODA (PR #338)

See the [DEKATONA review](docs/DEKATONA_SIMPLEX_HAODA_001.md), [SIMPLEX encoder](shared/simplex_encoder.hpp), and [theoretical units](shared/physics_lab_units.hpp). Native CTest targets are `simplex_encoder_exhaustive` and `physics_lab_theoretical_units`. The latter includes exhaustive ternary pole and matrix-cell regression. Native execution remains unverified; release HOLD. The 12-bit coordinate model is not a compression codec or a physical cache placement guarantee.

## 🗂️ Preserve the archive without promoting it

The [pre-refactor 624-line README snapshot](docs/README_SNAPSHOT_PRE_CURRENT_MAP_20261123.md) retains earlier platform experiments, PR histories, Docker/Android, native build instructions, mathematical research, and dated claims. Nothing in that snapshot is deleted, but **older guidance is not automatically current policy**. Additional research can be found in [document review](docs/DOCUMENT_REVIEW_REGISTER.md), [NINZA/PING](docs/NINZA_PING_UNFORGE_UNTWIRL.md), [DOLPHIN](docs/DOLPHIN_SUBJECT_SEARCH.md), and [MINZA 3D](docs/MINZA_CENTRIX_NATIVE_DOM_V12.md).

---

<div align="center">

**Original source → route → witness → ledger → review.**

**Chosen, never assumed.**

**Draft PR #95 | RELEASE=HOLD.** 🏁

</div>

## AIRMAN exploration laboratory

[3D-THAILONGA / AERIS / NULL0 HEX99 / D64-D97-D20 TRIFORCE](docs/AIRMAN.md) includes source-preserving geometry, signed Euler jig, orbital schematics, configuration and constellation witnesses, and the separate native `airman_viewer` target. RELEASE=HOLD pending native and accessibility qualification.

## STANDARD/1 contribution philosophy

See [STANDARD](docs/STANDARD.md) and [C++20 contract](shared/STANDARD.hpp). All future contributions must preserve source, disclose assumptions and counterpoint, and distinguish authored tests from executed evidence. Drafts remain HOLD until qualification.
