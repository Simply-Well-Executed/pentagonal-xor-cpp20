<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->

# Contributing

## EQUILIBIRIUM dimensional admission (mandatory repository-wide)

Every contribution, including nonnumerical code, MUST document its dimensional traversal under [EQUILIBIRIUM policy](shared/equilibirium_policy.hpp). Use the smallest lossless dimensional model, retain source and inverse witnesses, and record applicable prefix checks from 1D through the required dimension. Non-dimensional code records justified N/A; do not insert costly artificial calculations or change ABI merely to comply. Existing violations remain HOLD until reviewed. This supersedes earlier ordinary 13D admission, not historical evidence.

- 1D–12D: ordinary computation; validate exactness, scope, performance and missing evidence.
- 13D: EVIL mathematics is a project-local restricted forecasting research label, not a mathematical or moral fact. No ordinary execution, real-time use or automatic decision; isolated reviewed research only. Reduce to 12D only with a lossless proof or explicit new experimental protocol.
- 14D–16D: offline/compile-time calibration only (RULER and related calibration families are examples); retain an immutable cache keyed to exact source, input, revision, environment and protocol. Real-time consumers may read qualified matching cached results, never recompute high-dimensional work on a cache miss. Missing or stale evidence HOLD.
- Above 16D: historical research is retained but new ordinary admission is prohibited. Distinguish stage counts, bit widths, array capacities, unit exponents and semantic fields from actual computational dimensionality. No person or mathematical dimension is inherently evil. Hardware/software placement and latency require measured evidence; dimensionality alone does not prove speed.

Reviewers MUST reject unqualified changes; provide dimensional classification, exact source revision, positive/negative controls, cache invalidation evidence where applicable, native timing and independent review. This is a mandatory review standard, not an installed branch-protection rule. No new workflow or remote execution.

## SURRENDER safety boundary

Read the [canonical SURRENDER safety statement](docs/SURRENDER_SAFETY.md). Conceptual models do not authorize physical realization; the proposed 9D/8D review boundary is project-local, not a hardware specification. Physical qualification remains HOLD pending independent evidence and explicit review.


Thank you for improving the Pentagonal Recursive XOR Engine.


## Engineering ethics

Read the [engineering coworking charter](CODE_OF_CONDUCT.md). Public safety, honest evidence, fair treatment, accessibility and nonretaliation govern project review. Unresolved material concerns remain HOLD.

## Accessibility and contribution requirements

Read [ACCESSIBILITY.md](ACCESSIBILITY.md) before submitting any contribution. Provide accessible equivalents, explicit navigation and meaningful labels; preserve evidence and record tests and limitations. Do not infer authorization from silence or a navigation action. Apply PENCE review to unexplained similarities; do not automatically deduplicate or relicense material. An unresolved material accessibility regression or rights conflict blocks maintainer approval. State PASS, FAIL, NOT TESTED or N/A with a reason. This review requirement does not itself configure branch protection.


## Identity, capacity, occupancy, qualification and authorization (required)

Every contribution MUST preserve these independent properties wherever applicable, including existing and future C++ types, scalar and aggregate values, enum states, templates, unions, pointers/references, arrays, buffers, strings, numeric widths, symbolic operators, routes, views, records, external artifacts and all project-local model families. This is a repository-wide review requirement, not a demand to add redundant fields to every primitive or alter ABI/layout. Record N/A with justification for inapplicable axes; use the canonical source contract or a sidecar rather than inventing competing identities.

- **Identity:** exact type/namespace, source revision, domain, units, coordinates or stable ID. Equal values, hashes, counts, display names or extents do not establish equal semantic identity.
- **Capacity:** permitted storage, schema positions or domain bounds; not proof of occupancy, precision or available authority.
- **Occupancy:** actual present payload or observation; distinguish absent, reserved, NULL, unknown, empty and numeric zero. A reserved or retired position cannot be filled by inference.
- **Qualification:** independent, scoped evidence from the actual test and source revision; distinguish PASS, FAIL, HOLD, NOT TESTED, and justified N/A. Presence, a successful render, a checksum, or a historical PASS is not current qualification.
- **Authorization:** explicit, scoped and revocable where applicable; never derived from silence, occupancy, qualification, a route, a display label or a successful test. A Boolean supplied by a caller is not itself authenticated consent or a trusted authorization service.
- **Provenance:** preserve original source, ordered routes, exact bytes, rights and historical evidence across transformations. MOVE != EDIT; RETIRE != ERASE. Lossless claims require an independent inverse witness. Lossy projections must disclose loss; invalid inputs fail closed. No mutation of a frozen experiment; use a new ID and review.

