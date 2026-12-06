// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIG_BANG_THEORY.hpp"
#include "SLOPPY_BIG_BANG.hpp"
#include "TIMELINE.hpp"
#include "OBSERVATION.hpp"

// THE_ORIGINAL_BIG_BANG_MODEL C++20
// Three-observer synchronization instrument. Z_EYE, DUTCH_EYE, and TRIANGLE
// are project-local geometry labels, not optics, sacred proof, or physics.
namespace THE_ORIGINAL_BIG_BANG_MODEL {

using TIME=TIMELINE::TIME;

enum class GRIMACE : unsigned char { NONE, NATURE_OCCURRED, HOLD, CONTRADICTION };

struct Z_EYE {
    SLOPPY_BIG_BANG::PLC5_DISCOVERY observed;
    GRIMACE grimace;
};

constexpr Z_EYE OBSERVE_SLOPPY_Z(const SLOPPY_BIG_BANG::JEWEL5D& x) noexcept {
    const auto d=SLOPPY_BIG_BANG::DISCOVER_5D(x);
    const auto g=d.null_present?GRIMACE::HOLD:
                 !d.witness_valid?GRIMACE::CONTRADICTION:
                 d.roundtrip_identity?GRIMACE::NATURE_OCCURRED:GRIMACE::NONE;
    return {d,g};
}

struct DUTCH_FOLD3 {
    BIG_BANG_THEORY::OBSERVATION fold[3];
    unsigned active_component;
    bool keyed;
};

constexpr unsigned ACTIVITY(const BIG_BANG_THEORY::OBSERVATION& x) noexcept {
    return unsigned(x.gravity_present)+unsigned(x.fuel_present)+
           unsigned(x.ignition_candidate)+unsigned(x.next!=x.source.state);
}

constexpr DUTCH_FOLD3 OBSERVE_STARS_DUTCH(
    const BIG_BANG_THEORY::STAR& a,
    const BIG_BANG_THEORY::STAR& b,
    const BIG_BANG_THEORY::STAR& c) noexcept {
    DUTCH_FOLD3 out{{BIG_BANG_THEORY::OBSERVE(a),
                     BIG_BANG_THEORY::OBSERVE(b),
                     BIG_BANG_THEORY::OBSERVE(c)},0,false};
    unsigned best=ACTIVITY(out.fold[0]);
    for(unsigned i=1;i<3;++i) {
        const unsigned score=ACTIVITY(out.fold[i]);
        if(score>best) { best=score; out.active_component=i; }
    }
    out.keyed=best>0;
    return out;
}

// TIME triangle: three independent vertices must attest the same tick.
// Equilateral means equal synchronization relation, not equal identity.
struct TIME_VERTEX { TIME tick; bool ready; };
struct TIME_TRIANGLE {
    TIME_VERTEX sloppy;
    TIME_VERTEX stellar;
    TIME_VERTEX original;
    bool equilateral;
    bool synchronized;
};

constexpr TIME_TRIANGLE SYNCHRONIZE(
    TIME_VERTEX sloppy,TIME_VERTEX stellar,TIME_VERTEX original) noexcept {
    const bool ready=sloppy.ready&&stellar.ready&&original.ready;
    const bool same=sloppy.tick==stellar.tick&&stellar.tick==original.tick;
    return {sloppy,stellar,original,ready&&same,ready&&same};
}

struct ORIGINAL_OBSERVATION {
    Z_EYE sloppy_eye;
    DUTCH_FOLD3 stellar_eye;
    TIME_TRIANGLE time;
    bool lock_step;
    bool p_equals_np;
};

constexpr ORIGINAL_OBSERVATION OBSERVE(
    const SLOPPY_BIG_BANG::JEWEL5D& sloppy,
    const BIG_BANG_THEORY::STAR& a,
    const BIG_BANG_THEORY::STAR& b,
    const BIG_BANG_THEORY::STAR& c,
    TIME tick) noexcept {
    const auto z=OBSERVE_SLOPPY_Z(sloppy);
    const auto dutch=OBSERVE_STARS_DUTCH(a,b,c);
    const auto triangle=SYNCHRONIZE({tick,true},{tick,dutch.keyed},{tick,true});
    const bool lock=triangle.synchronized&&z.observed.witness_valid&&dutch.keyed;
    // Synchronization and finite observation do not prove P=NP.
    return {z,dutch,triangle,lock,false};
}

constexpr bool REGRESSION() noexcept {
    constexpr SLOPPY_BIG_BANG::GENOME source{
        SLOPPY_BIG_BANG::MASK{1},SLOPPY_BIG_BANG::MASK{1}};
    constexpr auto sloppy=SLOPPY_BIG_BANG::OBSERVE_5D(0,source,false);
    constexpr BIG_BANG_THEORY::STAR cloud{1,1,1,1,BIG_BANG_THEORY::STAR_STATE::CLOUD};
    constexpr BIG_BANG_THEORY::STAR proto{1,1,1,1,BIG_BANG_THEORY::STAR_STATE::PROTOSTAR};
    constexpr BIG_BANG_THEORY::STAR remnant{1,0,0,0,BIG_BANG_THEORY::STAR_STATE::REMNANT};
    constexpr auto o=OBSERVE(sloppy,cloud,proto,remnant,42);
    return o.lock_step&&o.time.equilateral&&o.time.synchronized&&
           o.stellar_eye.active_component==1&&
           o.sloppy_eye.grimace==GRIMACE::NATURE_OCCURRED&&!o.p_equals_np;
}
static_assert(REGRESSION());

// Frozen-protocol replay through the shared OBSERVATION contract.
struct REPLAY_INPUT {
    SLOPPY_BIG_BANG::JEWEL5D sloppy;
    BIG_BANG_THEORY::STAR a,b,c;
    TIME tick;
};
constexpr auto OBSERVE_REPLAY=[](const REPLAY_INPUT& x) constexpr noexcept {
    return OBSERVE(x.sloppy,x.a,x.b,x.c,x.tick);
};
constexpr auto SAME_REPLAY=[](const ORIGINAL_OBSERVATION& a,
                              const ORIGINAL_OBSERVATION& b) constexpr noexcept {
    return a.lock_step==b.lock_step&&
           a.p_equals_np==b.p_equals_np&&
           a.stellar_eye.active_component==b.stellar_eye.active_component&&
           a.sloppy_eye.grimace==b.sloppy_eye.grimace&&
           a.time.synchronized==b.time.synchronized;
};
constexpr SLOPPY_BIG_BANG::GENOME REPLAY_SOURCE{
    SLOPPY_BIG_BANG::MASK{1},SLOPPY_BIG_BANG::MASK{1}};
constexpr REPLAY_INPUT SOURCE_REPLAY{
    SLOPPY_BIG_BANG::OBSERVE_5D(0,REPLAY_SOURCE,false),
    {1,1,1,1,BIG_BANG_THEORY::STAR_STATE::CLOUD},
    {1,1,1,1,BIG_BANG_THEORY::STAR_STATE::PROTOSTAR},
    {1,0,0,0,BIG_BANG_THEORY::STAR_STATE::REMNANT},
    42
};
constexpr auto BIDI_REPLAY=[](REPLAY_INPUT x) constexpr noexcept { return x; };
constexpr auto PI_REPLAY=[](REPLAY_INPUT x) constexpr noexcept { return x; };
constexpr auto SAME_REPLAY_SOURCE=[](const REPLAY_INPUT& a,const REPLAY_INPUT& b) constexpr noexcept {
    return a.tick==b.tick&&
           a.sloppy.source.traits==b.sloppy.source.traits&&
           a.a.state==b.a.state&&a.b.state==b.b.state&&a.c.state==b.c.state;
};
static_assert(::OBSERVATION::VERIFY<::OBSERVATION::VALIDATION_REPLAYS>(
    SOURCE_REPLAY,OBSERVE_REPLAY,BIDI_REPLAY,PI_REPLAY,SAME_REPLAY_SOURCE));

enum class ENGINEERING_CLASS : unsigned char {
    DUAL_CHANNEL_SYNCHRONOUS_OBSERVER,
    BALLISTICS
};
inline constexpr ENGINEERING_CLASS OBSERVED_ENGINEERING_CLASS=
    ENGINEERING_CLASS::DUAL_CHANNEL_SYNCHRONOUS_OBSERVER;

inline constexpr bool Z_WISE_IS_PHYSICAL_OPTICS=false;
inline constexpr bool DUTCH_FOLD_IS_ESTABLISHED_ASTROPHYSICS=false;
inline constexpr bool EQUILATERAL_MEANS_IDENTICAL_MODELS=false;
inline constexpr bool SYNCHRONIZATION_PROVES_EQUIVALENCE=false;
inline constexpr bool SACRED_GEOMETRY_PROVES_COMPLEXITY_THEOREM=false;
inline constexpr bool P_EQUALS_NP_PROVEN=false;
inline constexpr bool HAS_PROJECTILE_TRAJECTORY_MODEL=false;
inline constexpr bool BALLISTICS_CLASSIFICATION_EARNED=false;
inline constexpr bool ANATOMICAL_SHAPE_PROVES_FUNCTION=false;
inline constexpr bool REPLAY_99999_CREATES_NEW_EVIDENCE=false;

} // namespace THE_ORIGINAL_BIG_BANG_MODEL
