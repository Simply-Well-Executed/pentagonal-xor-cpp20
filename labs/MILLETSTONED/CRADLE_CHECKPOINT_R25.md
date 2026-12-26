<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# CRADLE R25: unified COREAO / localized loss / O-limit
SPDX-License-Identifier: 0BSD
RELEASE HOLD. Initial verified PR454 HEAD 298c4e50fc7ceacb36db26f33fc24b204e213438; branch milletstoned/application-r01, open draft unmerged. Parent PR metadata 2026-12-24T10:11:23+00:00 UTC ZULU, not execution time.

User correction: keep COREAO together; no inner/outer decision split; addition and division only in this proposed bounded operation path; more than 512 divisions or 4096 additions is outside the allowed problem envelope; tolerate loss of two items localized to one or two VISTAs; greater than two failed VISTAs fails. Standard matrix multiplication remains a valid mathematical operation, and Big-O is asymptotic complexity notation, not a universal impossibility threshold. O_LIMIT is a project-local budget stop, not a proof of mathematical impossibility or wall-clock termination.

Additive COREAO_R25 uses a single flat 25-witness record, common ZED context and retained REASONABLE. Canonical order VISTA23,32,56,64,89, each with FASTPI,LONGPI,THAGHTCHER,CALCI,CALCU. R22/R23 remain historical source adapters, no nested parity verdict used. Affected VISTA mask counts distinct groups with FAIL or UNKNOWN, separate failed-VISTA mask counts confirmed FAIL. UNKNOWN remains unknown, not false evidence. COMPLETE: all 25 PASS; DEGRADED: one/two unavailable witnesses in at most two VISTAs; LOCALITY_FAIL: more than two affected VISTAs (operational policy stop even if some unavailable, not a claim of observed failure); HOLD: more than two unavailable witnesses within one/two VISTAs, unresolved rule. User's wording interpreted conservatively as two individual losses; no erasure recovery, redundancy, verified truth or acceptance claimed. Full parity diagnostic only if all states known, never the decision. Malformed source rejects transactionally.

Budget counts attempted admitted logical operations including invalid division/capacity failures, not internal limb steps. 512 divisions and 4096 additions inclusive; next attempt beyond either latches O_LIMIT for the budget object and blocks both operation types. No silent retry; new object is a new budget session, not authenticated persistent execution authority. Executor uses checked unsigned wide natural addition and quotient/remainder division from existing INFINITI_RATIONAL; no matrix product; division remainder retained, no signed/rational general evaluator or full historical pipeline integration. Internal comparisons, shifts, subtraction, counters are not counted as user logical additions/divisions. No claim of global bound on prior R24 joins or other code. O_LIMIT takes precedence in report while loss counts remain. Aggregate 4 GiB and native runtime qualification not proven.

| Artifact | Commit | Readback blob |
|---|---|---|
| shared/DONBASS_COREAO_R25.hpp | d50758971c5633185a94cc14846992305e68adf8 | 7725d5d6901e639335d6fa02f338bce7a3551436 |
| CRADLE_COREAO_R25.cpp | 461ee07208d885db83d1cc3bba8534dc4d3591d9 | ea240ab00288c7e4f2edc9a9195df4bf720aed23 |
| CMake append | 1e03392f6c2900c4c9a84773bfb0c9f38042d4be | eef5e9ad5bc5aadc09a4e7ab622b6a0e2eb98fec |

Authored 50 single-loss and 1200 two-loss patterns with FAIL/UNKNOWN combinations, third affected VISTA stop, three losses in one VISTA HOLD, odd parity with losses, malformed evidence, exact operation boundary and next-operation latch, divide by zero and capacity rejection. Native MSVC/CTest NOT_TESTED. Source readback verified. Run milletstoned_cradle_coreao_r25 and prior fixtures on approved offline native MSVC C++20 with pinned CMake/CTest 3.30.0. Preserve all R01–R24, GOLDENLOCK 68%, HAZARD, HAODA, PR453, LOT41–44, HYPERNION denominator and CRADLE 0/6 accepted. PENCE and independent review pending. No alternate compiler/workflow. RELEASE HOLD.
