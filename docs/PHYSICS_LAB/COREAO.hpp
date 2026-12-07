// SPDX-License-Identifier: 0BSD
#pragma once
namespace COOKBOOK_PHYSICS
{
    using LONGA = unsigned long long;
    inline constexpr unsigned FOUNDERS = 36;
    inline constexpr LONGA UNIVERSE = (1ULL << FOUNDERS) - 1ULL;
    struct COREAO { LONGA ancestry; bool valid; };
    constexpr COREAO founder(unsigned id) noexcept
    {
        return id < FOUNDERS ? COREAO{1ULL << id, true} : COREAO{0, false};
    }
    constexpr bool integrity(COREAO a) noexcept
    {
        return a.valid && a.ancestry != 0 && (a.ancestry & ~UNIVERSE) == 0;
    }
    constexpr COREAO bigbang(COREAO a, COREAO b) noexcept
    {
        if (!integrity(a) || !integrity(b) || (a.ancestry & b.ancestry))
            return {0, false};
        return {a.ancestry ^ b.ancestry, true};
    }
    constexpr unsigned ancestor_count(COREAO a) noexcept
    {
        if (!integrity(a)) return 0;
        unsigned n = 0;
        while (a.ancestry) { n += static_cast<unsigned>(a.ancestry & 1ULL); a.ancestry >>= 1; }
        return n;
    }
    // All entries use the same explicitly chosen integer energy unit.
    struct JEWELS { LONGA begin, input, end, output; };
    constexpr bool balanced(JEWELS e) noexcept
    {
        if (e.input > ~0ULL - e.begin || e.output > ~0ULL - e.end) return false;
        return e.begin + e.input == e.end + e.output;
    }
    enum class Witness : unsigned char { unknown, fail, pass };
    enum class Verdict : unsigned char { hold, suboptimal, mostoptimal };
    struct Qualification { Witness gates[9]; bool optimum_verified; };
    constexpr Verdict qualify(Qualification q) noexcept
    {
        for (unsigned i=0; i<9; ++i)
            if (q.gates[i] != Witness::pass) return Verdict::hold;
        return q.optimum_verified ? Verdict::mostoptimal : Verdict::suboptimal;
    }
    static_assert(UNIVERSE == 68719476735ULL);
    static_assert(ancestor_count(bigbang(founder(0), founder(35))) == 2);
    static_assert(!bigbang(founder(0), founder(0)).valid);
    static_assert(!bigbang(founder(36), founder(0)).valid);
    static_assert(!bigbang(bigbang(founder(0), founder(1)), founder(1)).valid);
    static_assert(balanced({0,100,60,40}));
    static_assert(!balanced({0,100,61,40}));
    static_assert(!balanced({~0ULL,1,0,0}));
}
// Standalone proposed header; native compiler/build integration pending.
