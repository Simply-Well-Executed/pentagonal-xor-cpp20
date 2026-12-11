# Native Euler number: Q64 conversion

Status: EXPLORATORY / HOLD. Current protocol EULER-Q64-v5. The following v4 section is historical, retained for provenance. SPDX-License-Identifier: 0BSD.

## Current v5: LOT 05 MSVC compatibility

Exact cancellation of 2^19 gives multiplier 762939453125 and denominator 2^45 = 35184372088832. The seed remains 12535862302449814170. The bounded binary-prefix quotient/remainder recurrence checks quotient capacity before doubling or adding and restricts denominators to 2^62, so the temporary 2*r + a%d fits in 64 bits. It neither constructs a wide product nor decomposes operands into limbs. The original denominator is recovered conceptually by restoring the cancellation factor; original remainder = reduced remainder * 524288. Quotient 271828182845904523, reduced remainder 18335729194114, original remainder 9613202787723640832, rounded result 271828182845904524. Historical v4 ties-to-even is retained explicitly; no broader rounding policy change is authorized here. The old wide-product variables have no discovered external source consumers; the scalar rounding API and e_scaled18 remain. Existing TRIFORCE Q62 truncated witnesses are separate and unchanged. No new compiler, intrinsic, runtime library or standard header. Mathematical recurrence independently checked against exact integer arithmetic over 32768 small cases with zero mismatches; native MSVC and CTest remain pending. Source commit d76c573b6cd575dc2043da6391bf586f440dcd52; regression commit 9a4252bcd6a5e765b134c3a806c226370a459f15. Release HOLD.

## Historical v4 authority and correction

Authoritative Pi comment (original, unchanged): https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/pull/3#issuecomment-6902016891

The original author character is U+213C (ℼ), not U+03C0 (π).
PR #3 uses a 64-bit integer seed multiplied in a 128-bit intermediate, then shifted right by **62**. The earlier Euler draft copied that Q62 shift, but the operator has now requested a **64-bit fractional scale**.

A number greater than one (e = 2.718...) cannot be encoded directly as an unsigned 64-bit Q64 fraction. Therefore encode **e/4** as a Q64 fraction and multiply by **4 * 10^17** and divide by 2^64 using **round-to-nearest, ties-to-even**:

```cpp
const __uint128_t numerator =
    (__uint128_t)12535862302449814170ULL * 400000000000000000ULL;
const __uint128_t denominator = (__uint128_t)1 << 64;
const unsigned long long result =
    swe::euler_native::round_nearest_even(numerator, denominator);
// Output: 271828182845904524
```

Explicit decimal placement: 2.71828182845904524 (18 significant digits, rounded nearest ties-even). The prior truncated value 271828182845904523 and its nonzero remainder remain in source assertions as labeled provenance.

The Q62 and Q64 rescalings retain the same rational value when the numerator and denominator are both scaled exactly; the old truncated integer must not be reused as the rounded v4 result. That mathematical equivalence does not erase the correction: **the active Euler implementation divides by exactly 2^64**, and the deprecated Q62 implementation is retained only in Git history.

## Source and validation

- `shared/euler_native.hpp` implements only the native 128-bit multiply/divide/remainder path with compile-time exact quotient, remainder, rounded-value and ties-even assertions.
- `tests/euler_native_test.cpp` checks the rounded output and ties-even boundaries in CTest.
- The seed 12535862302449814170 was independently checked using the Euler factorial series; it is an encoded rational approximation, not an infinitely precise e.
- No 32-bit limb decomposition, no 64-bit-limb fallback, no POSIX, Python, Node, network fetch, standard-library header, or runtime library is introduced in this implementation.
- `__uint128_t` is a compiler extension rather than ISO C++20. The header intentionally rejects unsupported compilers, including MSVC, instead of silently changing algorithms. The repository's multi-platform validation therefore remains on HOLD.
- This constant conversion does not itself fix IEEE binary64 underflow/overflow, division by zero, negative-base Euler roots, or sign loss in inverse-square-SELF.

## History and release

Prior factorial-series integer-interval work and Q62 draft remain recoverable from Git history, not asserted as the current Euler algorithm. PR #17's 16-digit floating display policy remains separate. The old Pi comment remains authoritative for its own expression and unchanged. EULER-Q64-v3 truncated behavior remains in immutable Git history and is not overwritten as a historical claim. This v4 change does not resolve the existing MSVC compiler incompatibility or other PR-PARITY failures.

Current repository-wide GNU/POSIX and optimization-policy conflicts are unrelated release blockers. Do not merge/publish until requested compatibility and validation decisions are explicitly reviewed.

Chosen, never assumed.
