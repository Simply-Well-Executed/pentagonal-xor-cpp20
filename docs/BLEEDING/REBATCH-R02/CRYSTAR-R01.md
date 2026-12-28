<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# CRYSTAR R01 | SOUNDSTAR through BIVOXUM to HYPERNION

Entry PR703 HEAD ef427b6e04eab9dcac618aaaa3338fcb79c49668, tree 8d01db3be4d8c723d89f437729e699788af63921; 0 GitHub review submissions. User assigns p and q to SOUNDSTAR and names the whole HYPERNION extension CRYSTAR. Additive BM02-02 LAB bridge, not production crypto or release approval. PR454 and successor PR458 now closed/merged; no writes to either or main. [Header](../../../shared/BIOFIZZ_CRYSTAR_R01.hpp), [fixture](../../../tests/BIOFIZZ_CRYSTAR_R01_test.cpp).

## Five-stage scope

1. SOUNDSTAR: reuse actual BooleanSTAR ready gate, five typed faces 110,220,440,880 Hz and 1000 ohm. External synthetic prime descriptors, distinct source and coordinate IDs, remain separate from the five faces and existing SAVON P/Q. No derivation of primes from frequencies, PCM, resistance or predictable time. No entropy claim. Preserve profile and observation mask.
2. MINESWEEPER / DUPLO / DUPLEX: consume externally retained clean source and jointly disturbed witness through existing BIVOXUM integration, reject wrong pair; preserve all 41 equation residuals and both ordered routes. RSA arithmetic is a separate mathematical witness, not a correction of the matrix.
3. BIVOXUM: retain 64 active address slots, ROOT/PARENT, original expanded 0..31 PRIVATE and 32..63 PUBLIC labels. The complement is reversible; no confidentiality or actual public-key mapping. Distinct namespaces for address, prime, witness and role. Preserve all 34 historical contrasts.
4. RSA / SALT: bounded toy primes in odd range [3,251], distinct, n=pq, lambda=lcm(p-1,q-1), 1<e<lambda and gcd=1, modular extended Euclid and modular exponentiation. Public synthetic salt_tag retained verbatim only; no hash, random generator, KDF, OAEP, PSS, session secret, signature or actual encryption service. The report intentionally exposes all toy parameters; NEVER use for secrets. MD5 historical only. This is not an implementation of production RSA or a standard salt construction.
5. HYPERNION: bind external generation and five ordered stations with six existing witness records each. Preserve supplied state including UNKNOWN/FAIL; report existing ready predicate separately, never manufacture PASS, call compose, or alter HYPERNION's p/q review semantics. HYPERNION MIDI samples remain a separate established domain; this bridge does not render MIDI or audio. No automatic journal write or new SILVERTHREAD transport; UNBLOCKEDNCHANGE custody integration pending separately authorized design.

Source pins at entry: shared/BIOFIZZ_FLEC_R09_SOUNDSTAR.hpp 38112f5148b6f67a7199da12b3f157a24ca7fbde; shared/PRINTEXAS_HYPERNION.hpp 105fc59867e606600441852d497ffbe1c04616d6; shared/BIOFIZZ_BM02_02_BIVOXUM_R01.hpp c6ed6b993cd41bd774145fe0f4977953f4c53912. Historical [SOUNDSTAR](../../BIOFIZZ/FLEC_R09_SOUNDSTAR.md), [BIVOXUM](BM02-02-BIVOXUM-R01.md), [HYPERNION charter](../../printtexas/HYPERNION_SILVERTHREAD_EXECUTION_CHARTER_V03.md). Existing historical 81 planning IDs and separate acceptance denominators unchanged; no inferred acceptance from merged PRs.

## Exact arithmetic and controls

n<=63001, lambda<=62500. Modular coefficient and square products <4,000,000,000, signed 64-bit safe. All divisors positive at use; Euclid stops on zero remainder. Validate tuple before exponentiation, reject messages outside [0,n), retain caller outputs on rejection (distinct output references required). No floating point, no rounding, no dynamic allocation or new build targets. Actual peak memory not measured. For p=61,q=53,e=17: n=3233, lambda=780, d=413; 65 maps to 2790 and back to 65. All parameters deliberately tiny and public.

Same-author BigInt model executed with independent brute-force inverse and modular exponentiation: 2756 ordered distinct prime pairs at e=17; 2432 admitted, 324 rejected; 14592 six-message roundtrips, plus all 3,233 residues for 61/53 (including zero and noncoprime residues). Counts overlap and are not independent native cases. Native fixture authored mirror arithmetic, wrong/composite/repeated primes, invalid tuple and message, SOUNDSTAR missing face, identity/coordinate mismatch, invalid disturbance, stale HYPERNION generation and UNKNOWN preservation. C++ NOT_TESTED. No independent PENCE, cryptographic assurance, authenticated source, performance or hardware claim. Native MSVC x86/AMD64 exact pins, 4GiB aggregate/4096-byte pages, independent oracle and accessibility remain pending. No changes to frozen modules, 36 core gates/57 edges, SDC or HYPERNION charter. RELEASE HOLD.
