// SPDX-License-Identifier: 0BSD
#include "../shared/COLLEGE_HOMEWORK_AKA_DIRECTED_DISCOVERY.hpp"
namespace {
using namespace SWE::directed_discovery;
constexpr OPERAND arr[4]={{2,3,30,1},{0,1,10,2},{3,4,40,3},{1,2,20,4}};
constexpr auto order=YIN(arr);
static_assert(order.status==STATUS::PASS&&order.canonical[0].value==10&&order.wait[2]==3);
constexpr OPERAND dup[4]={{0,1,0,1},{0,2,0,2},{2,3,0,3},{3,4,0,4}};
static_assert(YIN(dup).status==STATUS::HOLD);
static_assert(YANG(-5).negative&&YANG(-5).magnitude==5);
static_assert(YANG(-9223372036854775807LL-1).magnitude==9223372036854775808ULL);
static_assert(POLITICS(STATUS::PASS,STATUS::PASS,false)==STATUS::HOLD);
static_assert(POLITICS(STATUS::PASS,STATUS::CONFLICT,true)==STATUS::CONFLICT);
constexpr AIRGAP clock{{{1,1,100,10}},{{1,1,100,35}}};
constexpr auto m=MEASURE(clock,1,swe::deca_sigma::run(2.0),true);
static_assert(m.status==STATUS::PASS&&m.elapsed_seconds.numerator==1&&m.elapsed_seconds.denominator==4);
static_assert(MEASURE(clock,1,swe::deca_sigma::run(2.0),false).status==STATUS::HOLD);
static_assert(MEASURE({},1,swe::deca_sigma::run(2.0),true).status==STATUS::HOLD);
static_assert(FORECAST({1,20,80,0,1}).time.numerator==100);
static_assert(FORECAST({9,20,80,0,1}).time.numerator==332);
static_assert(FORECAST({9,20,80,0,1}).time.denominator==9);
static_assert(FORECAST({4097,20,80,0,1}).status==STATUS::PASS);
static_assert(FORECAST({0,20,80,0,1}).status==STATUS::HOLD);
static_assert(FORECAST({MAX,20,80,0,1}).status==STATUS::HOLD);
constexpr bool grid() noexcept {
    // Check all positive counts through 4096, without expensive GCD on each.
    for(U n=1;n<=HOMEWORK_GRID_END;++n) {
        const U d=n*(20+(n-1))+80;
        if(!d||d<100)return false;
    }
    return true;
}
static_assert(grid());
static_assert(GUARD_SHARE(LARGE).denominator==2&&GUARD_SHARE(SMALL).denominator==3);
static_assert(WORD_RATIO(SMALL).denominator==4);
static_assert(SQUARE(3).valid&&SQUARE(3).area==18&&SQUARE(3).left.x==-3&&SQUARE(3).right.x==3);
static_assert(!SQUARE(0).valid&&TDM(12,24).denominator==2);
}
int main(){return 0;}
