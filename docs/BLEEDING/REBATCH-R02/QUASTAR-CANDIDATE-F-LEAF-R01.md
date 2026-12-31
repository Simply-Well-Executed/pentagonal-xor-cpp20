<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# Candidate F isolated dependency-free leaf R01

PR #703, bleeding/universal-bleed-r01, entry HEAD 82777d3905f6ee0a36d590fe2fc199b28d343e1b. User requested F-only continuation and STD-free direction. Author LAB only, not a production replacement. [Integration R01](QUASTAR-CANDIDATE-F-INTEGRATION-R01.md) remains unchanged. Source authority: HEXIBITE R01 1a11eb893267611e7f96d01c474be5b13adcd362, COREAO R03 5cd34455f1b650f1de7e653b40d99d04acb4fdb7. New leaf [header](../../../shared/BIOFIZZ_CANDIDATE_F_LEAF_R01.hpp) blob 7dad8f5d9fd8008aa646e5f83ad8c087033dc5f2, [standalone fixture](../../../tests/BIOFIZZ_CANDIDATE_F_LEAF_R01_test.cpp) blob 372e9ebd0d2618a0a2c6ec5c8776826fc84eef5e. Source lexical inspection: zero include directives in leaf; exactly one relative include in fixture, pointing to leaf. No std::, standard headers, CRT/POSIX APIs, dynamic storage or external libraries explicitly used by these two new files. This is a source-only property, not actual compiler preprocessing, compiler helper, startup or import evidence.

## Bounded equivalence and limits
Route success iff from tag=1 and to tag=2 or 3; derived tag=4 or 5 respectively, numeric_defined=false. Both old and candidate reject all other underlying U64 pairs without writing represented output fields. Coefficients are exactly (1337,100), (1111,25), (4444,25) for tags 1,2,3; all other tags reject without writing. No rounding, new phase, additional route or inferred numeric coefficient. This is a fieldwise source-level argument on these two functions only, not equivalence of type identity, ABI, default-initialized state, all TONAR behavior, or actual executable. Distinct namespace and types are deliberate to avoid changing frozen source; no include replacement in production. A side-by-side differential fixture and native execution remain pending. The new isolated leaf has no dependency on the historical 147-header union discussed in QH-01; the old path and inherited discrepancies still exist. No measured speedup or claim that F is better than the standard library in general.

## Literal oracle census
Nine token values 0..6, 2^63, 2^64-1; three output seeds per function. Independent literal expected tables. Route 243 calls (6 admit, 237 reject); coefficient 27 calls (9 admit, 18 reject); total 270 calls per traversal, 15 successful, 255 rejected. Author-side enumeration of token/seed counts performed; C++ static assertions authored, not executed. Full represented fields checked for these small records, not padding. U64 indices bounded by 9, sum <=16, modulo 9 nonzero, shift 63 valid, counts <=243. All signed constants fit WIDE64. Runtime entry reads volatile starting index, optimizer may still fold; no emitted-call assertion.

## PENTAPI second visual set
Sampled four frames per clip at 10%,35%,60%,85% of frame count; extra near-end frame for clips 1,2,5. No audio transcription. SHA-256 verified on uploaded bytes; original media not copied into Git. Mathematical observations and author-proposed applications are separate.

| Upload | Observed topic and exact analytical witness | SHA-256 |
|---|---|---|
|1|Integer divided by fraction; 12/(3/8)=32, 20/(2/7)=70, 49/(7/5)=35, 15/(5/4)=12. Cancel only nonzero factors; reject zero divisor.|a03b93b08ae3c3ff65d0f7ccf592fc68a6282791b2ec69785df739a03febf9df|
|2|Four fraction operations; (2/5)/(3/4)=8/15, (3/8)*(7/2)=21/16, 1/7+5/3=38/21, 5/3-1/5=22/15. Preserve ordered source, exact signed numerator and positive denominator.|3dbfb5c00c4fa158235d78c93e83fc08281f4e33bda94eda18a3f57c3e6acd65|
|3|Rotational dynamics infographic; prospective exact model with constant moment of inertia I, angular momentum L=I*omega, energy E=I*omega^2/2. These are author-selected relations, not an exhaustive transcription or measured F phase.|1a1a0662db9ca14847c0c6467577063bf0c97182c0d1257804db0dd7810a24dc|
|4|x*sqrt(x)=64; real domain x>=0, square to x^3=4096, unique x=16, check 16*4=64. No general root solver adopted.|f189958222273495671a7c64a9dcdeaf5db1cd8ab8d0029f74b013ab31a76934|
|5|6^(x+4)=3^(x+4); divide positive powers to obtain 2^(x+4)=1, x=-4 for real x. Distinguish negative exponent from negative base; no physical phase implied.|8a42df85badf825703609be8c80a0f7313fc0007aeb8e56a5f3c8feda56001ef|

Proposed next F-only arithmetic packet: bounded exact rational operations with pre-cancellation and zero/overflow rejection, plus explicit domain proofs for inverse transforms. No generic adapter, new frozen protocol, or new arithmetic API yet. Actual coefficient example B/G=(4444*25)/(25*1111)=4 exactly. Do not conflate ratio with route identity. Rotational dynamics remains separately scoped until units and inputs are defined.

## Qualification
Full 0BSD notice in each new file, exact blob attribution reconciliation, independent PENCE pending. Native MSVC Win32/AMD64 /Od and /O2, compiler/linker hashes, actual include trace, defaultlibs, CRE/CRT/STD/POSIX, ISA, aggregate 4 GiB and 4096-byte page evidence, accessibility and independent review NOT_TESTED. Textual names and counts support manual review. No remote workflows added or manually dispatched; no merge or release authorized. No change to prior qualification denominators or production. RELEASE HOLD. Chosen, never assumed.
