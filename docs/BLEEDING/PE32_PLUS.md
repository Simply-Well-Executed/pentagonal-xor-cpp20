<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# P1 — one selects PE32+

The primary native build uses AMD64 with compact fields and exact 64-bit arithmetic. A request for 1 is explicit. Choosing the primary development platform cannot turn an unknown request into a valid one.

## Worked example

- Start with `1`, an empty left slot and a right record of `0x8664` and `0x020B`. Require matching scope evidence.
- Form `0x8664020B` in unsigned arithmetic. Test the high bit before and after extraction. Expect `MATCH_1` and selection of the right member.
- Replace Machine with `0xAA64`. Magic is still PE32+ but the ARM64 identity falls outside the AMD64 profile. Expect `REJECT / PROFILE`.
- Repeat with `0xFFFF8664` before narrowing. The low bits resemble the expected value. The range guard must still reject the input.

## Implementation boundary

Plan a distinct AMD64 target for the new checks. The existing [TR.02 control](../BIOFIZZ/TRENDING_TR02_QUALIFICATION_V01.md), [R11](../../ci/biofizz_trending_tr03_r11/CMakeLists.txt), [R12](../../ci/biofizz_targetting_tr04_r12/CMakeLists.txt) and [R13](../../ci/biofizz_precise_r13/CMakeLists.txt) suites keep their own scope. The comparison consumes audited public outputs and immutable identities. It must never set a caller-controlled qualification flag.

