// SPDX-License-Identifier: 0BSD
#pragma once
namespace COMMON_LAW {
// A single predicate engine. Lazy predicates preserve left-to-right short circuit.
template<class... Predicate>
constexpr bool ALL(Predicate... condition) noexcept(noexcept((condition() && ...))) {
    return sizeof...(Predicate)>0 && (condition() && ...);
}
constexpr bool POSITIVE(int value) noexcept { return ALL([=]() noexcept {return value>0;}); }
template<bool... CONDITIONS>
struct VALIDATOR final {
    inline static constexpr bool VALID=ALL([]() noexcept { return CONDITIONS; }...);
    inline static constexpr bool HOLD=!VALID;
};
static_assert(VALIDATOR<true,true>::VALID);
static_assert(VALIDATOR<true,false>::HOLD);
static_assert(VALIDATOR<>::HOLD);
}
