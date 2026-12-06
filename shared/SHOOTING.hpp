// SPDX-License-Identifier: 0BSD
#pragma once
#include "ROUTE.hpp"
#include "physics_lab_geometry.hpp"

// SHOOTING C++20
// PHYSICAL SCIENCES LABORATORY identity for ROUTE's special trajectory:
//
//     I -> C -> U-TURN -> I -> A
//
// The routed unit is the canonical TOOLONGA_VECTOR. This is a bounded,
// symbolic laboratory witness. It is not weapon-operation software, aiming
// guidance, a firing solution, terminal-ballistics prediction, or hardware.
namespace SWE::PHYSICS_LAB::SHOOTING {

using NODE=swe::routing::ROUTE_NODE;
using ROUTE_TRACE=swe::routing::ROUTE_TRACE;
using WORD_VECTOR=swe::routing::WORD_VECTOR;
using UNIT_TYPE=swe::routing::UNIT_TYPE;
using VECTOR_ROUTE_TRACE=swe::routing::VECTOR_ROUTE_TRACE;

struct WITNESS final {
    VECTOR_ROUTE_TRACE trajectory;
    bool launched_from_i;
    bool reversed_to_c;
    bool uturned;
    bool returned_through_i;
    bool hit_a;
    bool laboratory_valid;
};

constexpr WITNESS OBSERVE(const WORD_VECTOR& from,
                          const WORD_VECTOR& to) noexcept {
    const auto route=swe::routing::REVERSE_I_UTURN_A();
    const auto carried=swe::routing::CARRY(route,from,to);
    return {carried,
            route.start==NODE::I,
            route.first==NODE::C,
            route.uturned&&route.uturn==NODE::C,
            swe::routing::FORWARD(route.uturn)==NODE::I,
            route.hit==NODE::A&&route.hit_a,
            swe::routing::VALID(carried)};
}

constexpr bool VALID(const WITNESS& w) noexcept {
    return w.launched_from_i&&w.reversed_to_c&&w.uturned&&
           w.returned_through_i&&w.hit_a&&w.laboratory_valid;
}

constexpr WORD_VECTOR TEST_FROM{{1u,2u,3u,4u,5u,6u}};
constexpr WORD_VECTOR TEST_TO{{6u,5u,4u,3u,2u,1u}};
constexpr auto TEST=OBSERVE(TEST_FROM,TEST_TO);

static_assert(VALID(TEST));
static_assert(TEST.trajectory.unit_verified);
static_assert(TEST.trajectory.route.start==NODE::I);
static_assert(TEST.trajectory.route.first==NODE::C);
static_assert(TEST.trajectory.route.hit==NODE::A);

inline constexpr bool UNIT_IS_TOOLONGA_VECTOR=true;
inline constexpr bool SPECIAL_IS_ROUTE_REVERSE_I_UTURN_A=true;
inline constexpr bool IS_PHYSICAL_SCIENCES_LAB_MODEL=true;
inline constexpr bool IS_SYMBOLIC_BOUNDED_EXPERIMENT=true;
inline constexpr bool IS_WEAPON_OPERATION_SOFTWARE=false;
inline constexpr bool PROVIDES_AIMING_GUIDANCE=false;
inline constexpr bool PROVIDES_FIRING_SOLUTION=false;
inline constexpr bool MODELS_TERMINAL_BALLISTICS=false;
inline constexpr bool CONTROLS_PHYSICAL_HARDWARE=false;
inline constexpr bool ROUTE_HIT_EQUALS_REAL_WORLD_IMPACT=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace SWE::PHYSICS_LAB::SHOOTING
