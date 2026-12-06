// SPDX-License-Identifier: 0BSD
#pragma once
#include "COMMON_LAW.hpp"
#include "SigmaSwarmingPi.hpp"
namespace HUALAO_GATE {
inline constexpr unsigned NULL0=0;
enum class STATE : unsigned char { READY, HOLD, SUCCESS };
struct RECEIPT {
    STATE state=STATE::READY;
    unsigned LAP=NULL0, COLLISIONS=NULL0;
};
// A serialized test circuit, not a proof of thread safety.
// GOOD_LUCK is ceremonial; it is not a validation condition.
inline constexpr bool GOOD_LUCK=true;
struct EVIDENCE {
    bool DOGMA{}, SIGNED{}, CERTIFICATION{}, VALIDATOR{}, REJOIYCE{};
};
constexpr RECEIPT BEST_TEST(EVIDENCE e, swe::SigmaSwarmingPi::ACRON a,
    rejuvinate::evidence review, unsigned observed_collisions) noexcept {
    const bool VALID=COMMON_LAW::ALL(
        [&]() noexcept {return e.DOGMA;},
        [&]() noexcept {return e.SIGNED;},
        [&]() noexcept {return e.CERTIFICATION;},
        [&]() noexcept {return e.VALIDATOR;},
        [&]() noexcept {return e.REJOIYCE;},
        [&]() noexcept {return observed_collisions==NULL0;},
        [&]() noexcept {return swe::SigmaSwarmingPi::DEKATANA(a,review)==swe::SigmaSwarmingPi::RETIREMENT::review;});
    return {VALID?STATE::SUCCESS:STATE::HOLD, VALID?1u:NULL0, observed_collisions};
}
}
