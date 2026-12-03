// SPDX-License-Identifier: 0BSD
#pragma once
#include "I_KNOW_YOU_LIE_TOO.hpp"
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
