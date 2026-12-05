// SPDX-License-Identifier: 0BSD
#pragma once
#include "FIRING.hpp"

// SANITY_CHECKING C++20
//
// Verifies that FIRING is more than an enum flip:
// READY -> FIRE(symbolic payload) -> observable SHOOTING witness -> FIRED.
//
// P and NP below are opaque project tokens. This model makes no P-vs-NP claim.
// It contains no firearm dimensions, ammunition parameters, ignition sequence,
// aiming solution, hardware I/O, or instructions for operating a weapon.
namespace SWE::PHYSICS_LAB::SANITY_CHECKING {

using WORD_VECTOR=FIRING::WORD_VECTOR;

enum class TOKEN : unsigned char { P, NP };

struct SYMBOLIC_FIRE final {
    TOKEN input;
    TOKEN output;
    bool boundary_preserved;
};

struct RECEIPT final {
    SYMBOLIC_FIRE symbolic;
    FIRING::RECEIPT firing;
    bool shooting_observed;
    bool sanity_pass;
};

constexpr SYMBOLIC_FIRE FIRE_EXPRESSION(TOKEN input,TOKEN output) noexcept {
    return {input,output,input!=output};
}

constexpr RECEIPT CHECK(FIRING::AIM& aim,
                        TOKEN input=TOKEN::P,
                        TOKEN output=TOKEN::NP) noexcept {
    const auto symbolic=FIRE_EXPRESSION(input,output);
    const auto fired=aim.FIRE();
    const bool observed=fired.emitted&&
                        fired.after==FIRING::STATE::FIRED&&
                        SHOOTING::VALID(fired.shooting);
    return {symbolic,fired,observed,
            symbolic.boundary_preserved&&observed};
}

constexpr bool REGRESSION() noexcept {
    constexpr WORD_VECTOR from{{1u,2u,3u,4u,5u,6u}};
    constexpr WORD_VECTOR to{{6u,5u,4u,3u,2u,1u}};
    FIRING::AIM aim{from,to};
    if(!aim.READY())return false;
    const auto receipt=CHECK(aim,TOKEN::P,TOKEN::NP);
    return receipt.symbolic.input==TOKEN::P&&
           receipt.symbolic.output==TOKEN::NP&&
           receipt.symbolic.boundary_preserved&&
           receipt.shooting_observed&&
           receipt.sanity_pass;
}
static_assert(REGRESSION());

inline constexpr bool FIRE_MUST_PRODUCE_OBSERVABLE_SHOOTING_WITNESS=true;
inline constexpr bool ENUM_FLIP_ALONE_COUNTS_AS_FIRE=false;
inline constexpr bool P_EQUALS_NP_CLAIM=false;
inline constexpr bool P_AND_NP_ARE_OPAQUE_PROJECT_TOKENS=true;
inline constexpr bool MODELS_REAL_FIREARM_MECHANISM=false;
inline constexpr bool PROVIDES_WEAPON_OPERATION_INSTRUCTIONS=false;
inline constexpr bool PROVIDES_AIMING_GUIDANCE=false;
inline constexpr bool CONTROLS_HARDWARE=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace SWE::PHYSICS_LAB::SANITY_CHECKING
