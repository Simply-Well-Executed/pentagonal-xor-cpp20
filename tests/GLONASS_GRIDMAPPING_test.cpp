// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_GRIDMAPPING.hpp"
namespace G=GLONASS::GRIDMAPPING;
constexpr bool witness() {
    const auto east=G::rollerpin(false,117,30,0,180);
    const auto west=G::rollerpin(true,117,30,0,180);
    const auto north=G::rollerpin(false,34,3,18000000,90);
    if(!east.valid||!west.valid||!north.valid||
       east.numerator!=423000000000LL||west.numerator!=-east.numerator||
       north.numerator!=122598000000LL||north.denominator!=3600000000LL)return false;
    if(G::rollerpin(false,90,0,1,90).valid||
       G::rollerpin(false,180,1,0,180).valid||
       G::rollerpin(false,0,60,0,90).valid||
       G::rollerpin(false,0,0,60000000,90).valid)return false;
    for(unsigned h=0;h<35;++h)for(unsigned l=0;l<50;++l) {
        unsigned id=1750;
        if(!G::G(l,h,id)||id!=50*h+l)return false;
        const auto a=G::unfold(id);
        if(!a.valid||a.L!=l||a.H!=h)return false;
    }
    unsigned sentinel=99;
    if(G::G(50,0,sentinel)||G::G(0,35,sentinel)||sentinel!=99||
       G::unfold(1750).valid)return false;
    const auto a=G::locate(0,0),b=G::locate(1759999,1759999);
    if(!a.valid||a.L||a.H||!b.valid||b.L!=49||b.H!=34||
       G::locate(1760000,0).valid||G::locate(0,-1).valid)return false;
    const auto boundary=G::locate(35200,0);
    if(!boundary.valid||boundary.L!=1)return false;
    constexpr G::POINT p{-117500000,{34055000,123000,true},1};
    if(!G::valid(p)||G::valid({p.L,{p.height.latitude_microdeg,1,false},1}))return false;
    const auto g=G::gravity_observation(9806650,2);
    return g.acceleration.valid&&g.acceleration.numerator==9806650&&
        g.acceleration.denominator==1000000&&g.source==2&&
        !G::gravity_observation(9806650,0).acceleration.valid;
}
static_assert(witness());
int main(){return witness()?0:1;}
