<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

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
