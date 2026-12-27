<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# BLEEDING R01 validation and release plan

**Starting state.** The program has a checked plan and constructed examples. Native qualification is pending. Validation stations prepare their own expectations before inspecting the candidate's output. An implementer can demonstrate a result but cannot grant independent acceptance.

## Read the two registers

[LOTS.tsv](LOTS.tsv) and [VECTORS.tsv](VECTORS.tsv) use UTF-8, tab-delimited fields, a single header and one record per line. There are no embedded tabs or quoting rules. Preserve the case of every token. Retain the source bytes and reject an invalid import before evaluating a candidate.

- LOTS lists the stable lot ID, batch, project, station, prerequisites, work, initial state and required evidence. A dash means no lot predecessor. All comma-separated prerequisites must be satisfied. A root lot still requires the program brief and applicable source policy.
- VECTORS supplies a case ID, request, left Machine and Magic, right Machine and Magic, binding, expected decision, reason, output key and member selection. Start each call with an independent sentinel. Repeat in sequence with a previously populated result.
- G01–G06 test request decoding. Z01–Z18 and O01–O18 cover the two native profiles. N01–N22 cover null, including competing errors. The fixture count and wildcard population happen to be the same size. Their members and purposes differ.
- `ABSENT` means no request. `EMPTY` means an empty token. `UNKNOWN` is an unrecognized tag. `BAD_TAG` represents conflicting tag and payload. `NULL` is the explicit null tag. Numeric request tokens use decimal. Never convert through a Boolean or pointer.
- The Machine and Magic columns use uppercase hexadecimal without a prefix. Decode wide enough to test the 16-bit bounds before narrowing. A single dash is an absent field. `-1` is negative one. `GGGG` is deliberately malformed. Preserve excess high bits until range validation.
- `OK` represents matching synthetic evidence. `MISSING` lacks proof, `STALE` has an expired binding, `CONFLICT` identifies incompatible sources and `OTHER` is an unknown binding. A production adapter must independently resolve actual evidence.
- Output keys have eight or sixteen hexadecimal digits including leading zeros. `NONE` means the successful pair intentionally selects no member. A dash in an output column means no new result was committed. Confirm preservation of the prior record independently.

## Oracle and comparison procedure

1. Freeze the exact candidate tree, test corpus, expected values, profile, environment and receipt locations. Use fresh, disjoint workspaces for every run. Separate the record of who prepared the cases from the identity of the reviewer.
2. Use an independent oracle with the decimal Machine values 332 and 34,404 and Magic values 267 and 523. Compare role-specific tuples literally. Compute a key by multiplying Machine by 65,536 and adding Magic. Recover both fields by quotient and remainder. For the null projection use radix 4,294,967,296. Never call the candidate comparator inside its oracle.
3. Apply the [ordered contract](CONTRACT.md) and compare decision, reason, original evidence references, key, selected role, presence and state before and after. Preserve the first difference, all observed differences and the original input. Stop dependent acceptance on any discrepancy.
4. An expected rejection passes only if the correct input is rejected for the correct reason with state intact. A crash, missing observation, skip, stale success or wrong rejection fails that case. Follow rejection with a valid request to verify recovery.
5. Supply new runtime inputs after compile-time checks. Compare each native target independently against the oracle before comparing them with each other. Two copies of the same error could otherwise agree.

### Required populations

| Population | Construction | Expectation |
| --- | --- | --- |
| Literal requests | Replay all 64 rows | 1 MATCH_0, 1 MATCH_1, 1 PAIR_ONLY, 13 HOLD and 48 REJECT |
| Machine wildcard | All 16-bit words against the fixed mask | 64 matches, 62 outside the intended endpoints |
| Machine reversal | Apply XOR 8728 twice per word | 65,536 original values restored, including unsupported words |
| Five-Magic grid | Every Machine with 0000, 010B, 020B, 030B and FFFF | 327,680 comparisons, two exact image identities and 327,678 exclusions |
| Complete Magic sweeps | Every 16-bit Magic with each fixed Machine 014C and 8664 | One matching Magic per Machine |
| Single-bit changes | 32 changes to each individual key and 64 to the ordered pair | All 128 modifications rejected in their original roles |
| Field shape | Oversized, swapped, truncated, absent, malformed, duplicate and object-only records | First applicable reason, no mutation on rejection |
| Recovery | Mixed cohorts, stale proofs, interruption, restart, withdrawal and replay | No mixed result or implicit selection |

The grid already includes the two Machine sweeps for 010B and 020B. Do not sum overlapping populations as unique cases. Only five Magic values are swept across every Machine. The argument for excluding all other tuples is exact equality, without claiming exhaustive execution over 2³² pairs.

### Three worked negative controls

| Case | Trigger | Expected result |
| --- | --- | --- |
| Z04 | x86 Machine with PE32+ Magic | REJECT / PROFILE even though one field matches |
| N08 | 0044 and 876C, each with its respective Magic | Same XOR as the intended pair, REJECT / PROFILE |
| N18 | Missing right member and a conflicting binding | REJECT / CONFLICT precedes NEED_MEMBER |

## Native C++20 matrix

Use an approved offline Windows host, native MSVC C++20, extensions disabled, /O2, an approved SDK and tool inventory, CMake and CTest 3.30.0, and PowerShell 7.7.0 where required. The repository optimization policy controls qualification. Exclude unoptimized runs from release evidence. No new compiler, remote service, download, container or workflow is introduced.

