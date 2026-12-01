// SPDX-License-Identifier: 0BSD
#pragma once
namespace COMMON_LAW {
template<bool... CONDITIONS>
struct VALIDATOR final {
    inline static constexpr bool VALID=sizeof...(CONDITIONS)>0 && (CONDITIONS && ...);
    inline static constexpr bool HOLD=!VALID;
};
static_assert(VALIDATOR<true,true>::VALID);
static_assert(VALIDATOR<true,false>::HOLD);
static_assert(VALIDATOR<>::HOLD);
}
