// SPDX-License-Identifier: 0BSD
#include "../include/PHYSIOLOGY_THYROID_REGULATION.hpp"
namespace H=BOOLEANSTAR::CALCI::THEORYGON::THYROID;
using H::STATE;using H::RESPONSE;
constexpr H::CENTRIX sample(H::U64 tick,H::U64 demand,unsigned active=0) noexcept {
    return {tick,demand,128,128,1,1,active,128,true};
}
int main(){
    // Independent fixed-demand convergence oracle: signed distance.
    // All 129 initial states x 129 demands x 3 deadbands, 129 observations.
    for(unsigned band=0;band<3;++band)
    for(unsigned start=0;start<=128;++start)
    for(unsigned demand=0;demand<=128;++demand){
        H::CONTROLLER c({band,4,3});int previous=int(start);
        for(unsigned tick=1;tick<=129;++tick){
            auto r=c.observe(sample(tick,demand,unsigned(previous)));
            int delta=int(demand)-previous;
            int distance=delta<0?-delta:delta;
            int expected=previous;
            if(distance>int(band))expected+=delta<0?-(distance<4?distance:4):(distance<4?distance:4);
            if(r.state!=STATE::EXACT||r.recommendation!=unsigned(expected)||r.latched||r.reversals)return 1;
            previous=expected;
        }
        int error=previous-int(demand);
        if(error>int(band)||error< -int(band))return 2;
    }
    // Resource ceilings checked independently by enumerating feasible additions.
    for(unsigned active=0;active<=128;++active)
    for(unsigned free=0;free<=16;++free)
    for(unsigned credits=0;credits<=16;++credits){
        H::CONTROLLER c({0,128,3});
        auto x=sample(1,~0ULL,active);
        x.free_units=free;x.available_credits=credits;x.units_per_task=3;x.credits_per_task=2;
        unsigned feasible=0;
        for(unsigned n=0;n<=128-active;++n)
            if(n*3<=free&&n*2<=credits)feasible=n;
        auto r=c.observe(x);
        if(r.state!=STATE::EXACT||r.ceiling!=active+feasible||
           r.recommendation!=r.ceiling||!r.saturated)return 3;
    }
    // Hysteresis: +/-2 around a fixed recommendation does not chatter.
    H::CONTROLLER quiet({2,4,3});
    for(unsigned i=1;i<=256;++i){
        auto r=quiet.observe(sample(i,i%2?62:66,64));
        if(r.recommendation!=64||r.reversals||r.response!=RESPONSE::EQUILIBRIUM)return 4;
    }
    // Alternating high/low demand creates three reversals and latches.
    H::CONTROLLER oscillating({0,4,3});
    constexpr unsigned expected[]{68,64,68,64,64,60};
    constexpr unsigned demands[]{128,0,128,64,128,60};
    for(unsigned i=0;i<6;++i){
        auto r=oscillating.observe(sample(i+1,demands[i],64));
        if(r.recommendation!=expected[i]||r.latched!=(i>=3)||
           r.state!=(i>=3?STATE::OSCILLATION:STATE::EXACT))return 5;
    }
    if(oscillating.reset(false)||!oscillating.reset(true)||
       oscillating.observe(sample(6,128)).state!=STATE::STALE)return 6;
    auto r=oscillating.observe(sample(7,128));
    if(r.latched||r.recommendation!=64||r.reversals)return 7;
    // Sudden loss of free capacity overrides slew/deadband.
    H::CONTROLLER shock({2,4,3});
    if(shock.observe(sample(1,128,124)).recommendation!=128)return 8;
    auto x=sample(2,128,12);x.free_units=0;
    r=shock.observe(x);
    if(r.ceiling!=12||r.recommendation!=12)return 9;
    x.tick=3;x.verified=false;
    if(shock.observe(x).state!=STATE::INVALID)return 10;
    x.verified=true;x.units_per_task=0;
    if(shock.observe(x).state!=STATE::INVALID)return 11;
    x.units_per_task=1;
    if(shock.observe(x).state!=STATE::EXACT)return 12;
    H::CONTROLLER bad({0,0,3});
    if(bad.observe(sample(1,128)).state!=STATE::INVALID)return 13;
    H::CONTROLLER wide({0,128,3});
    x=sample(1,~0ULL);x.free_units=~0ULL;x.available_credits=~0ULL;
    if(wide.observe(x).recommendation!=128)return 14;
    return 0;
}
