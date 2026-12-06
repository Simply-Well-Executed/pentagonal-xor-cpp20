// SPDX-License-Identifier: 0BSD
#pragma once
#include "RIFLEGON.hpp"

// ACOG_CODEC C++20
//
// Project-local reversible joiner between codec layers. All 32 ACOG
// configurations are viable. Configuration changes only the derived size
// witness and joiner metadata; it never changes the canonical payload.
//
// This is not MPEG conformance and not a model of the real-world ACOG optic.
namespace ACOG_CODEC {

using FORMATION=SWE::PHYSICS_LAB::RIFLEGON::FORMATION;
using ACOG=SWE::PHYSICS_LAB::RIFLEGON::ACOG;

struct JOINER final {
    FORMATION formation;
    unsigned numerator;
    unsigned denominator;
};

constexpr JOINER CONFIGURE(unsigned ordinal) noexcept {
    const auto formation=ACOG::AT(ordinal%ACOG::SIZE);
    // Exact project-local size ratio in [1/4, 4].
    // Every configuration is nonzero and therefore reversible as metadata.
    const unsigned numerator=1u+(formation.ordinal%4u);
    const unsigned denominator=1u+((formation.ordinal/4u)%4u);
    return {formation,numerator,denominator};
}

constexpr bool VIABLE(JOINER j) noexcept {
    return ACOG::CONTAINS(j.formation)&&
           j.numerator>=1u&&j.numerator<=4u&&
           j.denominator>=1u&&j.denominator<=4u;
}

struct SIZE_WITNESS final {
    unsigned long long source_units;
    unsigned long long scaled_numerator;
    unsigned long long scaled_denominator;
    bool grows;
    bool shrinks;
    bool same;
};

constexpr SIZE_WITNESS SIZE(unsigned long long source_units,
                            JOINER j) noexcept {
    return {source_units,
            source_units*j.numerator,
            j.denominator,
            j.numerator>j.denominator,
            j.numerator<j.denominator,
            j.numerator==j.denominator};
}

constexpr bool ALL_32_VIABLE() noexcept {
    for(unsigned i=0u;i<ACOG::SIZE;++i)
        if(!VIABLE(CONFIGURE(i)))return false;
    return true;
}
static_assert(ACOG::SIZE==32u);
static_assert(ALL_32_VIABLE());

inline constexpr bool ALL_ACOG_CONFIGURATIONS_VIABLE=true;
inline constexpr bool CONFIGURATION_MAY_GROW_SIZE=true;
inline constexpr bool CONFIGURATION_MAY_SHRINK_SIZE=true;
inline constexpr bool SIZE_WITNESS_IS_EXACT_RATIONAL=true;
inline constexpr bool PAYLOAD_MUTATION_REQUIRED=false;
inline constexpr bool MPEG_CONFORMANCE_CLAIM=false;
inline constexpr bool REAL_WORLD_ACOG_OPTIC_MODEL=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;

} // namespace ACOG_CODEC