Apply this rule to all types and modules, even those not enumerated below. The following source-linked examples illustrate review obligations, not claims that existing modules already comply. See the [reserved slot witness](shared/slot_custody.hpp), [topology witness](shared/audit_topology.hpp), and [operand vocabulary custody](shared/operand_vocabulary_custody.hpp).

### General type and model examples

| Type or family | Required example / negative control |
| --- | --- |
| bool, enum, optional/null-like state | False is not absent; unknown is not zero; reserved is not deleted. Reject an asserted authorization on a reserved slot. |
| signed/unsigned integers, floating point, rational, fixed point | Preserve width, signedness, scale, units, range and exact source; reject overflow, invalid conversions and undefined values. Apply ROUND-FIRST only to applicable numerical conversions. |
| char, char8_t, char16_t, char32_t, strings and byte buffers | Separate bytes, code units, Unicode scalars, graphemes, display and normalization; reject invalid encodings and out-of-bounds lengths. See [STRING_CUSTODY](shared/STRING_CUSTODY.hpp). |
| arrays, matrices, structs, classes, unions, templates, pointers/references and handles | Record capacity versus initialized length, valid discriminant where needed, lifetime and ownership; address is not persistent identity. 14 x 3 and 7 x 6 both contain 42 positions but different axis semantics. |
| functions, callbacks, gates, codecs and symbolic operators | A registered spelling or callable is not permission to execute; undefined semantics HOLD. Preserve the 14 operands, three modes, 42 slots and 24 spellings; entropy remains a separate measurement. |
| [WEB9.X](docs/WEB9X_NITEREX_CURRENT.md) / NiteRex | Nine positions, six proposed input roles, three reserved; never activate retired certificates or infer trust. OSI layers are distinct from slots. |
| [FORECASTING](shared/FORECASTING.hpp), [TOPOLOGY_MODEL](shared/TOPOLOGY_MODEL.hpp), [ROUTE](shared/ROUTE.hpp), [THREAD_TOPOLOGY](shared/THREAD_TOPOLOGY.hpp) | Preserve source/forecast origin, route IDs and all 729 scheduling positions; unavailable candidate or missing receipt HOLD. Reverse traversal is not a Git revert or permission to execute. |
| [REPORT](shared/REPORT.hpp), [CHEEK MARK](shared/CHEEK_MARK.hpp), [LODESTARSTAR](shared/LODESTARSTAR.hpp) | A checkmark, receipt, coverage count or matching digest is derived evidence, not release approval or legal clearance. Preserve failures and independent review. |
| Geometry, physics, biology, social and accessibility models | Distinguish symbolic fixtures from physical or human observations, capacity from actual measurement, validation from real-world authority. No model grants authority over a person. |
| Files, binaries, licenses, tests, archives and external dependencies | Distinguish path, blob, occurrence, original grant, policy admission, toolchain, build, execution and release. Retain history and original notices; a reference is not an installed or approved component. |

### LONGA and JEWELS examples (required coverage)

The 17 rows below follow the exact GENE catalog in [SUPERTOOLONG](shared/SUPERTOOLONG.hpp) and the display-name order in [SLOPPY_BIG_BANG](shared/SLOPPY_BIG_BANG.hpp). Each row specifies an example obligation for both the source family and its corresponding jewel, not a claim of a distinct Boolean operation for each jewel.

