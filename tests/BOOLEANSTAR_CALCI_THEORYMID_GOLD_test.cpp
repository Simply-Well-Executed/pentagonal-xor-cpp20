// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_CALCI_GOLD_PREFLIGHT.hpp"
namespace T=BOOLEANSTAR::CALCI::THEORYMID;
namespace I=T::Integrated;
namespace P=T::Preflight;
namespace G=BOOLEANSTAR::CALCI::GOLD;
int main(){
    constexpr T::Point origin{{1,2,true},{-2,3,true},{3,4,true}};
    constexpr G::U weights[]{1,2,2,3,4,6,8};
    constexpr G::U chain[]{3,6,12,24,48};
    constexpr G::U dense[]{1,1,1,1,1,1,1,1};
    constexpr G::U parity[]{6,10,14,18,22};
    constexpr G::U collision[]{99,100,101,102};
    int expected[17]{};
    for(auto a:weights){--expected[a];++expected[2*a];}
    unsigned routes=0;
    for(unsigned d=1;d<=5;++d)for(unsigned k=0;k<(1u<<(2*d));++k){
        T::Route route{k,d};I::Receipt x{};
        if(I::run(weights,7,route,origin,x)!=G::Status::exact)return 1;
        unsigned pos=0;
        for(unsigned e=1;e<=16;++e)if(expected[e]){
            if(pos>=x.canonical.count||x.canonical.terms[pos].exponent!=e||
               x.canonical.terms[pos].multiplicity!=expected[e])return 2;
            ++pos;
        }
        if(pos!=x.canonical.count||x.geometry.route.code!=k||x.geometry.route.depth!=d)return 3;
        auto a=P::subset(chain,5,69,route,origin);
        auto b=P::subset(dense,8,4,route,origin);
        auto c=P::subset(parity,5,35,route,origin);
        auto h=P::subset(parity,5,2,route,origin);
        auto f=P::subset(collision,4,201,route,origin,true);
        if(a.state!=P::State::exact||a.count!=1||!a.symbolic_complete||
           b.state!=P::State::exact||b.count!=70||
           c.state!=P::State::unsat||h.state!=P::State::hold||
           f.state!=P::State::exact||f.count!=2||f.enumeration_nodes!=16)return 4;
        ++routes;
    }
    constexpr G::U zero[]{0,0};
    auto z=P::subset(zero,2,0,{0,1},origin);
    if(z.state!=P::State::exact||z.count!=4||z.symbolic_complete)return 5;
    return routes==1364?0:6;
}
