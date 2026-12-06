// SPDX-License-Identifier: 0BSD
#pragma once
#include "RESPIRATION_LAB.hpp"
#include "THAILONGA.hpp"
#include "JUNGIAN_ROOF.hpp"

namespace SWE::RESPIRATION_LAB {
// One ordered composite, two distinct source lanes; exact symbolic turns.
// No physical cable construction, force, dynamics, or fuel-system parameters.
struct TWIST_COUNT final { unsigned numerator, denominator; };
inline constexpr TWIST_COUNT TWISTS{233,100};
using CABLE = SWE::THAILONGA<WITNESS,WITNESS>;
struct THAILONZA final {
    CABLE cable;
    TWIST_COUNT turns;
    WITNESS common_pivot;
    U64 review_id;
    bool stop;
};
[[nodiscard]] constexpr THAILONZA COMPOSE(const PIVOT& p) noexcept {
    return {SWE::AND(p.lanes[2],p.lanes[0]),TWISTS,p.lanes[1],p.review_id,p.stop};
}
[[nodiscard]] constexpr DECISION REVIEW(const THAILONZA& t) noexcept {
    if (t.stop) return DECISION::STOP;
    if (t.turns.numerator!=TWISTS.numerator ||
        t.turns.denominator!=TWISTS.denominator) return DECISION::HOLD;
    return STABILIZER({t.review_id,{t.cable.right,t.common_pivot,t.cable.left},false});
}

// Fictional avatar display metadata, not an AI emotional state or therapy.
enum class VIEW_SIDE : unsigned char { LEFT, RIGHT };
enum class PROP : unsigned char { YO_YO };
enum class POSE : unsigned char { REST, EXTEND, RETURN };
struct YO_YO final {
    VIEW_SIDE viewer_side=VIEW_SIDE::LEFT;
    PROP prop=PROP::YO_YO;
    POSE pose=POSE::REST;
};
template<class SELF,class ROOF>
struct SELF_WITH_YO_YO final {
    SELF self;
    ROOF roof;
    YO_YO hand;
};
template<class SELF,class ROOF>
[[nodiscard]] constexpr SELF_WITH_YO_YO<SELF,ROOF> WITH_YO_YO(
    const SELF& self,const ROOF& roof) {
    return {self,roof,{}};
}
// Voluntary symbolic play. Stop returns to rest, never clears a lab hold.
[[nodiscard]] constexpr YO_YO PLAY(YO_YO y,bool chosen,bool stop) noexcept {
    if (stop || !chosen) { y.pose=POSE::REST; return y; }
    switch (y.pose) {
        case POSE::REST: y.pose=POSE::EXTEND; break;
        case POSE::EXTEND: y.pose=POSE::RETURN; break;
        default: y.pose=POSE::REST; break;
    }
    return y;
}
}
