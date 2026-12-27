<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# TARGETTING / PRECISE dual-width compatibility V01

RELEASE HOLD. User requests 32-bit and 64-bit compatibility validation. Baseline b626e1e109b8cfa1584d87dcf9bbd504c88951e8; PR #458. Scope: native Windows MSVC x86 (32-bit executable) and AMD64 (64-bit executable), not ARM, not a 32-bit arithmetic downgrade. Existing AMD64-only R12/R13 suites, TR02 lock and global release gates remain unchanged. Additive isolated qualification candidate only.

Source inspection: nine transitive headers, no architecture-specific preprocessor guard, pointer-to-integer conversion, raw ABI serialization, platform library include or pointer-width-derived numerical arithmetic in this closure. Native MSVC int/unsigned/long are 32-bit on both architectures; long long/unsigned long long are 64-bit. R12 plan/score/audit and R13 classify use signed 64-bit exact intermediate numerators, positive denominators, and unchanged signed residuals. R12 bounded coordinate/input magnitude 1000000, differences <=2000000, conservative prediction numerator <=6000000000000, tolerance product <=2000000000000, residual and interval magnitudes <=8000000000000; safe signed 64-bit. Ticket identity remains unsigned 64-bit with quota <=16 and prechecked endpoint. Legacy narrow arithmetic retained in bounded rank/FOIL/slot/index operations; e.g. base-nine address <=387420488, decimal carry <=89, squared norm <=285, fold witnesses magnitude <=18. No blanket WIDE64 legacy compliance claim. Storage layout, padding, ABI, compiler-generated helper calls and stack usage may differ; do not exchange raw struct bytes or claim CRT-free binary equivalence. x86 address space may be less than 4 GiB; 4 GiB aggregate cap is an upper limit not a per-process allocation promise. Actual admission remains pending.

Separate author-side numerical oracle: 36015 endpoint-grid configurations using exact BigInt and alternate extrapolation, zero disagreements, 28008 cases exceeding signed 32-bit magnitude in prediction or residual; observed max |prediction numerator| 3999999000000, |residual numerator| 4000000000000. These are arithmetic checks, not two native runs. New same-source fixture asserts architecture macros, pointer/integer widths and bounded object sizes, exercises +/-4000000000000 residuals, fractional -1/2, invalid requests, inclusive boundaries, ticket UINT64_MAX, replay, absent/cancelled and all three CROWN reviews. x86 and AMD64 separate CMake configurations require explicit TARGETTING_BITS, native MSVC and CMake 3.30.0. Both use same source and flags. On independently approved offline host, in matching developer shell for each architecture:

```powershell
cmake -S ci/biofizz_targetting_dual_width_v01 -B <fresh-x86-build> -G "NMake Makefiles" -DTARGETTING_BITS=32
cmake --build <fresh-x86-build> --parallel 1
ctest --test-dir <fresh-x86-build> --output-on-failure
```

Repeat in AMD64 shell with separate fresh build directory and TARGETTING_BITS=64. Angle-bracket placeholders are not literal PowerShell commands. Verify approved tool/SDK hashes and aggregate admission before execution. Collect distinct compiler/link/CTest receipts, COFF/PE machine type 0x014c and 0x8664 respectively, imports/undefined symbols/compiler helper and stack evidence, reconcile identical mathematical results fieldwise (not raw object bytes), independent review. No actual native tool invocation, no CodeQL rescan or release promotion. x86 candidate is not a blanket override of existing AMD64 qualification policy.

Pinned transitive source identities:
- shared/BIOFIZZ_SOLDAT_XXFOLD_R05.hpp : 92162f06b2739fc25d097e8f8411359362148fc3
- shared/BIOFIZZ_SOLDAT_EGYPTIAN_HAIRCUT_R06.hpp : 6ff41cd67304e280ee4c9a80066f4824c358bb89
- shared/BIOFIZZ_SOLDAT_CROWN_USAFACTS_R07.hpp : 60c34557302aed4023f3302cf0f078ce2f41c49b
- shared/BIOFIZZ_SOLDAT_TRENDING_R08.hpp : 8b746396cfdc9eef0594beff62cd2274a52b0a31
- shared/BIOFIZZ_SOLDAT_XXX_R09.hpp : 4021818e9a09498659f71ee914d60888f670f6a6
- shared/BIOFIZZ_TRENDING_XX_R10.hpp : 2697e471f8a1a54cda13cd5c57d3c1a57a737e85
- shared/BIOFIZZ_TRENDING_TR03_R11.hpp : b5e60eae7e79cfa69e11300dab0d848ef0c5b5c5
- shared/BIOFIZZ_TARGETTING_TR04_R12.hpp : 99bdf195ed857c6314acea2eaaa3701240e1bc55
- shared/BIOFIZZ_PRECISE_R13.hpp : cd6127257cbb4dfec5d173a76ed35122adcec2f9

Analytical source compatibility: candidate supported by inspection and arithmetic. Native x86: NOT_TESTED. Native AMD64: NOT_TESTED. No new workflow, no previous source or lot mutation. PENCE and release HOLD.
