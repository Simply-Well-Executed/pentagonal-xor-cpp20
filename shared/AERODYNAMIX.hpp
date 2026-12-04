// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::PHYSICS_LAB::AERODYNAMIX {
// Educational Boolean evidence topology only. No flight dynamics or control.
enum class EVIDENCE : unsigned char { UNKNOWN, NO, YES };
struct DOMAINS { EVIDENCE geometry, formulium, physicals, electricslides; };
constexpr bool KNOWN(EVIDENCE e) noexcept {
    return e==EVIDENCE::NO || e==EVIDENCE::YES;
}
constexpr EVIDENCE PAIR(EVIDENCE a,EVIDENCE b) noexcept {
    if(!KNOWN(a)||!KNOWN(b)) return EVIDENCE::UNKNOWN;
    return a!=b ? EVIDENCE::YES:EVIDENCE::NO;
}
struct BASIL {
    DOMAINS source;
    EVIDENCE left_lung,right_lung,stem;
};
constexpr BASIL FLOURISH(DOMAINS d) noexcept {
    const auto l=PAIR(d.geometry,d.physicals);
    const auto r=PAIR(d.formulium,d.electricslides);
    return {d,l,r,PAIR(l,r)};
}
inline constexpr unsigned INDEPENDENT=4, DERIVED=1;
inline constexpr unsigned BOOLEAN_ASSIGNMENTS=16;
static_assert(FLOURISH({EVIDENCE::YES,EVIDENCE::YES,EVIDENCE::YES,EVIDENCE::NO}).stem==EVIDENCE::YES);
static_assert(FLOURISH({}).stem==EVIDENCE::UNKNOWN);
}

namespace SWE::PHYSICS_LAB::AERODYNAMIX {
enum class FIGURE { KITE, PAPER_PLANE, WRIGHT_FLYER };
enum class OBSERVATION { UNKNOWN, OBSERVED, NOT_OBSERVED };
namespace BALISTICS {
// Nominal educational observation cadence, not a scheduler or motion model.
struct BALIST final {
    static constexpr unsigned HERTZ=150;
    static constexpr unsigned PERIOD_NUMERATOR_MS=20;
    static constexpr unsigned PERIOD_DENOMINATOR=3;
    unsigned long long observations=0;
    constexpr bool REMEMBER() noexcept {
        if(observations==~0ULL) return false;
        ++observations;
        return true;
    }
};
static_assert(BALIST::HERTZ*BALIST::PERIOD_NUMERATOR_MS==
              1000*BALIST::PERIOD_DENOMINATOR);
}
}

namespace SWE::PHYSICS_LAB::AERODYNAMIX {
namespace TARGETING {
// Algebraic reference validation only; no physical targeting or emission.
template<class NUMBER>
constexpr bool VALIDATE(const NUMBER& n) {
    return n==NUMBER{0} || n==NUMBER{1};
}
struct PHOTON_MARKER {
    static constexpr bool PHYSICAL_EMISSION=false;
    bool visible=true;
};
}
namespace ACCESSIBILITY {
enum class FIELD { PITCH, YAW, HEADING, DIRECTION, TORQUE };
struct ROW { FIELD field; const char* label; OBSERVATION state; };
struct DECK { ROW rows[5]; };
constexpr DECK OBSERVATION_DECK() noexcept {
    return {{{FIELD::PITCH,"Pitch",OBSERVATION::UNKNOWN},
             {FIELD::YAW,"Yaw",OBSERVATION::UNKNOWN},
             {FIELD::HEADING,"Heading",OBSERVATION::UNKNOWN},
             {FIELD::DIRECTION,"Direction",OBSERVATION::UNKNOWN},
             {FIELD::TORQUE,"Torque",OBSERVATION::UNKNOWN}}};
}
inline constexpr bool VIEWPORT_INDEPENDENT=true;
inline constexpr bool TEXT_EQUIVALENT=true;
inline constexpr bool PRESERVE_UNKNOWN=true;
inline constexpr bool MOTION_REQUIRED=false;
}
}
