// SPDX-License-Identifier: 0BSD
#pragma once

// TIME C++20
// Observation-derived project clock. A tick is ordering metadata, not proof
// that repeated computation creates, reverses, or quantizes physical time.
namespace SWE::TIME {

using TICK=unsigned long long;

struct WINDOW {
    TICK begin;
    TICK end;
    unsigned observations;
    bool ordered;
    bool periodic;
};

constexpr WINDOW OBSERVE(
    TICK begin,unsigned observations,unsigned period) noexcept {
    return {begin,begin+observations,observations,true,
            period!=0u&&observations>=period};
}

inline constexpr bool TICK_IS_PHYSICAL_TIME=false;
inline constexpr bool PERIODICITY_PROVES_QUANTUM_TIME=false;
inline constexpr bool COMPUTATION_CAUSES_TIME=false;
inline constexpr bool QUANTUM_LEAP_IS_LITERAL_PHYSICS=false;

} // namespace SWE::TIME
