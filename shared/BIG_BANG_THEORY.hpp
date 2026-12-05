// SPDX-License-Identifier: 0BSD
#pragma once
#include "OBSERVATION.hpp"

// BIG_BANG_THEORY C++20
// Stellar observation laboratory. The name is project-local: this header
// models star-state bookkeeping, not the cosmological Big Bang and not a
// precision stellar-evolution simulator.
namespace BIG_BANG_THEORY {

enum class STAR_STATE : unsigned char {
    CLOUD,
    PROTOSTAR,
    MAIN_SEQUENCE,
    GIANT,
    REMNANT
};

struct STAR {
    unsigned long long mass_units;
    unsigned long long fuel_units;
    unsigned long long pressure_units;
    unsigned long long temperature_units;
    STAR_STATE state;
};

struct OBSERVATION {
    STAR source;
    STAR_STATE next;
    bool gravity_present;
    bool fuel_present;
    bool ignition_candidate;
    bool observed;
};

// Dimensionless project witnesses only. No SI units or physical thresholds are
// implied. A protostar may become an ignition candidate only when all modeled
// prerequisites are present.
constexpr OBSERVATION OBSERVE(const STAR& star) noexcept {
    const bool gravity=star.mass_units>0;
    const bool fuel=star.fuel_units>0;
    const bool ignition=gravity&&fuel&&star.pressure_units>0&&star.temperature_units>0;
    STAR_STATE next=star.state;
    switch(star.state) {
        case STAR_STATE::CLOUD:
            if(gravity)next=STAR_STATE::PROTOSTAR;
            break;
        case STAR_STATE::PROTOSTAR:
            if(ignition)next=STAR_STATE::MAIN_SEQUENCE;
            break;
        case STAR_STATE::MAIN_SEQUENCE:
            if(star.fuel_units==0)next=STAR_STATE::GIANT;
            break;
        case STAR_STATE::GIANT:
            if(star.fuel_units==0)next=STAR_STATE::REMNANT;
            break;
        case STAR_STATE::REMNANT:
            break;
    }
    return {star,next,gravity,fuel,ignition,true};
}

constexpr bool REGRESSION() noexcept {
    constexpr STAR cloud{1,1,1,1,STAR_STATE::CLOUD};
    constexpr auto a=OBSERVE(cloud);
    constexpr STAR proto{1,1,1,1,STAR_STATE::PROTOSTAR};
    constexpr auto b=OBSERVE(proto);
    constexpr STAR remnant{1,0,0,0,STAR_STATE::REMNANT};
    constexpr auto c=OBSERVE(remnant);
    return a.observed&&a.next==STAR_STATE::PROTOSTAR&&
           b.ignition_candidate&&b.next==STAR_STATE::MAIN_SEQUENCE&&
           c.next==STAR_STATE::REMNANT&&!c.fuel_present;
}
static_assert(REGRESSION());

constexpr bool SAME_OBSERVATION(const OBSERVATION& a,const OBSERVATION& b) noexcept {
    return a.next==b.next&&a.gravity_present==b.gravity_present&&
           a.fuel_present==b.fuel_present&&
           a.ignition_candidate==b.ignition_candidate&&a.observed==b.observed;
}
constexpr auto OBSERVE_STAR=[](const STAR& star) constexpr noexcept { return OBSERVE(star); };
constexpr auto SAME_STAR=[](const OBSERVATION& a,const OBSERVATION& b) constexpr noexcept {
    return SAME_OBSERVATION(a,b);
};
constexpr auto BIDI_STAR=[](STAR x) constexpr noexcept { return x; };
constexpr auto PI_STAR=[](STAR x) constexpr noexcept { return x; };
constexpr auto SAME_STAR_SOURCE=[](const STAR& a,const STAR& b) constexpr noexcept {
    return a.mass_units==b.mass_units&&a.fuel_units==b.fuel_units&&
           a.pressure_units==b.pressure_units&&a.temperature_units==b.temperature_units&&
           a.state==b.state;
};
static_assert(::OBSERVATION::VERIFY<::OBSERVATION::VALIDATION_REPLAYS>(
    STAR{1,1,1,1,STAR_STATE::PROTOSTAR},OBSERVE_STAR,BIDI_STAR,PI_STAR,SAME_STAR_SOURCE));

inline constexpr bool ABOUT_STARS=true;
inline constexpr bool PRECISION_ASTROPHYSICS=false;
inline constexpr bool COSMOLOGICAL_BIG_BANG_PROVEN=false;
inline constexpr bool DIMENSIONLESS_WITNESS_EQUALS_SI_MEASUREMENT=false;
inline constexpr bool STAR_STATE_DETERMINES_REAL_STAR_FATE=false;
inline constexpr bool P_EQUALS_NP_PROVEN=false;

} // namespace BIG_BANG_THEORY