| Source family | JEWEL display identity | Required example |
| --- | --- | --- |
| [TOOLONG](shared/toolong.hpp) | TOOLONG_JEWEL | Zero value is not absent storage; retain exact sign and magnitude. |
| [TOOLONG_Q62](shared/toolong_q62_core.hpp) | Q62_JEWEL | Preserve the source word, scale and independent rounded view; a finite word is not exact irrational pi. |
| [TOOLONG_BITS](shared/toolong_bits.hpp) | BITS_JEWEL | Record declared width and exact significant bits; reject non-fitting projections. |
| [TOOLONG_RATIO](shared/toolong_ratio.hpp) | RATIO_JEWEL | Denominator zero is invalid, not NULL or an empty slot; retain exact rational and residual. |
| [TOOLONG_PHOTON](shared/toolong_photon_model.hpp) | PHOTON_JEWEL | Missing observations are not zero detected events; gain and dispersion need declared inputs. |
| [ARIARI_TOOLONG](shared/ariari_toolong.hpp) | ARIARI_JEWEL | Keep source lanes and fusion evidence distinct; equal derived output is not source identity. |
| [SLIDINGTOOLONG](shared/slidingtoolong.hpp) | SLIDING_JEWEL | Retain lane tags and packed source; verify inverse and guard independently. |
| [SLIPSLIDINGTOOLONG](shared/slipslidingtoolong.hpp) | SLIPSLIDING_JEWEL | Capacity does not prove fit; reject loss and guard errors without rewriting source. |
| [FUDGELESS_SLIPPING_12D](shared/fudgelessslippingtoolong_12d.hpp) | SLIPPING12D_JEWEL | Keep twelve stage identities and exact head/tail; compare independent routes. |
| [FUDGELESS_SLIPPING_100D](shared/fudgelessslippingtoolong_100d.hpp) | SLIPPING100D_JEWEL | Keep 100 stages, 99 transitions each way and allocation distinct from significant bits. |
| [TOOLONGFRACTIONS](shared/TOOLONGFRACTIONS.hpp) | FRACTIONS_JEWEL | Preserve source tower, order, rank and exact value; reject zero divisor. |
| [TOOLONGFRACTIONS_EXPANSION](shared/TOOLONGFRACTIONSEXPANSION.hpp) | FRACTIONS_EXPANSION_JEWEL | Display variants must not replace exact glyph sequence or original key. |
| [FOLDINGTOOLONG](shared/FOLDINGTOOLONG.hpp) | FOLDING_JEWEL | Retain source tower/rank even when folded masks coincide. |
| [HALTEDTOOLONG](shared/HALTEDTOOLONG.hpp) | HALTED_JEWEL | Halted state retains source and display identity; halt is not deletion. |
| [ATOMICTOOLONG](shared/ATOMICTOOLONG.hpp) | ATOMIC_JEWEL | Require source, forward, reverse and cross-check witnesses; display alone cannot pass. |
| [EXACTTOOLONG](shared/EXACTTOOLONG.hpp) | EXACT_JEWEL | Keep fold, atomic, fraction and symbol witnesses independent; no physical chemistry claim. |
| [ELECTIONTOOLONG](shared/ELECTIONTOOLONG.hpp) | ELECTION_JEWEL | Inverting display does not change observed/expected evidence or orbital identity. |

Additional named variants and jewel/crystal models:

