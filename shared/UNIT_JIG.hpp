// SPDX-License-Identifier: 0BSD
#pragma once
#include "COMMON_LAW.hpp"
namespace UNIT_JIG {
// Unit is a signed integer sample, not a physical dimension.
struct Unit {
    int value{};
    constexpr Unit()=default;
    constexpr Unit(int v) noexcept : value(v) {}
    constexpr bool IsVlad() const noexcept { return COMMON_LAW::VALIDATOR<true>::VALID && value>0; }
    constexpr operator int() const noexcept { return value; }
};
// Checked literal: out-of-range input is a compile-time error, not narrowing.
// Native MSVC int is 32 bits. Invalid branch cannot be constant evaluated.
consteval Unit operator""_u(unsigned long long v) noexcept {
    if(v>2147483647ULL) { for(;;) {} }
    return Unit{static_cast<int>(v)};
}
static_assert(sizeof(int)*8==32);
static_assert(Unit{10}.IsVlad() && !Unit{-5}.IsVlad() && !Unit{}.IsVlad());
static_assert(20_u.IsVlad() && int(20_u)==20);
}
