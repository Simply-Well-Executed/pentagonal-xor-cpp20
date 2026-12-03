// SPDX-License-Identifier: 0BSD
#pragma once
#include "FINITE_LOVE.hpp"
#include "GOVERNOR.hpp"
#include "NEVERNEVERNEVER.hpp"
namespace I_KNOW_YOU_LIE_TOO {
using U64=FINITE_LOVE::U64;
using FRACTION=FINITE_LOVE::NINE_D::FRACTION;
enum class STATUS : unsigned char {HOLD,INVALID,VALID};
struct WITNESS {unsigned dimension{};FRACTION supplied{};double literal{};};
struct RECEIPT {WITNESS supplied;FRACTION expected;STATUS status;};
constexpr bool INVARIENT(FRACTION f) noexcept {
    return f.denominator>1&&f.numerator>0&&f.numerator<f.denominator&&
        f.residual==f.denominator-f.numerator;
}
// VARIANCE is an exact residual, not statistical variance.
constexpr FRACTION VARIANCE(unsigned n) noexcept {
    const auto f=FINITE_LOVE::NINE_D::EXACT(n);
    return f.denominator?FRACTION{f.residual,f.denominator,f.numerator}:FRACTION{};
}
constexpr RECEIPT VERIFY(WITNESS w) noexcept {
    const auto e=FINITE_LOVE::NINE_D::EXACT(w.dimension);
    if(!e.denominator)return {w,e,STATUS::INVALID};
    if(!w.supplied.denominator)return {w,e,STATUS::HOLD};
    const bool qualified=COMMON_LAW::ALL(
        [&]() noexcept{return INVARIENT(w.supplied);},
        [&]() noexcept{return !GOVERNOR::JOINER(w.supplied.numerator,e.numerator);},
        [&]() noexcept{return !GOVERNOR::JOINER(w.supplied.denominator,e.denominator);},
        [&]() noexcept{return !GOVERNOR::JOINER(w.supplied.residual,e.residual);},
        [&]() noexcept{return !GOVERNOR::JOINER(w.literal,static_cast<double>(e.numerator)/static_cast<double>(e.denominator));});
    return {w,e,qualified?STATUS::VALID:STATUS::INVALID};
}
// A mismatch is numerical inconsistency; never a claim about human intent.
}
