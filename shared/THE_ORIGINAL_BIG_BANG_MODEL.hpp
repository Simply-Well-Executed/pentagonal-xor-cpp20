// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIG_BANG_THEORY.hpp"
#include "SLOPPY_BIG_BANG.hpp"
#include "TIMELINE.hpp"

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

// Frozen-protocol replay: repetition measures deterministic repeatability only.
// It does not create 999 independent experiments or strengthen a theorem.
template<unsigned N>
constexpr bool REPLAY_SAME_OBSERVATION() noexcept {
    constexpr SLOPPY_BIG_BANG::GENOME source{
        SLOPPY_BIG_BANG::MASK{1},SLOPPY_BIG_BANG::MASK{1}};
    constexpr auto sloppy=SLOPPY_BIG_BANG::OBSERVE_5D(0,source,false);
    constexpr BIG_BANG_THEORY::STAR cloud{1,1,1,1,BIG_BANG_THEORY::STAR_STATE::CLOUD};
    constexpr BIG_BANG_THEORY::STAR proto{1,1,1,1,BIG_BANG_THEORY::STAR_STATE::PROTOSTAR};
    constexpr BIG_BANG_THEORY::STAR remnant{1,0,0,0,BIG_BANG_THEORY::STAR_STATE::REMNANT};
    constexpr auto baseline=OBSERVE(sloppy,cloud,proto,remnant,42);
    for(unsigned i=0;i<N;++i) {
        const auto replay=OBSERVE(sloppy,cloud,proto,remnant,42);
        if(replay.lock_step!=baseline.lock_step ||
           replay.p_equals_np!=baseline.p_equals_np ||
           replay.stellar_eye.active_component!=baseline.stellar_eye.active_component ||
           replay.sloppy_eye.grimace!=baseline.sloppy_eye.grimace ||
           replay.time.synchronized!=baseline.time.synchronized)return false;
    }
    return true;
}
static_assert(REPLAY_SAME_OBSERVATION<999>());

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
inline constexpr bool REPLAY_999_CREATES_NEW_EVIDENCE=false;

} // namespace THE_ORIGINAL_BIG_BANG_MODEL
