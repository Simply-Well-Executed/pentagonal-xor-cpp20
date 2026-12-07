// SPDX-License-Identifier: 0BSD
#pragma once

namespace PENTALONGA
{
    using U64 = unsigned long long;
    inline constexpr U64 BASE = 5ULL;
    inline constexpr U64 MAX = ~0ULL;
    static_assert(MAX == 18446744073709551615ULL);

    struct EXACT { U64 WHOLE; U64 RESIDUAL; };

    constexpr EXACT DECOMPOSE(U64 value) noexcept
    {
        return {value / BASE, value % BASE};
    }

    constexpr bool VALID(EXACT value) noexcept
    {
        return value.RESIDUAL < BASE
            && value.WHOLE <= (MAX - value.RESIDUAL) / BASE;
    }

    constexpr bool RECONSTRUCT(EXACT value, U64& output) noexcept
    {
        if (!VALID(value)) return false;
        output = value.WHOLE * BASE + value.RESIDUAL;
        return true;
    }

    // Capacity only; invalid input leaves output unchanged.
    constexpr bool AIRGAP(EXACT value, U64& output) noexcept
    {
        if (!VALID(value)) return false;
        output = (BASE - value.RESIDUAL) % BASE;
        return true;
    }

    constexpr bool CLOSED(EXACT value) noexcept
    {
        return VALID(value) && value.RESIDUAL == 0ULL;
    }

    consteval bool WITNESS(U64 input)
    {
        U64 output = 0ULL;
        return RECONSTRUCT(DECOMPOSE(input), output) && output == input;
    }

    static_assert(WITNESS(0ULL));
    static_assert(WITNESS(1ULL));
    static_assert(WITNESS(2ULL));
    static_assert(WITNESS(3ULL));
    static_assert(WITNESS(4ULL));
    static_assert(WITNESS(5ULL));
    static_assert(WITNESS(9ULL));
    static_assert(WITNESS(25ULL));
    static_assert(WITNESS(MAX));

    static_assert(!VALID({0ULL, 5ULL}));
    static_assert(!VALID({MAX, 0ULL}));
    static_assert(!VALID({MAX / BASE, 1ULL}));
    static_assert(CLOSED(DECOMPOSE(5ULL)));
    static_assert(!CLOSED(DECOMPOSE(4ULL)));

    consteval bool CAPACITY_WITNESS()
    {
        for (U64 r = 0; r < BASE; ++r)
        {
            U64 gap = MAX;
            if (!AIRGAP({0ULL, r}, gap)) return false;
            if (gap != (r == 0ULL ? 0ULL : BASE - r)) return false;
        }
        U64 unchanged = 42ULL;
        return !RECONSTRUCT({0ULL, 5ULL}, unchanged)
            && unchanged == 42ULL
            && !AIRGAP({0ULL, 5ULL}, unchanged)
            && unchanged == 42ULL;
    }
    static_assert(CAPACITY_WITNESS());
}