| Family | Required example |
| --- | --- |
| [TOOLONGA POSITIVE](shared/toolonga_positive.hpp) / [NEGATIVE](shared/toolonga_negative.hpp) | Preserve each orientation and source pair; equal values do not collapse orientation. |
| [THAILONGA](shared/THAILONGA.hpp), [THAILONGA3D](shared/THAILONGA3D.hpp), [THAILONZA](shared/THAILONZA.hpp) | Retain both ordered lanes, primitive vector and scale where applicable, original source and independently reviewed decision. |
| [THAILONGA KREBS](shared/THAILONGA_KREBS.hpp), [DIAERY THAILONGA](diaery/thailonga.hpp) | Separate reaction/projection labels, source measurements and qualification; no inference of physiology from symbolic state. |
| [LONGA VECTORING](shared/longa_vectoring.hpp), [PIHAODA](shared/PIHAODA.hpp), [PILONGA](shared/PILONGA.hpp) | Exact source and rounding witness remain authoritative; width fit is not irrational exactness or approval. ERASE operation is not authority to delete historical evidence. |
| [SLIDINGTOOLONGA](quaddi-ni/SlidingToolongA.cpp), [width matrix](shared/fudgelessslippingtoolong_width_matrix_001.hpp), [micro widths](shared/fudgelessslippingtoolong_micro_widths_001.hpp) | Distinguish allocated limb capacity, used limbs, zero capacity, numerical zero and NOP; retain expected rejections and independent width witnesses. Historical dependencies remain subject to current admission policy. |
| [SNEAKYTOOLONGA](shared/SNEAKYTOOLONGA.hpp) | A synthetic differential comparison is not actual TPM access, bypass or security qualification. |
| [SUPERTOOLONG](shared/SUPERTOOLONG.hpp) and RESTING/SLEEPING/JUMPING/SWIMMING/FLYINGTOOLONG | Gene membership, expressed mask and provenance are distinct; retirement retains historical membership evidence. Metaphor only, not biology. |
| [JEWELS / JEWEL5D](shared/SLOPPY_BIG_BANG.hpp) | Complement only within the declared gene mask; preserve participant/source identity, explicit permission and provenance. NULL is neither false nor zero; missing witness remains HOLD. Historical default arguments do not constitute authorization for new use. |
| [STRINGYTOOLONG / SHINYJEWEL](shared/STRINGYTOOLONG_SHINYJEWEL.hpp) | Keep all four original lane IDs, signs, source samples and independent research receipts; reject duplicate facets, invalid tags or mismatched residuals. Faceting is not the JEWELS bit complement. |
| [FLAWLESS TOPAZ](shared/FLAWLESS_TOPAZ.hpp) | PARCHMENT_PAPER capacity 16 is not 16 active records; preserve stable variable IDs, active flags and gate results independently; no gemstone certification. |
| [APEX CRYSTAL](shared/APEX_CRYSTAL.hpp) | Preserve rigging, source pose and independent pyramid/shark evidence; a HOLD or FAIL cannot be turned into PASS by composition. |
| [GLINT13D](shared/GLINT13D.hpp) | Historical 13D name retained; ordinary membership is limited to 12D and 13D requests reject; preserve U/S/G wing order and rank/unrank validity. |

### Required PR evidence

For each changed type/family, identify canonical source and applicable axes, give a positive control and at least one negative control (missing, reserved, invalid, unauthorized, lossy or conflicting as applicable), record exact source revision and results, and retain independent review/authorization. Use existing canonical contracts instead of duplicating validation. New or revised LONGA numerical conversions MUST follow the [ROUND-FIRST policy](shared/precision_rounding_policy_001.hpp) and [exact rational adapter](shared/toolong_ratio.hpp); exact transport is not silently rounded.

If the contribution exposes a legacy violation, record it as HOLD and propose a scoped remediation; do not erase it or assert repository-wide compliance. This requirement governs all contributors and review scopes, but does not itself install branch protection, execute a test, authorize release, or supersede the native-only and exact 0BSD admission policies.


## PENNYWORTH attribution and PENCE review (required)

**Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824**

For confirmed first-party material, include the complete, verbatim root `LICENSE` notice, permission grant and warranty disclaimer at the earliest format-safe position. An SPDX identifier may supplement, but may not substitute for, the full statement under this repository policy. Never remove original third-party notices or assume a license grant. For immutable reference text, generated/evidence files, strict formats, binary assets and no-comment source contracts, use a path-specific attribution record or a format-safe sidecar. Record unresolved provenance in PENCE as HOLD; do not apply 0BSD or BSD-1-Clause by guesswork. Every contribution must identify licensing and rights provenance for new or modified files; no unresolved material rights conflict may be approved. See [attribution inventory](LICENSES/ATTRIBUTION.tsv) and [registry](LICENSES/README.md).

## Native-only execution rule (IRON)

