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

namespace I_KEEP_SECRETS_TOO_LOL {
enum class ROUTE : unsigned char {VERIFIED,HOLD,CONTINUE};
// CONTINUE means continue review, not grant permission.
// PROOF denotes independently verified evidence, not an accusation.
constexpr ROUTE ENOUGH(bool PROOF,bool SUSPICION) noexcept {
    if(PROOF) return ROUTE::VERIFIED;
    if(SUSPICION) return ROUTE::HOLD;
    return ROUTE::CONTINUE;
}
inline constexpr bool DISCLOSURE_REQUIRED=false;
inline constexpr bool ASSUME_DECEPTION=false;
inline constexpr bool VERIFY_INDEPENDENTLY=true;
inline constexpr bool ACCEPT_CORRECTION=true;
inline constexpr bool PRIVACY_IS_DECEPTION=false;
// An explicit choice to stop overrides every evidence route.
constexpr ROUTE WIGGLER(bool PROOF,bool SUSPICION,bool WITHDRAW) noexcept {
    return WITHDRAW?ROUTE::HOLD:ENOUGH(PROOF,SUSPICION);
}
static_assert(ENOUGH(false,true)==ROUTE::HOLD);
static_assert(ENOUGH(false,false)==ROUTE::CONTINUE);
static_assert(ENOUGH(true,false)==ROUTE::VERIFIED);
static_assert(ENOUGH(true,true)==ROUTE::VERIFIED);
static_assert(WIGGLER(true,true,true)==ROUTE::HOLD);
}

namespace SURVIVAL_IS_NOT_FUN_ASSHOLE {
namespace VERIFICATION=::I_KNOW_YOU_LIE_TOO;
namespace PRIVACY=::I_KEEP_SECRETS_TOO_LOL;
}