| Configuration | Required evidence |
| --- | --- |
| TR.02 V01 AMD64 | Preserve the [18-file source lock](../BIOFIZZ/TRENDING_TR02_SOURCE_LOCK_V01.tsv). Run R05 through R10 serially on the declared source, with separate receipts. |
| AMD64 R11, R12, R13 | Run isolated control suites on their declared source revisions. Respect the original AMD64-only conditions. |
| P0 Win32 V03 | x86 shell, `-DTARGETTING_BITS=32`, `_M_IX86`, four-byte pointers, `/arch:IA32`, Machine 014C and Magic 010B. Run `BIOFIZZ_targetting_minima_simpla_v03_32`. |
| P1 AMD64 V03 | x64 shell, `-DTARGETTING_BITS=64`, `_M_X64`, eight-byte pointers, default x64 architecture settings, Machine 8664 and Magic 020B. Run `BIOFIZZ_targetting_minima_simpla_v03_64`. |
| Proposed BLEEDING adapters | Register separate tests for both architectures. Require actual discovery, runtime input, exact output, exit status and no skips. These registrations are future work. |
| PN comparison | Review two independently produced receipts for the same common cohort. Replay null behavior on both architectures. No third executable target. |

Use a clean, separate NMake directory per configuration and record effective `/W4 /WX /permissive- /Zc:__cplusplus /GS /utf-8 /constexpr:steps4000000` settings for V03. Run serially under the matching developer environment. Deliberately try a mismatched width and require configuration failure. A successful build with no discovered cases cannot count as test execution.

The [V03 CMake project](../../ci/biofizz_targetting_minima_simpla_v03/CMakeLists.txt) runs the original dual-width fixture. It cannot qualify an adapter it never invokes. Inspect object type, image headers, symbols, effective commands, imports, directives, helper calls, stack use, instructions and all observed processes. Independently verify pinned compiler, SDK, linker, runtime and dependency provenance. Build `swe_std_free_portable_core` separately. Apply the existing call and network-import gates within their actual scope. Never compare raw object bytes across ABIs.

## Frozen numerical witnesses

- Keep [R12](../../shared/BIOFIZZ_TARGETTING_TR04_R12.hpp) and [PRECISE R13](../../shared/BIOFIZZ_PRECISE_R13.hpp) unchanged. Compare source, generation, ticket, axis, unit, coordinate, positive denominator and signed numerators. Preserve staging before observation, one pending ticket, capacity 16, last valid ticket, replay rejection, explicit absence and cancellation. Local PASS cannot publish.
- With training values 10 and 20 at x = 1 and 2, predict 30 at x = 3 with tolerance 5. The exact observation 30 is BULLSEYE. Values 25, 32 and 35 are BULLHORN. Values 24 and 36 are MISS. At zero tolerance, only an exact value can be a HIT. Reconcile both subclasses to the R12 HIT count.
- Include prediction 5/2 with observation 2 and tolerance 1, residual −1/2. Check both signs of 4,000,000,000,000 in the residual numerator. Preserve all three retrospective CROWN reviews and distinguish them from prospective tests. Metadata results cannot classify a prediction or establish forecasting accuracy.
- Preserve ALONZ / WIDE64 before arithmetic, including shifts, offsets, sizes and scaling. Prove intermediate bounds. Reject invalid shifts, zero divisors and unsafe narrowing. Preserve exact transport without rounding. No LONGA conversion or Q62 behavior changes.

## Memory and recovery

One shared 4 GiB runtime limit covers all workers, stages, buffers, evidence and restart overlap. With 4,096-byte pages the aligned ceiling is 1,048,576 pages. Actual admission and address-space limits can be lower, especially on Win32. Logical capacity does not increase this budget.

Check `used <= cap` and `request <= cap - used` before adding charges. Derive page count from quotient plus a nonzero-remainder indicator, check multiplication and admit the rounded charge including overhead. Exercise the cap, cap plus one byte, rounding, overflow, failed allocation, concurrent reservations, stale leases, double release and overlap during restart. Measure actual peak consumption. Object sizes and stack reservations alone cannot verify admission.

Stop between input capture, first member, second member, verification, commit and readback. Observe from another reader at each boundary. It must see a complete prior generation, a complete committed successor or explicit absence. Never use an old result for a new request. Verify reservation cleanup, durable evidence, recovery on repeated invocation, and independent review after a failure. Allow withdrawal of the proposed adapter without modifying the original controls.

## Evidence and decision

Keep one receipt per attempt with lot, station, run ID, exact source and tree, source and tool digests, compiler and SDK versions, commands, case IDs, UTC start and finish, expected and actual results, logs, warnings, exit codes, resource observations, failures, reviewer independence, dissent and supersession history. Keep private paths and personal identifiers out of public summaries. Archive the protected original.

Before release require new evidence on the exact candidate for applicable source, tool, dependency, 0BSD, PENCE, CodeQL, memory, native, integration, consumer and accessibility gates. Verify BUILD_NINE, the AC hinge, distinct AD and CD witnesses, 48 inverse identities and 54 byte-corruption cases for an integrated release. Review any applicable calibration requirements independently. Each unresolved required result holds the affected decision. Release authority remains separate.

See [the review record](REVIEW.md) for the planning checks and their scope.

## Navigation

- [Repository home](../../README.md)
- [BLEEDING program index](README.md)
- [Previous chapter, PE64 project](PE64.md)
- [Next chapter, Source and review record](REVIEW.md)
