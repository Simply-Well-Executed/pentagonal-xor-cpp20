// SPDX-License-Identifier: 0BSD
#include "../shared/TIMELINE_NATIVE.hpp"
#include "../shared/REEL_POLITIQUE.hpp"
#include "../shared/HUALAO_GATE.hpp"
namespace R=REEL_POLITIQUE;
constexpr R::EVIDENCE past{R::CHAMBER::HOUSE,R::CLAIM::OBSERVATION,99,true,true,true,true};
constexpr R::EVIDENCE present{R::CHAMBER::SENATE,R::CLAIM::ATTRIBUTED_STATEMENT,100,true,true,true,true};
constexpr R::EVIDENCE future{R::CHAMBER::SENATE,R::CLAIM::OBSERVATION,101,true,true,true,true};
static_assert(R::NORP(past,100)==R::ROUTE::VALID);
static_assert(R::NORP(present,100)==R::ROUTE::VALID);
static_assert(R::NORP(future,100)==R::ROUTE::DEADHOLE);
static_assert(R::NORP({},100)==R::ROUTE::HOLD);
constexpr auto change(R::EVIDENCE e,R::CLAIM c) noexcept {e.claim=c;return e;}
static_assert(R::NORP(change(past,R::CLAIM::PRIVATE_INTENTION),100)==R::ROUTE::DEADHOLE);
static_assert(R::NORP(change(past,R::CLAIM::CERTAIN_FUTURE),100)==R::ROUTE::DEADHOLE);
static_assert(R::NORP(change(past,R::CLAIM::CONDITIONAL_SCENARIO),100)==R::ROUTE::DEADHOLE);
static_assert(R::NORP(change(past,R::CLAIM::RECORDED_SCHEDULE),100)==R::ROUTE::VALID);
constexpr bool short_circuit() noexcept {
    unsigned calls=0;
    const bool v=COMMON_LAW::ALL([]() noexcept{return false;},[&]() noexcept{++calls;return true;});
    return !v && calls==0;
}
static_assert(short_circuit());
// All 16 combinations of four known axes; missing evidence is HOLD.
constexpr bool reasonable_matrix() noexcept {
    using namespace REASONABLE;
    for(unsigned i=0;i<16;++i){
        const bool e=(i&1)!=0,p=(i&2)!=0,l=(i&4)!=0,t=(i&8)!=0;
        const auto expected=(!l||!t)?STATUS::PSYCHOTIC:(e&&p?STATUS::VALID:STATUS::HOLD);
        if(FOLD_4D({e,p,l,t,true,true})!=expected)return false;
    }
    return true;
}
static_assert(reasonable_matrix());
static_assert(REASONABLE::FOLD_4D({true,true,true,false,false,true})==REASONABLE::STATUS::HOLD);
static_assert(REASONABLE::FOLD_4D({true,true,false,true,true,false})==REASONABLE::STATUS::HOLD);
constexpr auto unknown_clock=[]() constexpr {auto e=future;e.CLOCK_QUALIFIED=false;return e;}();
static_assert(R::NORP(unknown_clock,100)==R::ROUTE::HOLD);
int main(){
#if defined(_WIN32) && defined(_MSC_VER)
    const auto now=TIMELINE::PRESENT();
    if(now==0 || TIMELINE::BOOLEANS(now,now)) return 1;
#endif
    return short_circuit() && reasonable_matrix()?0:1;
}
