# G413 BOOLEANSTAR SHA256 qualification

SPDX-License-Identifier: 0BSD

Status: CANDIDATE_COMMITTED; NATIVE_EXECUTION_PENDING; RELEASE=HOLD.

Reference baseline f984b5781594af36b5cad3df3cd79dd5f0a4efb1; reference include/JSTAR_Independent_SHA256.hpp blob f3b4dd23e4c9752bcfe84523b9fa1b52383663be. Candidate commit 58f580edaba44b594926b9d5b9a9d74403781c3b; regression aae8f1fd6f746d4bd4f4ea923939ce34b5ee4110; qualification 95736df0b4a92a6f28e7fc38c6bd412417cb819b.

CH=z XOR (x AND (y XOR z)); MAJ=(x AND y) OR (z AND (x OR y)). Both are lane-local and equivalent to the reference expressions on every one-bit triple, hence on every unsigned 32-bit word triple. The eight-case compile-time assertion is authored, not observed compiled.

Circular invariant: immediately before generating W[t] for t>=16, slots hold W[t-16] through W[t-1], indexed modulo 16. Read all four recurrence operands before overwriting slot t modulo 16. Induction preserves the standard recurrence. Native unsigned addition is modulo 2^32. Shared immutable constants, rotation helper and digest representation are deliberate; this is differential implementation testing, not two fully independent algorithms. Reference compression remains unchanged.

Schedule storage 64 x 4 -> 16 x 4 = 256 -> 64 bytes, reduction 192 bytes (75%). No claim about measured stack, machine instruction count or speed. Source-level STD/CNG dependencies absent from candidate core; compiler runtime imports unmeasured.

Four fixed golden messages (empty, abc, 56-byte standard message, million a), 14 padding-boundary comparisons and 1806 binary streaming partition comparisons (258 lengths x 7 strides) plus invalid input and lifecycle checks. Tests are authored and registered, no native execution observed. Production JSTAR selection remains unchanged. No custom SHA(N) or reversible encryption claim: SHA256 remains standard one-way digest. No historical source writes or manual workflow triggers.
