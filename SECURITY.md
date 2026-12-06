<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->

# Security policy

## SURRENDER safety boundary

Read the [canonical SURRENDER safety statement](docs/SURRENDER_SAFETY.md). Conceptual models do not authorize physical realization; the proposed 9D/8D review boundary is project-local, not a hardware specification. Physical qualification remains HOLD pending independent evidence and explicit review.


The repository's original core is a small standalone numerical C++20 program. The wider research tree contains additional experimental build, documentation, local-loopback, interoperability and third-party-tooling surfaces described by the README and their own scoped records. Do not infer repository-wide network isolation, dependency absence, production readiness or security certification from the original core's properties. Experimental network-related models and tests are not authorization to contact external systems; each surface retains its own evidence, provenance and release status.

## Report a security issue

Please avoid posting exploit details in a public issue. Contact the repository maintainers through GitHub's private vulnerability reporting, if enabled under **Settings → Code security**, or use the organization's established private contact channel.

## Scope

The program accepts five numeric command-line inputs and validates that they are finite values within [0, 1]. Results are mathematical parity values, not claims about faces, identities, age, or relationships.

For non-security accessibility barriers, see [ACCESSIBILITY.md](ACCESSIBILITY.md). Do not disclose private information in public reports.

## Repository-wide security review (required)

The following surface inventory is a review scope, not a claim that every path is executable, admitted, secure or currently deployed. It supplements the original core statement and the SURRENDER boundary above. Review actual source and build configuration at the exact candidate revision; historical files and reference texts do not establish active dependencies.

| Surface and source anchor | Required review |
| --- | --- |
| Original [parity executable](pentagonal_xor_cpp20.cpp), [public headers](include/) and [build configuration](CMakeLists.txt) | Input grammar, bounds, numerical domains, integer overflow, memory lifetime, ABI, actual linked dependencies. Scope each claim to the tested target. |
| [Shared research models](shared/), [codecs](docs/UNIVERSAL_CODEC.md) and [WATCHGUARD](shared/WATCHGUARD.hpp) | Explicit initialization, source presence, capacity/occupancy, invalid states, reversible transport and independent qualification. A checksum, XOR, reversible encoding or symbolic guard is not authentication, encryption or a security proof. |
| [DIAERY](diaery/), [DIHAODA](dihaoda/) and [experimental interfaces](docs/experiments/) | Untrusted text and length bounds, Unicode identity, caller-owned storage, stale UI commands, deliberate activation, clipboard and export privacy, DLL/ABI boundaries. No source observation or private record is automatically authorized for export. |
| [Repository Wiki](.wiki/) and [native Wiki audit](wiki.cpp) | Treat document text and links as data, not instructions to execute. Distinguish local graph coverage from browser rendering, external-link safety and accessibility. |
| [Network-related models](docs/NETWORK_PRIME_Q_TX_RX.md) and [historical TCP255](docs/PENTAPI_TCP255_LAP_001.md) | Separate symbolic routes and local-loopback experiments from actual network access. Review endpoints, imports, permissions and runtime isolation independently; no external contact or live experiment authorized by this policy. |
| [Build and qualification scripts](ci/), [historical workflows](.github/workflows/), [packaging](packaging/), [Docker history](docker/) and [interoperability experiments](quaddi-ni/) | Identify actual active execution paths, compiler identity, dependencies, artifact integrity, privilege boundaries and network behavior. Historical workflow presence or toolchain references are not permission to run them. Current AGENTS and CONTRIBUTING admission rules govern. |
| [Attribution registry](LICENSES/README.md) and [release preflight](docs/RELEASE_PREFLIGHT.md) | Preserve original grants, exact source revision, per-test evidence and independent release decision. A license match or successful build is not security qualification. |

For each material changed surface, record the exact Git revision, affected entry points, trust boundaries, expected input domain, dependencies, positive and negative controls, observed results and limitations. Distinguish source inspection, authored assertions, compilation, native execution, sampled process evidence, binary/import inspection and independent authorization. Missing evidence remains HOLD or NOT TESTED; demonstrated failures remain FAIL. A default field, successful test, report, render or reference cannot establish authority. Preserve original evidence and do not weaken controls merely to obtain PASS. Apply the [contribution requirements](CONTRIBUTING.md) and [engineering policy](AGENTS.md).

Report suspected vulnerabilities privately through the existing reporting routes above; do not publish credentials, private data or operational exploit details in public issues. Record only the minimum necessary sanitized reproduction evidence and its exact revision. Confirmed findings require scoped remediation, regression checks and independent review; an unverified suspicion is not a finding of compromise.

This document does not establish a complete threat model, configure permissions or branch protection, execute network tests, certify security, authorize physical realization, or change the release status. Repository-wide security qualification remains HOLD pending actual source, native and dependency review.

