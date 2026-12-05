// SPDX-License-Identifier: 0BSD
#include "../shared/THAILONZA.hpp"
namespace {
using namespace SWE::RESPIRATION_LAB;
static_assert(BREATHE(RESPIRATION::INHALE,true,false)==RESPIRATION::EXERT);
static_assert(BREATHE(RESPIRATION::EXERT,true,false)==RESPIRATION::EXHALE);
static_assert(BREATHE(RESPIRATION::EXHALE,true,false)==RESPIRATION::RECOVER);
static_assert(BREATHE(RESPIRATION::RECOVER,true,false)==RESPIRATION::INHALE);
static_assert(BREATHE(RESPIRATION::RECOVER,false,false)==RESPIRATION::RECOVER);
static_assert(BREATHE(RESPIRATION::EXERT,true,true)==RESPIRATION::STOPPED);
static_assert(BREATHE(RESPIRATION::STOPPED,true,false)==RESPIRATION::STOPPED);
static_assert(U_TRIANGLE[0].b==COMMON_PIVOT && U_TRIANGLE[1].a==COMMON_PIVOT);
static_assert(OXYGEN_TRANSPORT[0]==OXYGEN_STAGE::ATMOSPHERE);
static_assert(OXYGEN_TRANSPORT[5]==OXYGEN_STAGE::TERMINAL_ACCEPTOR);
static_assert(LINK().krebs.tca.nadh==KREBS::SUM().nadh);
static_assert(LINK().krebs.tca.fadh2==KREBS::SUM().fadh2);
static_assert(LINK().krebs.oxaloacetate_regenerated);
static_assert(LINK().oxygen_is_terminal_acceptor && !LINK().tca_directly_consumes_oxygen);
constexpr PIVOT valid{1,{{VERTEX::RESPIRATION,1,1,STATUS::PASS},
    {VERTEX::OXYGEN_TRANSPORT,1,2,STATUS::PASS},
    {VERTEX::KREBS,1,3,STATUS::PASS}},false};
static_assert(STABILIZER(valid)==DECISION::QUALIFIED);
static_assert(STABILIZER({})==DECISION::HOLD);
constexpr bool adversarial() noexcept {
    auto p=valid;
    p.lanes[1].review_id=2;
    if (STABILIZER(p)!=DECISION::HOLD) return false;
    p=valid; p.lanes[2].source_id=0;
    if (STABILIZER(p)!=DECISION::HOLD) return false;
    p=valid; p.lanes[0].status=STATUS::FAIL;
    if (STABILIZER(p)!=DECISION::HOLD) return false;
    p=valid; p.lanes[1].vertex=VERTEX::RESPIRATION;
    if (STABILIZER(p)!=DECISION::HOLD) return false;
    p.stop=true;
    return STABILIZER(p)==DECISION::STOP &&
           FUEL_STABILIZER{p,1,STATUS::PASS}.REVIEW()==DECISION::STOP;
}
static_assert(adversarial());
static_assert(FUEL_STABILIZER{valid,4,STATUS::PASS}.REVIEW()==DECISION::QUALIFIED);
static_assert(FUEL_STABILIZER{valid,0,STATUS::PASS}.REVIEW()==DECISION::HOLD);
static_assert(FUEL_STABILIZER{valid,4,STATUS::UNKNOWN}.REVIEW()==DECISION::HOLD);
}
int main() { return 0; }

namespace {
constexpr auto joined=COMPOSE(valid);
static_assert(joined.turns.numerator==233 && joined.turns.denominator==100);
static_assert(joined.cable.left.vertex==VERTEX::KREBS);
static_assert(joined.cable.right.vertex==VERTEX::RESPIRATION);
static_assert(joined.common_pivot.vertex==VERTEX::OXYGEN_TRANSPORT);
static_assert(REVIEW(joined)==DECISION::QUALIFIED);
constexpr bool tamper() noexcept {
    auto t=joined;
    t.turns.numerator=234;
    if (REVIEW(t)!=DECISION::HOLD) return false;
    t=joined; t.cable.right=t.cable.left;
    if (REVIEW(t)!=DECISION::HOLD) return false;
    t.stop=true;
    return REVIEW(t)==DECISION::STOP;
}
static_assert(tamper());
using Roof=SWE::psychology::roof::ROOF<int,int,int,int>;
constexpr auto avatar=WITH_YO_YO(7,Roof{1,2,3,4,45});
static_assert(avatar.self==7 && avatar.roof.axis==45);
static_assert(avatar.hand.viewer_side==VIEW_SIDE::LEFT);
static_assert(avatar.hand.prop==PROP::YO_YO);
static_assert(PLAY(avatar.hand,true,false).pose==POSE::EXTEND);
static_assert(PLAY(PLAY(avatar.hand,true,false),true,false).pose==POSE::RETURN);
static_assert(PLAY(PLAY(avatar.hand,true,false),true,true).pose==POSE::REST);
static_assert(PLAY(avatar.hand,false,false).pose==POSE::REST);
}
