// SPDX-License-Identifier: 0BSD
#include "../shared/THIRD.hpp"

namespace {
using namespace swe::proportion;
constexpr bool EQ(RATIONAL a, U64 w, U64 r, U64 d) noexcept {
    return a.whole == w && a.remainder == r && a.denominator == d;
}
constexpr U64 LIMIT = ~U64{0};
static_assert(EQ(THIRD(0),0,0,3));
static_assert(EQ(THIRD(1),0,1,3));
static_assert(EQ(THIRD(2),0,2,3));
static_assert(EQ(THIRD(3),1,0,3));
static_assert(EQ(THIRD(100),33,1,3));
static_assert(EQ(THIRD(LIMIT),6148914691236517205ULL,0,3));
static_assert(EQ(THIRD(LIMIT-1),6148914691236517204ULL,2,3));
static_assert(EQ(PROPORTION<6,6>(LIMIT),LIMIT,0,6));
static_assert(EQ(PROPORTION<5,6>(LIMIT),15372286728091293012ULL,3,6));
static_assert(EQ(PROPORTION<4,6>(LIMIT),12297829382473034410ULL,0,6));
static_assert(EQ(PROPORTION<0,6>(LIMIT),0,0,6));

constexpr auto G = CHIBI(100);
static_assert(EQ(G.top,0,0,6));
static_assert(EQ(G.chin,50,0,6));
static_assert(EQ(G.waist,66,4,6));
static_assert(EQ(G.lower,83,2,6));
static_assert(EQ(G.feet,100,0,6));
static_assert(EQ(G.body_segment,16,4,6));

template<unsigned K, unsigned D>
constexpr bool CHECK_SMALL() noexcept {
    for (U64 n=0; n<1024; ++n) {
        const auto v=PROPORTION<K,D>(n);
        // Independent small-domain oracle; multiplication bounded here.
        if (v.whole != n*K/D || v.remainder != n*K%D ||
            v.denominator != D || v.remainder >= D) return false;
    }
    return true;
}
static_assert(CHECK_SMALL<0,3>() && CHECK_SMALL<1,3>() &&
              CHECK_SMALL<2,3>() && CHECK_SMALL<3,3>());
static_assert(CHECK_SMALL<0,6>() && CHECK_SMALL<1,6>() &&
              CHECK_SMALL<2,6>() && CHECK_SMALL<3,6>());
static_assert(CHECK_SMALL<4,6>() && CHECK_SMALL<5,6>() &&
              CHECK_SMALL<6,6>());
}

int main() { return 0; }
