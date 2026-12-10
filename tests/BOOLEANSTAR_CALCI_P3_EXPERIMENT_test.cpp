// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_CALCI_P3_EXPERIMENT.hpp"
namespace C=BOOLEANSTAR::CALCI;
namespace E=C::P3Experiment;
constexpr bool qualify() noexcept {
    if(!E::geometry()||!C::equal(E::v,{1,4,true}))return false;
    E::Receipt r{};
    constexpr E::Element x{{1,1,true},{1,4,true}};
    if(E::invert(x,E::circular,r)!=E::State::exact||
       !C::equal(r.det,{17,16,true})||
       !E::equal(r.inverse,{{16,17,true},{-4,17,true}}))return false;
    if(E::invert(x,E::p_squared,r)!=E::State::exact||
       !C::equal(r.det,{7,16,true})||
       !E::equal(r.inverse,{{16,7,true},{-4,7,true}}))return false;
    if(E::invert(x,E::v_squared,r)!=E::State::exact||
       !C::equal(r.det,{255,256,true}))return false;
    if(E::invert({{3,1,true},{1,1,true}},E::p_squared,r)!=E::State::singular)return false;
    if(E::invert(x,C::bad(),r)!=E::State::invalid)return false;
    if(E::invert({{C::limit,1,true},{0,1,true}},E::circular,r)!=E::State::hold)return false;
    for(unsigned mask=0;mask<16;++mask){
        bool a=(mask&1)!=0,b=(mask&2)!=0,c=(mask&4)!=0,d=(mask&8)!=0;
        if(E::admit(a,b,c,d)!=(mask==7))return false;
    }
    return !E::evidence_projection({-1,4,true})&&
           !E::evidence_projection(E::zero)&&
           E::evidence_projection(E::one)&&!E::evidence_projection(C::bad());
}
static_assert(qualify());
int main(){return qualify()?0:1;}
