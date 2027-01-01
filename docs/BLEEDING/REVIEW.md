<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# BLEEDING R01 source and review record

**Decision requested.** Review the project boundaries and work breakdown. PE64 semantics remain a candidate. This record grants no automatic approval, distribution or execution.

## Scope and original sources

The program brief specifies a 0-case called PE32, a 1-case called PE32+ and a null-operand case called PE64. It also calls for a separate implementation and validation station per project. The ordered pair, role names, synthetic binding tokens, lot numbering and acceptance conditions are proposed here. New reader-facing prose and synthetic fixtures accompany established project controls. No third-party source code, binary or standard text is incorporated.

The baseline is [main at 6d92a93e](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/commit/6d92a93ed66be95058f546e34b479cb2a38bae0b), tree `d2bc64ab13067e7cedacccbe4248b88fa2036748`. The [PR #458 merge](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/pull/458) precedes [PR #702](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/pull/702) on this history. Validation follows the actual candidate revision. The PR description records its Git comparison without creating a self-referential source hash.

| Control | Git blob at the base | Retained boundary |
| --- | --- | --- |
| [TR.02 V01 lock](../BIOFIZZ/TRENDING_TR02_SOURCE_LOCK_V01.tsv) | `614664067825b7d9a4774d23e9c448fe2930982f` | Preserve six separate suites and their approved subjects |
| [R12 ledger](../../shared/BIOFIZZ_TARGETTING_TR04_R12.hpp) | `99bdf195ed857c6314acea2eaaa3701240e1bc55` | Stage and audit before observation, inclusive scoring and publication HOLD |
| [PRECISE R13](../../shared/BIOFIZZ_PRECISE_R13.hpp) | `cd6127257cbb4dfec5d173a76ed35122adcec2f9` | Refine the audited verdict without detaching the original |
| [Dual-width fixture](../../tests/BIOFIZZ_TARGETTING_DUAL_WIDTH_V01_test.cpp) | `319f8a935c3a7a61aba62c934b734cba5354da0a` | Common field and lifecycle checks |
| [V03 build](../../ci/biofizz_targetting_minima_simpla_v03/CMakeLists.txt) | `57a4b7a53839fb56424d28190103158448953016` | Separate 32-bit and 64-bit targets |

All nine header IDs in the [dual-width record](../BIOFIZZ/TARGETTING_DUAL_WIDTH_V01.md) match the baseline tree. Published numeric field definitions come from [Microsoft PE Format](https://learn.microsoft.com/en-us/windows/win32/debug/pe-format). The [Cisco ACL reference](https://www.cisco.com/c/en/us/support/docs/security/ios-firewall/23602-confaccesslists.html) explains wildcard masking. The [x86](https://learn.microsoft.com/en-us/cpp/build/reference/arch-x86?view=msvc-170) and [x64](https://learn.microsoft.com/en-us/cpp/build/reference/arch-x64?view=msvc-170) compiler options delimit code-generation claims. These are reading references only.

## Planning evidence

All following PASS entries refer to arithmetic or document consistency during authoring. They are reproducible checks on a proposed contract, with no C++ compiler, file loader, hardware or target process involved. There is no independent sign-off. Repeat them against the saved files before relying on the plan.

| Check | Observation | Verdict and limit |
| --- | --- | --- |
| Dependency walk | 36 unique lots, 57 directed prerequisite edges, two roots and all 36 reachable by tracing back from L36 | PASS for the proposed schedule |
| Station balance | Three projects with 12 lots each, six stations with six each, six batches with six each | PASS for counts only |
| Fixture consistency | Recalculated all 64 literal rows against the ordered rules. No mismatch in decision, reason, projected key or role | PASS for the authored table |
| Machine census | 65,536 words checked. The wildcard has 64 matches with 62 extra words. Applying the XOR twice restores all inputs | PASS for integer identities |
| Five-Magic grid | 327,680 comparisons. Two matching pairs, zero disagreements between anchored XOR and literal tuples | PASS on the declared grid |
| Two fixed-Machine sweeps | 65,536 Magic values for each Machine. Only 267 for x86 and 523 for AMD64 match | PASS for these two fixed roles |
| Bit mutation | 32 flips for each endpoint key and 64 flips for the pair. All 128 changed words differ from the allowed identity for their role | PASS on synthetic words |
| Product | Implementation, independent validation, native MSVC, CTest, disassembly, host CPU and resource measurement | NOT_TESTED |
| Authority | PE64 semantics, rights review, merge, package and release | HOLD |

### Reproduction notes

1. Read the TSV header and each nonempty record exactly. Verify field counts, case uniqueness, dependency existence and that each prerequisite appears earlier. Starting at L36 follow predecessor IDs recursively, deduplicating visited IDs. Compare the result with the entire set. Count by project, station and batch independently. Reconcile names and evidence fields to the chapter headings and deliverables.
2. Derive expected values before reading the fixture output columns. Classify presence and binding according to the [contract](CONTRACT.md). Use the decimal radix oracle in [qualification](QUALIFICATION.md). Compare the four expected fields after derivation and retain the offending ID if they differ.
3. For each Machine word, count mask matches and recover the original via two applications of the difference. For each of the five Magic values, test whether the unsigned logical key differs from K0 by zero or the complete delta. Compare against literal field equality. For the reverse sweeps fix each Machine and enumerate Magic. Use a counter wider than 16 bits.
4. For each of the two valid keys and for their ordered pair, invert one bit at each position in the corresponding word. Verify the original position constraints after decomposition. Check a separate example where both fake Machine fields preserve the difference. A reversibility identity alone cannot qualify the role.

These calculations are author-side consistency checks. Implementation and independent challenge are still mandatory even if every value above reconciles.

## Contribution requirements

- **EQUILIBIRIUM.** This documentation change adds no executing data path. For planning, the first prefix is one occupied, scoped member with an exact inverse. The second is the ordered pair with both roles recoverable. A request is a discriminant. Widths, evidence columns, six wildcard bits and 36 work items do not define additional computational dimensions. No high-dimensional cache or physical application is proposed.
- **Identity, capacity and occupancy.** A role has one available slot. PN has two roles. A present zero, missing slot, explicitly absent numeric operand and unknown field have different meanings. Domain and inverse checks are in the contract. Capacity does not establish occupancy or authority.
- **INTEGRITY and ENTROPY.** Preserve the original witnesses and apply the [integration guidance](../INTEGRITY_ENTROPY.md) at a future composition boundary. No existing consumer is migrated. The wildcard population measures combinations only. A spread of bit patterns supplies no trust evidence.
- **Scope.** No LONGA or JEWELS value, rounding, interface, observable timing, import surface or computation changes here. No optimization claim requires a speed comparison. Any future optimization must preserve CLEAN_FOLD before NEAT_FOLD. Treat the [contribution guide](../../CONTRIBUTING.md), [repository policy](../../AGENTS.md) and [STANDARD/1](../STANDARD.md) as the starting review references.
- **Accessibility.** The chapters use text, named navigation, headings and ordinary links. No instruction depends on shape or color. The TSV contracts are described in prose, including typed absence. Review keyboard order, zoom, reflow, high contrast, screen-reader announcements and data navigation on the actual host. Assistive technology and visual rendering are NOT_TESTED. Report a barrier through the [written contribution route](../../ACCESSIBILITY.md).
- **Accountability.** Follow the [professional review guidance](../PROFESSIONAL_ACCOUNTABILITY.md). Record preparer, independent reviewer, scope, conflicts, evidence, dissent and authorized decision separately. No named stakeholder is presumed to have approved a design. The [safety boundary](../SURRENDER_SAFETY.md) remains in force. No physical deployment is proposed.

## Attribution and inherited exceptions

The [root license](../../LICENSE) supplies the full notice in each new Markdown file. This notice also serves as the path-specific first-party sidecar for `docs/BLEEDING/LOTS.tsv` and `docs/BLEEDING/VECTORS.tsv`. The [attribution ledger](../../LICENSES/ATTRIBUTION.tsv) retains its own [existing sidecar](../../LICENSES/ATTRIBUTION.tsv.license) and SELF_EXCLUDED rule. Preserve reference materials and earlier receipts. PENCE similarity and rights review remain independent.

**Baseline inventory HOLD.** Exact case-sensitive comparison of the untruncated Git tree to the existing ledger yields 3,945 blob paths and 2,178 nonblank data rows across 2,136 unique paths. Two blank lines were ignored. Of the tracked paths, 2,072 have at least one matching blob ID, one is the self-excluded ledger, 62 have records without a matching current ID and 1,810 have no exact path row. One ledger path is absent from this tree. Seventeen paths have repeated records, giving 42 rows beyond the first. Duplicate counts overlap the other categories.

This is an inventory comparison across all tracked blobs, including retained material. It does not determine license eligibility or authorize mass edits. Preserve the original ledger bytes and append only the BLEEDING records. Reconcile the existing path gaps, historical duplicates and rights in a separate scoped review. Keep the program on HOLD pending necessary review.

## Reconsideration and rollback

If review chooses a different null behavior, retain R01 and introduce a new contract ID, truth table and independent review. Re-evaluate all dependent lots. If this planning package is withdrawn, retain its commit and evidence in history. A reviewed revert may withdraw the added documents and their accompanying rows together. No migration of product data or reverse translation of executable images is required.

## Navigation

- [Repository home](../../README.md)
- [BLEEDING program index](README.md)
- [Previous chapter, Validation and release plan](QUALIFICATION.md)
- [Next chapter, BLEEDING program index](README.md)