The [scalar V03 profile](../BIOFIZZ/TARGETTING_MINIMA_SIMPLA_V03.md) avoids explicit vector algorithms. MSVC retains the default [x64 instruction baseline](https://learn.microsoft.com/en-us/cpp/build/reference/arch-x64?view=msvc-170). Inspect code generation before making any instruction claim.

## Station order

The [lot register](LOTS.tsv) controls readiness. Each batch pairs a deliverable with a separate challenge. A validation station prepares its expected outcomes independently before seeing candidate results. Work follows the [operand contract](CONTRACT.md) and [common qualification rules](QUALIFICATION.md).

### B01 L03 P1-I — Define the one request

Specify a present operand with the exact value 1 and a single right-hand AMD64 record. Preserve the literal PE32+ label and the plus sign across plain text, filenames and display. Reject truthiness as a decoding rule.

- **Entry.** Start from the pinned source and program brief.
- **Evidence.** P1 request specification and named example.
- **Exit.** Only 1 selects the right slot. A nonzero unknown value, a missing request and an explicit null cannot select it.

### B01 L04 P1-V — Challenge the right-hand role

Prepare expectations from the published field identifiers. Include 1 with an empty right slot, an accurate P0 pair in the right slot, two records, an invalid tag, and null with a single AMD64 member. Exercise an already populated output record.

- **Entry.** L03 accepted.
- **Evidence.** Independent one-case decision table and preserved sentinels.
- **Exit.** A valid record produces MATCH_1. Null with the right member alone holds, and no invalid request reuses a previous selection.

### B02 L09 P1-I — Represent AMD64 without implicit widening

Keep both metadata fields 16-bit in the external contract. Widen before the logical shift. Keep addresses and sizes separate from the identifier. Assert the LLP64 model at the native boundary and give checked rules for any conversion back to compact storage.

- **Entry.** L04 accepted.
- **Evidence.** P1 layout rationale and inverse examples.
- **Exit.** Packing yields 0x8664020B on either pointer width. No narrowing precedes validation and no signed shift occurs.

### B02 L10 P1-V — Audit high-bit handling

Reconstruct the high Machine byte independently. Test 0x8664, its byte swap, a sign-extended copy, high bits above bit 15, an otherwise correct PE32 Magic and a half-present slot. Include a field equal to 0xFFFF.

- **Entry.** L09 accepted.
- **Evidence.** High-bit challenge trace and output deltas.
- **Exit.** Only the complete canonical pair passes. Machines with high-bit contamination fail even when their low 16 bits match.

### B03 L15 P1-I — Implement exact P1 matching

Require Machine 0x8664 and Magic 0x020B together. Check the role before evaluating the derived XOR witness. Keep other PE32+ architectures outside this profile and report the actual observed fields without converting them.

- **Entry.** L10 accepted.
- **Evidence.** P1 comparator and named exclusion list.
- **Exit.** A valid image for an unsupported architecture cannot enter P1 through shared Magic, bit width or a generic 64-bit flag.

### B03 L16 P1-V — Enumerate the P1 boundary

Sweep every 16-bit Machine for Magic 0x020B and every 16-bit Magic for Machine 0x8664. Challenge all 32 single-bit modifications of K1. Include ARM64 and IA64 as correctly identified out-of-scope examples.

- **Entry.** L15 accepted.
- **Evidence.** AMD64 enumerations and exclusion receipts.
- **Exit.** One exact match per sweep. All 32 mutations fail. No host pointer observation can turn a mismatch into a match.

### B04 L21 P1-I — Bind AMD64 to its controls

Keep the original AMD64 suites on their declared source. Specify a separate V03 build from the candidate revision. Preserve the original R12 and R13 namespaces, scope IDs, numerical bounds and prospective staging order.

- **Entry.** L16 accepted.
- **Evidence.** AMD64 source map and control-to-candidate comparison.
- **Exit.** Historical evidence remains attached to its original revision. The new binding cannot overwrite or inherit an older pass.

### B04 L22 P1-V — Check AMD64 numerical invariants

Exercise the same ordered cases as P0 with independent expected records. Reserve live execution claims for B05. Include ±4 × 10¹² residual numerators and the fractional case. Compare CROWN review totals, pending, UNOBSERVED and CANCELLED without inferring a zero residual from absence.

- **Entry.** L21 accepted.
- **Evidence.** AMD64 field trace and reconciliation report.
- **Exit.** Each valid result agrees with the independent expected fields. A stale or tampered summary fails audit and publication is still held.

### B05 L27 P1-I — Stage the 64-bit build

Record the approved AMD64 shell, isolated build directory, tool versions, effective /O2 and language flags, dependency closure and binary hashes. Keep the V03 default x64 architecture settings. Collect effective compiler options and disassembly separately.

- **Entry.** L22 accepted.
- **Evidence.** AMD64 build recipe, artifact inventory and instruction log.
- **Exit.** Eight-byte pointer evidence and the AMD64 image identity agree. An omitted explicit /arch option supplies no SIMD-free certification.

### B05 L28 P1-V — Qualify AMD64 execution

Verify original control suites and the separately named V03 case. Run runtime-dependent data, audit imports, instructions, helpers and stack, then compare with the signed exact oracle. Reconcile hardware and process evidence with actual run timestamps.

- **Entry.** L27 accepted.
- **Evidence.** Native AMD64 logs, control receipts and memory evidence.
- **Exit.** Every required result is bound to its actual checkout. A configuration-only success or an unrelated CTest pass leaves this lot open.

### B06 L33 P1-I — Assemble the P1 handoff

Supply PN with the AMD64 artifact identity, canonical fields, associated build and execution receipts and the common cohort reference. Demonstrate hard rejection of a re-labeled P0 record. Define withdrawal when an SDK or binary changes.

- **Entry.** L28 accepted.
- **Evidence.** P1 handoff manifest and invalidation exercise.
- **Exit.** The handoff can be independently traced and withdrawn. It grants no authorization to run, distribute or select a pair.

### B06 L34 P1-V — Decide P1 readiness

Reconcile the six P1 station pairs, baseline differences, code generation, independent rights review and failure history. Identify any unsupported platforms and unproven performance claims by name. Record an explicit AMD64-only disposition.

- **Entry.** L33 accepted.
- **Evidence.** P1 decision with reviewer scope, evidence and exceptions.
- **Exit.** Every mandatory P1 check has a disposition. Missing native, independent or provenance evidence keeps P1 and dependent PN decisions on HOLD.

## Station handoff and withdrawal

Record the AMD64 build independently, including any historical control failures. A successful P1 comparison cannot cover a missing Win32 run. Preserve differences in layout, stack and helpers even where the numerical result is identical.

Use [the shared source and review record](REVIEW.md) for custody, cross-project exceptions and the authorization boundary.

## Navigation

- [Repository home](../../README.md)
- [BLEEDING program index](README.md)
- [Previous chapter, PE32 project](PE32.md)
- [Next chapter, PE64 project](PE64.md)
