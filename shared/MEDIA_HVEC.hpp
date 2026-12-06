// SPDX-License-Identifier: 0BSD
#pragma once
#include "WATCHDOG_CIA_HVEC.hpp"

// MEDIA_HVEC C++20
//
// One logical media step may select each HVEC type at most once.
// Four independent include/exclude choices produce 2^4 == 16 formations.
// Empty selection is valid. This is project-local topology and does not
// identify or implement any ITU-T H-series Recommendation.
namespace MEDIA_HVEC {

using HVEC=SWE::WATCHDOG_CIA_HVEC::HVEC;
using WORD_VECTOR=SWE::WATCHDOG_CIA_HVEC::WORD_VECTOR;
inline constexpr unsigned TYPES=SWE::WATCHDOG_CIA_HVEC::HVEC_TYPES;
inline constexpr unsigned FORMATIONS=1u<<TYPES;

struct FORMATION final {
    unsigned mask;
    HVEC hvec[TYPES];
    bool present[TYPES];
    unsigned count;
    bool valid;
};

constexpr FORMATION MAKE(unsigned mask,
                         const WORD_VECTOR& from,
                         const WORD_VECTOR& to) noexcept {
    FORMATION out{mask&0xFu,{}, {},0u,true};
    for(unsigned i=0u;i<TYPES;++i) {
        out.present[i]=(out.mask&(1u<<i))!=0u;
        out.hvec[i]=SWE::WATCHDOG_CIA_HVEC::AT(i,from,to);
        if(out.present[i]) {
            ++out.count;
            if(!out.hvec[i].legal||!out.hvec[i].vector_verified)
                out.valid=false;
        }
    }
    return out;
}

constexpr bool ALL_FORMATIONS_VALID() noexcept {
    constexpr WORD_VECTOR from{{1u,2u,3u,4u,5u,6u}};
    constexpr WORD_VECTOR to{{6u,5u,4u,3u,2u,1u}};
    for(unsigned m=0u;m<FORMATIONS;++m) {
        const auto x=MAKE(m,from,to);
        if(!x.valid||x.mask!=m||x.count>TYPES)return false;
    }
    return true;
}
static_assert(TYPES==4u);
static_assert(FORMATIONS==16u);
static_assert(ALL_FORMATIONS_VALID());

inline constexpr bool EACH_TYPE_AT_MOST_ONCE_PER_STEP=true;
inline constexpr bool ZERO_TO_FOUR_HVECS_PER_STEP=true;
inline constexpr bool ALL_16_STEP_FORMATIONS_ENUMERATED=true;
inline constexpr bool ITU_H_SERIES_CONFORMANCE=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;

} // namespace MEDIA_HVEC
