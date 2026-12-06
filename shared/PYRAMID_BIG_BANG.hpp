// SPDX-License-Identifier: 0BSD
#pragma once
#include "TIME.hpp"

// PYRAMID_BIG_BANG C++20
// Three-level deterministic state pyramid observed first for 999 laps, then
// 9,999 laps. The resulting tick windows are handed to TIME as observations.
namespace PYRAMID_BIG_BANG {

struct STATE {
    unsigned apex;
    unsigned middle_left;
    unsigned middle_right;
    unsigned base_left;
    unsigned base_middle;
    unsigned base_right;
};

constexpr bool SAME(const STATE& a,const STATE& b) noexcept {
    return a.apex==b.apex&&a.middle_left==b.middle_left&&
           a.middle_right==b.middle_right&&a.base_left==b.base_left&&
           a.base_middle==b.base_middle&&a.base_right==b.base_right;
}

// One reversible jig: mirror the pyramid. Two applications restore SOURCE.
constexpr STATE JIG(STATE x) noexcept {
    const auto m=x.middle_left;x.middle_left=x.middle_right;x.middle_right=m;
    const auto b=x.base_left;x.base_left=x.base_right;x.base_right=b;
    return x;
}
constexpr STATE PIPI(STATE x) noexcept { return JIG(JIG(x)); }

struct REPORT {
    unsigned test_completed;
    unsigned valid_completed;
    bool restored;
    SWE::TIME::WINDOW test_time;
    SWE::TIME::WINDOW valid_time;
};

constexpr REPORT WATCH(STATE source) noexcept {
    unsigned test=0u;
    STATE x=source;
    for(;test<999u;++test) {
        x=PIPI(x);
        if(!SAME(x,source))break;
    }
    if(test!=999u)
        return {test,0u,false,SWE::TIME::OBSERVE(0u,test,2u),
                SWE::TIME::OBSERVE(test,0u,2u)};
    unsigned valid=0u;
    for(;valid<9999u;++valid) {
        x=PIPI(x);
        if(!SAME(x,source))break;
    }
    return {test,valid,test==999u&&valid==9999u,
            SWE::TIME::OBSERVE(0u,test,2u),
            SWE::TIME::OBSERVE(test,valid,2u)};
}

constexpr STATE SOURCE{1u,2u,3u,4u,5u,6u};
constexpr auto EXAMPLE=WATCH(SOURCE);
static_assert(EXAMPLE.test_completed==999u);
static_assert(EXAMPLE.valid_completed==9999u);
static_assert(EXAMPLE.restored);
static_assert(EXAMPLE.test_time.ordered&&EXAMPLE.valid_time.ordered);

inline constexpr bool PYRAMID_IS_PHYSICAL_SPACETIME=false;
inline constexpr bool WATCHING_CREATES_TIME=false;
inline constexpr bool PERIODIC_RESTORATION_IS_QUANTUM_LEAP=false;
inline constexpr bool OBSERVATION_PROVES_P_EQUALS_NP=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace PYRAMID_BIG_BANG
