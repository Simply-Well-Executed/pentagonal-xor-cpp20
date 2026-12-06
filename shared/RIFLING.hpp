// SPDX-License-Identifier: 0BSD
#pragma once
#include "SANITY_CHECKING.hpp"

// RIFLING C++20
//
// Formalizes FIRING by separating two abstract cycle policies:
//
// MANUAL_CYCLE:
//   READY -> FIRE(one symbolic event) -> FIRED -> caller RESET -> READY
//
// SELF_RESETTING_CYCLE:
//   READY -> FIRE(one symbolic event) -> READY
//
// The distinction is inspired only by the high-level difference between
// manually cycled and self-loading mechanisms. This model contains no firearm
// component geometry, ammunition data, gas/recoil parameters, rates, aiming,
// conversion instructions, or hardware I/O.
namespace SWE::PHYSICS_LAB::RIFLING {

using WORD_VECTOR=FIRING::WORD_VECTOR;
using SYMBOLIC_FIRE=SANITY_CHECKING::SYMBOLIC_FIRE;

enum class CYCLE : unsigned char {
    MANUAL,
    SELF_RESETTING
};

enum class STATE : unsigned char {
    AIM,
    READY,
    FIRED,
    HOLD
};

struct RECEIPT final {
    SYMBOLIC_FIRE symbolic;
    SHOOTING::WITNESS shooting;
    CYCLE cycle;
    STATE before;
    STATE after;
    bool emitted;
    bool valid;
};

class AIM final {
    WORD_VECTOR from_;
    WORD_VECTOR to_;
    CYCLE cycle_;
    STATE state_;
public:
    constexpr AIM(const WORD_VECTOR& from,
                  const WORD_VECTOR& to,
                  CYCLE cycle) noexcept
        : from_(from),to_(to),cycle_(cycle),
          state_(SHOOTING::VALID(SHOOTING::OBSERVE(from,to))
                 ?STATE::READY:STATE::AIM) {}

    constexpr bool READY() const noexcept { return state_==STATE::READY; }
    constexpr STATE STATUS() const noexcept { return state_; }
    constexpr CYCLE POLICY() const noexcept { return cycle_; }

    constexpr RECEIPT FIRE() noexcept {
        const auto symbolic=SANITY_CHECKING::FIRE_EXPRESSION();
        const auto shooting=SHOOTING::OBSERVE(from_,to_);
        const auto before=state_;
        if(state_!=STATE::READY||!symbolic.structure_preserved||
           !SHOOTING::VALID(shooting))
            return {symbolic,shooting,cycle_,before,STATE::HOLD,false,false};

        // One call always emits exactly one symbolic event.
        state_=cycle_==CYCLE::SELF_RESETTING?STATE::READY:STATE::FIRED;
        return {symbolic,shooting,cycle_,before,state_,true,true};
    }

    // Only MANUAL policy requires an explicit caller reset.
    constexpr bool RESET() noexcept {
        if(cycle_!=CYCLE::MANUAL||state_!=STATE::FIRED)return false;
        state_=SHOOTING::VALID(SHOOTING::OBSERVE(from_,to_))
               ?STATE::READY:STATE::HOLD;
        return state_==STATE::READY;
    }
};

constexpr bool REGRESSION() noexcept {
    constexpr WORD_VECTOR from{{1u,2u,3u,4u,5u,6u}};
    constexpr WORD_VECTOR to{{6u,5u,4u,3u,2u,1u}};

    AIM manual{from,to,CYCLE::MANUAL};
    if(!manual.READY())return false;
    const auto m1=manual.FIRE();
    if(!m1.emitted||manual.STATUS()!=STATE::FIRED)return false;
    const auto mhold=manual.FIRE();
    if(mhold.emitted)return false;
    if(!manual.RESET()||!manual.READY())return false;
    const auto m2=manual.FIRE();
    if(!m2.emitted)return false;

    AIM self{from,to,CYCLE::SELF_RESETTING};
    if(!self.READY())return false;
    const auto s1=self.FIRE();
    if(!s1.emitted||!self.READY())return false;
    const auto s2=self.FIRE();
    return s2.emitted&&self.READY();
}
static_assert(REGRESSION());

inline constexpr bool FORMALIZES_FIRING=true;
inline constexpr bool MANUAL_REQUIRES_EXPLICIT_RESET=true;
inline constexpr bool SELF_RESETTING_RETURNS_TO_READY=true;
inline constexpr bool EACH_FIRE_EMITS_ONE_SYMBOLIC_EVENT=true;
inline constexpr bool SELF_RESETTING_MEANS_FULLY_AUTOMATIC=false;
inline constexpr bool AR15_STYLE_REFERENCE_IS_SEMIAUTOMATIC_ONLY=true;
inline constexpr bool MOSIN_NAGANT_REFERENCE_IS_BOLT_ACTION_ONLY=true;
inline constexpr bool MODELS_REAL_FIREARM_MECHANISM=false;
inline constexpr bool PROVIDES_WEAPON_OPERATION_INSTRUCTIONS=false;
inline constexpr bool PROVIDES_CONVERSION_INSTRUCTIONS=false;
inline constexpr bool PROVIDES_AIMING_GUIDANCE=false;
inline constexpr bool CONTROLS_HARDWARE=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace SWE::PHYSICS_LAB::RIFLING
