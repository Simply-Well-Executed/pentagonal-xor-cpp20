<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->

# STANDARD/1 C++20
Status: proposed contribution contract; native execution and independent review HOLD.

Every contribution records scope, canonical source and exact revision, explicit assumptions and counterpoint, invariants, positive and negative regression evidence, actual native MSVC execution status, attribution/PENCE, accessibility and explicit approval. Use PASS, FAIL, NOT_TESTED or justified NOT_APPLICABLE. Required evidence cannot be waived. A reference is a pointer, not proof; reviewers must verify its contents independently. Failure remains evidence and never becomes policy.

Separate exploratory models from production functions; separate established research from analogy. Define units and domain before arithmetic; check bounds before mutation; preserve source and invalid-input behavior. Use exact comparisons where possible and document rounding otherwise. For optimization, CLEAN_FOLD precedes NEAT_FOLD. No unsupported performance, clinical, legal or physical claims. No new remote build or dependency surface. Apply current AGENTS.md and exact 0BSD policy, retaining conflicting historical records without treating them as permission.

A draft can contain HOLD items; no approval or release until required evidence qualifies. A new run has a new revision-bound receipt. STANDARD is a local evidence contract, not certification or automatic branch protection.

## ALONZ / WIDE64

Mandatory first-party numerical arithmetic policy: compute in at least explicitly signed/unsigned 64-bit integer arithmetic, promoting operands before each operation, not its result. Establish units, sign, width and range of every intermediate; reject overflow, underflow, invalid divisor/shift and out-of-domain inputs before evaluation. Check representability before narrowing. If exact results exceed the 64-bit domain, HOLD or use a separately approved checked exact representation; do not silently wrap or approximate. Fixed-width storage, encodings and intentionally modular/bitwise operations or bounded control/index expressions may retain their contractual width only with documented bounds and semantics. This rule supplements, not replaces, exact-rational, rounding, memory, ABI and security requirements. Preserve historical receipts; changes require new source-bound regressions and native qualification. See [AGENTS.md](../AGENTS.md) for repository-wide review obligations. This is mandatory contribution policy, not a claim of automated enforcement or retroactive compliance.
