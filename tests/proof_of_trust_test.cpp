// SPDX-License-Identifier: 0BSD
#include "../shared/IMAGINATION.hpp"
#include "../shared/REASONABLE_GEOMETRY.hpp"
#include "../shared/REJOIYCE.hpp"
namespace P=PROOF_OF_TRUST;
using E=P::EVIDENCE;
constexpr P::SCOPE scope{1,2,3,4,5};
constexpr P::PROOF all{E::VERIFIED,E::VERIFIED,E::VERIFIED,E::VERIFIED,E::VERIFIED,E::VERIFIED,E::VERIFIED,E::VERIFIED,E::VERIFIED};
constexpr P::RECORD record{scope,all,10,20,6,true};
static_assert(P::QUALIFY(record,scope,15)==P::STATUS::VALID);
static_assert(P::QUALIFY(record,{1,2,3,4,6},15)==P::STATUS::DENIED);
static_assert(P::QUALIFY(record,scope,21)==P::STATUS::DENIED);
static_assert(P::QUALIFY(record,scope,9)==P::STATUS::DENIED);
static_assert(P::VALIDATOR({})==P::STATUS::HOLD);
static_assert(P::VALIDATOR({E::INVALID})==P::STATUS::DENIED);
static_assert(!IMAGINATION::EXTERNAL_OPERATION(IMAGINATION::STUDIO,record,scope,15));
static_assert(IMAGINATION::EXTERNAL_OPERATION({IMAGINATION::LOCATION::PRESENT,IMAGINATION::SCENE_DOMAIN::OBSERVATION,false,true},record,scope,15));
static_assert(IMAGINATION::RENDER(IMAGINATION::STUDIO,{PiPiPiPiPi::HAIR::BANTU_KNOTS,PiPiPiPiPi::AESTHETIC::CUTE,PiPiPiPiPi::PRESENTATION::MALE,0,0}).valid);
static_assert(REASONABLE::FORECAST({10,20,REASONABLE::CONFIDENCE::AFFIRMED,true,true},15,12)==REASONABLE::EXPECTATION_ROUTE::SUPPORTED);
static_assert(REASONABLE::FORECAST({10,20,REASONABLE::CONFIDENCE::NULL0,true,true},15,12)==REASONABLE::EXPECTATION_ROUTE::HOLD);
static_assert(REASONABLE::FORECAST({10,20,REASONABLE::CONFIDENCE::AFFIRMED,true,true},20,12)==REASONABLE::EXPECTATION_ROUTE::HOLD);
constexpr bool terminal() noexcept {
    unsigned clean=0;auto f=[&]() noexcept{++clean;};
    swe::REJOIYCE g{f};swe::routing::FOXLOXBOX<2> b;
    g.CLEAN();
    return g.ROUTER(b,{1,2,3}).disposition==swe::routing::DISPOSITION::invalid&&b.SIZE()==0&&clean==1;
}
static_assert(terminal());
int main(){return terminal()?0:1;}
