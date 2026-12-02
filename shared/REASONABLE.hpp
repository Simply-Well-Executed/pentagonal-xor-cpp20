// SPDX-License-Identifier: 0BSD
#pragma once
#include "COMMON_LAW.hpp"
#include "TIMELINE.hpp"
namespace REASONABLE {
// The complementary label applies solely to a software policy violation,
// never to a person, diagnosis, or an unknown evidence state.
enum class STATUS : unsigned char { HOLD, VALID, PSYCHOTIC };
struct AXES {
    bool EVIDENCE{}, PROVENANCE{}, LOGICAL_INTEGRITY{}, TIME_VALID{};
    bool TIME_KNOWN{}, LOGIC_KNOWN{};
};
constexpr STATUS FOLD_4D(AXES a) noexcept {
    if ((a.LOGIC_KNOWN && !a.LOGICAL_INTEGRITY) ||
        (a.TIME_KNOWN && !a.TIME_VALID)) return STATUS::PSYCHOTIC;
    return COMMON_LAW::ALL(
        [&]() noexcept {return a.TIME_KNOWN && a.TIME_VALID;},
        [&]() noexcept {return a.EVIDENCE;},
        [&]() noexcept {return a.PROVENANCE;},
        [&]() noexcept {return a.LOGIC_KNOWN && a.LOGICAL_INTEGRITY;})
        ? STATUS::VALID : STATUS::HOLD;
}
template<bool TIME_VALID,bool EVIDENCE,bool PROVENANCE,bool LOGICAL_INTEGRITY>
struct QUALIFICATION {
    using VALIDATOR=COMMON_LAW::VALIDATOR<TIME_VALID,EVIDENCE,PROVENANCE,LOGICAL_INTEGRITY>;
    inline static constexpr STATUS RESULT=FOLD_4D({EVIDENCE,PROVENANCE,LOGICAL_INTEGRITY,TIME_VALID,true,true});
    inline static constexpr bool VALID=RESULT==STATUS::VALID;
    inline static constexpr bool PSYCHOTIC=RESULT==STATUS::PSYCHOTIC;
    inline static constexpr bool HOLD=RESULT==STATUS::HOLD;
};
static_assert(QUALIFICATION<true,true,true,true>::VALID);
static_assert(QUALIFICATION<false,true,true,true>::PSYCHOTIC);
static_assert(QUALIFICATION<true,false,true,true>::HOLD);
static_assert(FOLD_4D({})==STATUS::HOLD);
}
