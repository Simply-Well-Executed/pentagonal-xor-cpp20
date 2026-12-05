// SPDX-License-Identifier: 0BSD
#include "../shared/RESPIRATION_LAB.hpp"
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
