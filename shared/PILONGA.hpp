// SPDX-License-Identifier: 0BSD
#pragma once
#include "PIHAODA.hpp"

// PILONGA C++20
//
// Width-qualified projections of the canonical PIHAODA Q62 source.
// N is the storage width of the source word, not "N exact bits of irrational
// Pi". Widths 1..64 are enumerated with explicit retained/lost evidence.
namespace swe::pilonga {

using u64=unsigned long long;
inline constexpr u64 SOURCE=pihaoda::SOURCE_Q62;

[[nodiscard]] constexpr unsigned BIT_LENGTH(u64 x) noexcept {
    unsigned n=0u;
    while(x){++n;x>>=1u;}
    return n;
}
inline constexpr unsigned SOURCE_BITS=BIT_LENGTH(SOURCE);

template<unsigned N>
struct WIDTH final {
    static_assert(N>=1u&&N<=64u);
    static constexpr u64 mask=N==64u?~0ULL:((1ULL<<N)-1ULL);
    static constexpr u64 retained=SOURCE&mask;
    static constexpr u64 lost=SOURCE&~mask;
    static constexpr bool lossless=(lost==0ULL);
    static constexpr bool roundtrip=(retained==SOURCE);
    static constexpr unsigned bits=N;
};

struct WITNESS final {
    unsigned bits;
    u64 retained;
    u64 lost;
    bool lossless;
    bool roundtrip;
};

[[nodiscard]] constexpr WITNESS AT(unsigned n) noexcept {
    if(n<1u||n>64u)return {};
    const u64 mask=n==64u?~0ULL:((1ULL<<n)-1ULL);
    const u64 retained=SOURCE&mask;
    const u64 lost=SOURCE&~mask;
    return {n,retained,lost,lost==0ULL,retained==SOURCE};
}

[[nodiscard]] constexpr unsigned FIRST_LOSSLESS_WIDTH() noexcept {
    for(unsigned n=1u;n<=64u;++n)
        if(AT(n).lossless)return n;
    return 0u;
}

[[nodiscard]] constexpr bool LADDER() noexcept {
    for(unsigned n=1u;n<=64u;++n) {
        const auto w=AT(n);
        if(w.bits!=n)return false;
        if((w.retained|w.lost)!=SOURCE)return false;
        if((w.retained&w.lost)!=0ULL)return false;
        if(w.lossless!=w.roundtrip)return false;
        if(n<FIRST_LOSSLESS_WIDTH()&&w.lossless)return false;
        if(n>=FIRST_LOSSLESS_WIDTH()&&!w.lossless)return false;
    }
    return true;
}

inline constexpr unsigned MINIMUM_LOSSLESS_WIDTH=FIRST_LOSSLESS_WIDTH();

static_assert(sizeof(u64)==8u);
static_assert(SOURCE_BITS<=64u);
static_assert(MINIMUM_LOSSLESS_WIDTH==SOURCE_BITS);
static_assert(WIDTH<64u>::lossless);
static_assert(WIDTH<64u>::roundtrip);
static_assert(LADDER());

// PIHAODA's exact head/tail + one-time rounding remains the numerical policy.
// PILONGA only qualifies storage widths for its canonical Q62 source word.
inline constexpr bool ENUMERATES_N_BIT_WIDTHS_1_TO_64=true;
inline constexpr bool LOSS_IS_REPORTED_NOT_HIDDEN=true;
inline constexpr bool WIDTH_FAILURE_BECOMES_POLICY=false;
inline constexpr bool N_BITS_MAKES_IRRATIONAL_PI_EXACT=false;
inline constexpr bool PIHAODA_REMAINS_NUMERICAL_AUTHORITY=true;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace swe::pilonga
