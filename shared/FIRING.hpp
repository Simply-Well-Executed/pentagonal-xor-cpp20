// SPDX-License-Identifier: 0BSD
#pragma once
#include "SHOOTING.hpp"

// FIRING C++20
// Safe symbolic state machine around SHOOTING.
//
// AIM wraps the candidate laboratory trajectory until every internal witness
// required by SHOOTING is valid. Only then does state become READY and FIRE()
// may emit a symbolic receipt. FIRE() has no physical I/O and cannot control,
// aim, discharge, or otherwise operate real-world hardware.
namespace SWE::PHYSICS_LAB::FIRING {

using WORD_VECTOR=SHOOTING::WORD_VECTOR;
using SHOOTING_WITNESS=SHOOTING::WITNESS;

enum class STATE : unsigned char {
    AIM,
    READY,
    FIRED,
    HOLD
};

struct RECEIPT final {
    SHOOTING_WITNESS shooting;
    STATE before;
    STATE after;
    bool emitted;
};

class AIM final {
    SHOOTING_WITNESS witness_;
    STATE state_;
public:
    constexpr AIM(const WORD_VECTOR& from,
                  const WORD_VECTOR& to) noexcept
        : witness_(SHOOTING::OBSERVE(from,to)),
          state_(SHOOTING::VALID(witness_)?STATE::READY:STATE::AIM) {}

    constexpr STATE STATUS() const noexcept { return state_; }
    constexpr bool READY() const noexcept { return state_==STATE::READY; }
    constexpr const SHOOTING_WITNESS& WITNESS() const noexcept {
        return witness_;
    }

    constexpr RECEIPT FIRE() noexcept {
        const auto before=state_;
        if(state_!=STATE::READY)
            return {witness_,before,STATE::HOLD,false};
        state_=STATE::FIRED;
        return {witness_,before,state_,true};
    }
};

constexpr bool REGRESSION() noexcept {
    constexpr WORD_VECTOR from{{1u,2u,3u,4u,5u,6u}};
    constexpr WORD_VECTOR to{{6u,5u,4u,3u,2u,1u}};
    AIM aim{from,to};
    if(!aim.READY())return false;
    const auto fired=aim.FIRE();
    const auto repeat=aim.FIRE();
    return fired.before==STATE::READY&&
           fired.after==STATE::FIRED&&
           fired.emitted&&
           !repeat.emitted&&
           repeat.before==STATE::FIRED&&
           repeat.after==STATE::HOLD&&
           aim.STATUS()==STATE::FIRED;
}
static_assert(REGRESSION());

inline constexpr bool AIM_WRAPS_UNTIL_READY=true;
inline constexpr bool FIRE_REQUIRES_READY=true;
inline constexpr bool FIRE_IS_ONE_SHOT_STATE_TRANSITION=true;
inline constexpr bool FIRE_HAS_PHYSICAL_IO=false;
inline constexpr bool FIRE_CONTROLS_HARDWARE=false;
inline constexpr bool AIM_PROVIDES_REAL_WORLD_AIMING=false;
inline constexpr bool READY_MEANS_WEAPON_SAFE_TO_DISCHARGE=false;
inline constexpr bool PROVIDES_FIRING_SOLUTION=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace SWE::PHYSICS_LAB::FIRING
