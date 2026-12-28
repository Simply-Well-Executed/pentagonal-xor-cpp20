<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# BM02-01 recurrence qualification candidate R01

Entry PR703 HEAD 5888a150a4f66206ec46798d8930b712904f7124; tree 0ba5ca5d4a34984c18c20b02cf26f33791d4cb4a. Selected BM02-01 because [MATH-LAB](MATH-LAB.md) permits separate exploratory work while BR02-01/I and BR02-02/I await independent review. Prior math source and register frozen. No independent reviewer submitted at entry. Scope: exact rational sequence and bounded native candidate; not a physical recurrence, PE selector, durable journal, optimizer, or release authorization. Original proof in MATH-LAB remains authoritative. [Header](../../../shared/BIOFIZZ_BM02_01_RECURRENCE_R01.hpp), [fixture](../../../tests/BIOFIZZ_BM02_01_RECURRENCE_R01_test.cpp). No dependencies, new workflow or target registration.

## X1 ASSERT: exact domain and proof

Let b[n]=n!a[n]. b[1]=-2,b[2]=8 and b[n+2]=-4b[n+1]-3b[n]. Characteristic roots -1 and -3 yield b[n]=(-3)^n-(-1)^n. For all n>=3, 4/(n+2)+3/((n+1)(n+2)) <=19/20. Verify a[1]=-2,a[2]=4,a[3]=-13/3,a[4]=10/3. The two-step magnitude induction proves |a[n]|<=13/3 for all positive integers, with equality only at n=3. This proof does not extend machine representability.

Candidate domain 1<=n<=20, signed 64-bit ALONZ/WIDE64. Preserve the unreduced numerator b[n] and denominator n! (source witness); no rounding, no denominator normalization, no unbounded recursion or allocation. At n=20, b=3486784400, 20!=2432902008176640000. 21!=51090942171709440000 exceeds signed AND unsigned 64-bit; this raw-denominator protocol rejects n>=21 even if a reduced fraction could fit. Changing encoding requires a new revision. Guard factorial multiplication with MAX_W/i, guard recurrence input magnitude before each operation and next magnitude before accepting. 7*3486784400=24407490800 fits signed 64-bit. Negative MIN_W never negated. Compare 3*|b| to 13*d by quotient/remainder of the left by 13: q<d is below; q=d and r=0 is equal; otherwise out of bound. This avoids 13*20!=31627726106296320000, which overflows both signed and unsigned 64-bit. Counterpoint: exact representation for 20 terms is not proof of convergence or physical persistence, nor is candidate_only approval. Caller-provided records are not authenticated.

## X2 CHALLENGE: two derivations and hostile witnesses

The header computes numerator by forward recurrence; its alternate verifier uses the power identity and exact factorial, with a shared bound helper. The verifier rejects arbitrary supplied fields by equality, without arithmetic on them. Shared helper and same authorship preclude independent oracle status. Literal author reference table in fixture derives from exact powers; 20 good rows and nine separate mutations per row (index, numerator, denominator, bound relation, signed minimum/maximum numerator, maximum/zero denominator, unknown relation). Six out-of-domain indices (signed min, -1, 0, 21, 22, signed max) preserve output sentinel and fail verification. Six direct bound controls and one release-flag conjunction are authored, not executed. Fixed source checks may constant-fold. Runtime CLI accepts a two-digit index, e.g. 01, 03, 20, 21, 99; no args runs the full suite, 10 wrong count, 11 invalid transport, 1 mismatch. Runtime input is a test transport only. Use independently prepared post-build challenges; candidate never launches processes or reads files.

## X3 RECONCILE: actual author-model execution

Executed exact BigInt orchestration model: 20/20 recurrence/closed-form rows matched; equality at n=3 only; 180/180 named witness mutations rejected; 6/6 domain rejects; exact factorial and cross-product overflow boundaries confirmed. Counts refer to model, not native C++ execution; prior 12-term checks overlap and must not be summed as distinct. No code compiled. Actual MSVC x86/AMD64 /O2, effective commands, exact pins, hashes, independent oracle, memory admission and receipts still required. No claimed performance, measured memory or PENCE. The fixture has constant data and small bounded local records; actual peak and whole-process aggregate 4GiB/4096-byte admission are unmeasured. No compiler substitution, outside library, STD/POSIX, network or runtime dependency. No optimization claim; CLEAN_FOLD before NEAT_FOLD remains policy. Plain text and reason codes; actual assistive review pending.

Disposition: BM02-01 author candidate delivered for review; independent acceptance HOLD, native NOT_TESTED, release HOLD. No changes to 18 core lots, 36 gates, 57 edges, 64 vectors or SDC 15/28; no original receipt mutation. User authorized next admissible work, not independent approval.
