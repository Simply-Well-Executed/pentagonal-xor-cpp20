// SPDX-License-Identifier: 0BSD
#include "../shared/FORECASTING.hpp"
namespace {
using namespace SWE::forecasting;
constexpr SOURCE x{10,{-6,-3},ORIGIN::OBSERVED};
constexpr SOURCE y{11,{4,4},ORIGIN::OBSERVED};
constexpr auto center=FORECASTING(x,y,42,2);
static_assert(center.valid && center.selected==0);
static_assert(center.z.twice.x==-2 && center.z.twice.y==1);
static_assert(center.z.origin==ORIGIN::FORECAST && center.z.id==42);
static_assert(PROJECT(x).twice.x==-12 && PROJECT(x).origin==ORIGIN::OBSERVED);
constexpr DISPLAY occupied[]={{25,{-2,1},ORIGIN::OBSERVED}};
constexpr auto shifted=FORECASTING(x,y,42,2,occupied,1);
static_assert(shifted.valid && shifted.selected==1 && shifted.z.twice.x==2);
static_assert(shifted.trace[1].score==16 && shifted.trace[3].score==16);
static_assert(!FORECASTING(x,y,10,2).valid);
static_assert(!FORECASTING(x,x,42,2).valid);
static_assert(!FORECASTING(x,y,42,0).valid);
static_assert(!FORECASTING(x,y,42,101).valid);
static_assert(!FORECASTING(x,y,42,2,nullptr,1).valid);
static_assert(!FORECASTING({10,{1001,0},ORIGIN::OBSERVED},y,42,2).valid);
static_assert(!FORECASTING({10,{0,0},ORIGIN::FORECAST},y,42,2).valid);
constexpr bool all_blocked() noexcept {
    DISPLAY taken[9]{};
    for(unsigned i=0;i<9;++i) taken[i]={100ULL+i,center.trace[i].twice,ORIGIN::OBSERVED};
    return !FORECASTING(x,y,42,2,taken,9).valid;
}
static_assert(all_blocked());
constexpr auto bound=FORECASTING({1,{1000,1000},ORIGIN::OBSERVED},
    {2,{999,1000},ORIGIN::OBSERVED},3,1);
static_assert(bound.valid && !bound.trace[1].available);
static_assert(center.trace[8].eye==ARTISM::EYE::REVIEW);
static_assert(center.x.id==10 && center.y.id==11);
}
int main(){return 0;}
