// SPDX-License-Identifier: 0BSD
#pragma once
#include "FIRING.hpp"

// SANITY_CHECKING C++20
//
// Preserves the user's symbolic brace structure instead of flattening it:
//
//   LEFT_STRUCTURE  = {P}
//   RIGHT_STRUCTURE = { {} = {}NP }
//
// DROP_LEFT inserts LEFT_STRUCTURE into RIGHT_STRUCTURE's empty left-hand slot:
//
//   { {} = {}NP }  ->  { {P} = {}NP }
//
// FIRE then carries that symbolic structure through the existing bounded
// laboratory state machine. No claim about P versus NP is inferred.
namespace SWE::PHYSICS_LAB::SANITY_CHECKING {

using WORD_VECTOR=FIRING::WORD_VECTOR;

enum class TOKEN : unsigned char { P, NP };

struct LEFT_STRUCTURE final {
    TOKEN contained;
};

struct RIGHT_STRUCTURE final {
    bool left_empty;
    TOKEN right_suffix;
};

struct DROPPED_STRUCTURE final {
    LEFT_STRUCTURE left;
    TOKEN right_suffix;
    bool equality_preserved;
    bool left_slot_filled;
};

constexpr DROPPED_STRUCTURE DROP_LEFT(LEFT_STRUCTURE left,
                                      RIGHT_STRUCTURE right) noexcept {
    return {left,right.right_suffix,true,right.left_empty};
}

struct SYMBOLIC_FIRE final {
    DROPPED_STRUCTURE payload;
    bool structure_preserved;
};

struct RECEIPT final {
    SYMBOLIC_FIRE symbolic;
    FIRING::RECEIPT firing;
    bool shooting_observed;
    bool sanity_pass;
};

constexpr SYMBOLIC_FIRE FIRE_EXPRESSION(
    LEFT_STRUCTURE left={TOKEN::P},
    RIGHT_STRUCTURE right={true,TOKEN::NP}) noexcept {
    const auto dropped=DROP_LEFT(left,right);
    return {dropped,
            dropped.left_slot_filled&&
            dropped.equality_preserved&&
            dropped.left.contained==TOKEN::P&&
            dropped.right_suffix==TOKEN::NP};
}

constexpr RECEIPT CHECK(FIRING::AIM& aim) noexcept {
    const auto symbolic=FIRE_EXPRESSION();
    const auto fired=aim.FIRE();
    const bool observed=fired.emitted&&
                        fired.after==FIRING::STATE::FIRED&&
                        SHOOTING::VALID(fired.shooting);
    return {symbolic,fired,observed,
            symbolic.structure_preserved&&observed};
}

constexpr bool REGRESSION() noexcept {
    constexpr LEFT_STRUCTURE left{TOKEN::P};
    constexpr RIGHT_STRUCTURE right{true,TOKEN::NP};
    constexpr auto dropped=DROP_LEFT(left,right);
    static_assert(dropped.left.contained==TOKEN::P);
    static_assert(dropped.right_suffix==TOKEN::NP);
    static_assert(dropped.equality_preserved);
    static_assert(dropped.left_slot_filled);

    constexpr WORD_VECTOR from{{1u,2u,3u,4u,5u,6u}};
    constexpr WORD_VECTOR to{{6u,5u,4u,3u,2u,1u}};
    FIRING::AIM aim{from,to};
    if(!aim.READY())return false;
    const auto receipt=CHECK(aim);
    return receipt.symbolic.structure_preserved&&
           receipt.shooting_observed&&
           receipt.sanity_pass;
}
static_assert(REGRESSION());

inline constexpr bool LEFT_STRUCTURE_IS_P=true;
inline constexpr bool RIGHT_STRUCTURE_LEFT_SLOT_STARTS_EMPTY=true;
inline constexpr bool DROP_LEFT_FILLS_RIGHT_STRUCTURE_LEFT_SLOT=true;
inline constexpr bool EQUALITY_OPERATOR_IS_PRESERVED=true;
inline constexpr bool RIGHT_NP_SUFFIX_IS_PRESERVED=true;
inline constexpr bool P_EQUALS_NP_CLAIM=false;
inline constexpr bool P_AND_NP_ARE_OPAQUE_PROJECT_TOKENS=true;
inline constexpr bool MODELS_REAL_FIREARM_MECHANISM=false;
inline constexpr bool PROVIDES_WEAPON_OPERATION_INSTRUCTIONS=false;
inline constexpr bool PROVIDES_AIMING_GUIDANCE=false;
inline constexpr bool CONTROLS_HARDWARE=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace SWE::PHYSICS_LAB::SANITY_CHECKING