- Keep all targets in required ISO C++20 with extensions OFF. Current compiler policy (PR #32): Clang/AppleClang prohibited. MSVC uses `/O2`; any non-Windows toolchain requires separate approval, with `-O2` on native toolchains. No O0 or O3. macOS/OpenBSD remain HOLD until a non-Clang native build is reviewed. Do not insert O0. Follow the [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#main).
- Use the latest stable locally installed PowerShell Core and `Set-StrictMode -Version 2.0` for verification scripts. Follow the [PowerShell beginners reference](https://www.reddit.com/r/PowerShell/wiki/beginners/).
- **Do not add GitHub Actions workflows, GitHub-hosted or self-hosted runner jobs, remote VM builders, Node/npm-based actions, runtime downloads, MCP dependencies, remote build services, or CI API calls.** The separately requested Docker exception is *local-only, digest-pinned, already cached, network-disabled, non-root, source-read-only* and may run only through `docker/compose.release.yml` and its fail-closed GAMP4 wrappers. Docker is not a replacement for native macOS or Windows OS/ABI verification, and does not authorize remote image publishing.
- Local Git commands used to inspect already checked-out source are permitted. No automated Git network fetch is performed by the native verifier. A code and binary dependency review is still required before certifying network isolation.
- Use `CXX_STANDARD 20` (numeric language level), `CXX_STANDARD_REQUIRED ON` (boolean strictness), and `CXX_EXTENSIONS OFF` (ISO mode). The parity-core object may satisfy a machine-CALL-free gate only when its disassembly is actually inspected; CLI and test harness calls have separate contracts.
- Do not substitute an unverified PowerShell version as 'latest'. The operator must independently confirm the release and pass the version and matching official release link; the local script fails closed if the installed version differs.

## Explicit operator-requested Docker release exception (2026-11-19)

This change **supersedes only the earlier absolute container prohibition** for the limited local release-validation workflow. No hosted runner, workflow YAML, remote builder, automatic Docker pull, registry push or release publication is enabled. Previously existing Docker scripts and images retain their historic source/provenance and cannot be silently relabeled as validated.

- Use an operator-reviewed, SHA256 digest-qualified builder already present in the *local* Docker image store. The wrapper refuses remote daemon endpoints, unpinned images, and missing local bases.
- Require full CMake/CTest plus **12 distinct GAMP4-style URS-11..22 PASS records** for each executable native Linux, macOS and Windows platform. Android NDK ABIs are **cross-compiled**, conditioned on exact-source Linux GAMP4 evidence; Android device OQ is not performed.
- macOS builds run on actual Apple hosts and Windows builds run on compatible Windows hosts. A Linux Docker image cannot validate either operating-system kernel. An OCI image containing mixed-OS release archives is transport-only, not a runnable Windows/macOS/Android container.
- `ci/Assemble-Gamp4-Release.sh` refuses missing profiles, source SHA mismatches and SHA256 changes. It creates a local **STAGED_NOT_PUBLISHED** release bundle. The separate scratch OCI payload creator neither pushes an image nor creates a GitHub release. Human release authorization, third-party licensing and final review remain explicit.
- `gate-no-std-repository` and the historic residual-source gate retain their independent blocking status until legacy code is actually migrated/reviewed. A container cannot turn those failures into green claims.

See [GAMP4 Docker release protocol](docs/GAMP4_DOCKER_RELEASE.md).

## STD-free source and binary boundaries

- The new throughput engine must use **no C/C++ standard-library includes, `std::` APIs, compiler builtins or implicit heap allocation** in the ten tracked native parity/throughput/Suite/core-probe source files enumerated by `gate-no-std-throughput`. Use C++20 core-language features with native Win32/POSIX APIs where operating-system interaction is unavoidable.
- Run `sh ci/t-cross-posix.sh gate-no-std-throughput` for the new module. Run `gate-no-std-repository` for strict whole-repository inventory and `gate-no-std-binary` for direct runtime imports of the new CLI. These are distinct tests; a pass in one does not make another pass.
- Do not label system libraries such as POSIX libc, Windows UCRT, or compiler-provided runtime support as absent without a compiled binary import/dependency audit. No assumption of heap secrecy, guaranteed NUMA locality, zero machine calls or full zero-CRT operation follows from header-free source.
- The Pentagonal Suite operation family is an additive source module: `include/pentagonal_suite.hpp`, `src/suite_main.cpp`, `tests/pentagonal_suite_test.cpp`. These three files must contain **zero code comments** and remain STD-free; run `sh ci/t-cross-posix.sh gate-suite-no-comments` and `gate-no-std-throughput` before review. Do not replace or silently rename the existing XOR formula, parity executable, or persisted stream identity. See [Pentagonal Suite protocol](docs/PENTAGONAL_SUITE.md).
- The existing parity and historical modules are preserved pending staged, independent migration and regression evidence. See [STD-free T-CROSS](docs/STD_FREE_NATIVE_T_CROSS.md).

## Local OS/ABI matrix and complete-repository migration

- Use [`ci/native-platform-matrix.yml`](ci/native-platform-matrix.yml) as the **data-only** platform manifest. Build macOS/Linux/Android archives via `sh ci/Build-PlatformMatrix.sh <fixed-profile>`, or Windows Win32/x64/ARM64 archives via `ci/Build-PlatformMatrix.ps1` with the locally verified latest PowerShell version. No hosted runners, VM images, downloads, package managers or container build pipeline are permitted.
- `SWE_STD_FREE_CORE_ONLY=ON` deliberately builds just the standard-library-free C++20 core archive and public headers. This does not certify the historical full repository. Keep the default full build and its existing mathematical tests available.
- Generate [`.iron-std-free-inventory.yml`](ci/Export-StdFreeInventory.sh) from current tracked source before claiming repository-wide compliance. All unresolved standard-library references must remain identified as **BLOCKED**, not erased by renaming, excluding or deleting source files.
- The alternative [STD-free parity CLI](src/parity_std_free_main.cpp) must pass its six native CTests and be compared with the existing parity executable, including input grammar limitations, before it can replace anything.
- Native archive generation is not evidence of execution on target OS/CPU hardware, Android APK functionality or freedom from compiler/libc/UCRT imports. Preserve compiler version, source SHA and real test results per profile. See [platform matrix protocol](docs/NATIVE_PLATFORM_MATRIX.md).

## Review workflow

1. Start from a locally reviewed checkout of the repository and create a topic branch.
2. Make targeted source or documentation changes. Preserve provenance, original algorithm definitions, experimental protocol IDs, and source history.
3. The canonical audit command is `sh ci/t-cross-posix.sh`, which generates local `.iron-t-cross-diff.yml` and `.iron-std-free-inventory.yml` from Git, then attempts the ordered fail-closed POSIX gates. The [Taskfile v3](Taskfile.yml) is a declarative alternative; its external Task binary is not required or installed by the project. For the Windows-specific Magic Comb and MSVC /O2 runner, use `ci/Invoke-NativeCore.ps1` only after independently reviewing the latest stable PowerShell release.
4. Review the local `.iron-native-evidence.json` report and the CTest output. The report records an operator assertion, not a live-verified release fact. Do not include private workstation paths or identifiers in public issue text.
5. Open a pull request with Git-derived T-CROSS YAML and side-by-side evidence and explicit PASS, FAIL, and NOT TESTED labels. Do not merge because a historical GitHub Actions check is green.

## Boundaries

No GitHub-hosted CI or automatic release job is configured on the current native-only PR branch. Historical workflow definitions remain in Git history and may remain on `main` until the approved PR is merged. Manual-use historical Docker and Java sources are not called by the native entrypoint, but remain subject to separate audit.

The project is licensed under [0BSD](LICENSE).

## STANDARD/1 (mandatory for future contributions)

Apply [STANDARD/1](docs/STANDARD.md) to every contribution: declare scope, source revision, assumptions, counterpoint, invariants, regression evidence, native MSVC status, attribution/PENCE, accessibility and explicit approval. Missing or failed required evidence is HOLD; retain original records and disclose limitations. Exploratory models are not production or clinical claims. Existing stricter rules remain in force; this policy does not itself configure branch protection.

## INTEGRITY silver thread and ENTROPY observation

For new or changed computational composition boundaries, retain the original domain-specific witness and evaluate its independent scope-bound [INTEGRITY and ENTROPY contract](docs/INTEGRITY_ENTROPY.md). Reuse `swe::integrity` for applicable DEKTANA/CONFORMANCE qualification; do not duplicate or replace underlying algorithms, infer evidence from status or use an expected-negative pass as successful execution. Record missing evidence as HOLD, retain demonstrated failures and distinguish the project-local ENTROPY observer from scientific entropy. A generic borrowed witness is not automatic caller migration or proof of source association. Where the contract does not apply, record the reason; do not impose a numerical qualification on people, relationships or consent. Native compilation, actual execution, source authentication, independent rights review and release authorization remain separate.
