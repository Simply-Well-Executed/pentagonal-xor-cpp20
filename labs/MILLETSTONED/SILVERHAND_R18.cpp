// SPDX-License-Identifier: 0BSD
#include "PCMR_LADDERDI_R18.hpp"
namespace L=milletstoned::lot29;
int main(){
 L::Ladder x{};
 for(unsigned p=1;p<=150;++p){
 const bool ok=L::build(150,p,x);
 if(ok!=(p>=2))return 1;
 if(ok&&!L::witness(x,150,p))return 2;
 }
 if(!L::build(150,30,x)||x.zones!=5)return 3;
 ++x.station_mm[2];if(L::witness(x,150,30))return 4;
 L::Phase p{300000,100,10};L::Temporal s{};
 if(!L::observe(p,{300000,1,true,true},s)||s.complete)return 5;
 if(!L::observe(p,{300100,10,true,true},s)||s.complete)return 6;
 if(!L::observe(p,{299900,11,true,true},s)||!s.complete)return 7;
 if(L::observe(p,{300000,11,true,true},s)||!s.complete)return 8;
 if(!L::observe(p,{300000,12,false,true},s)||s.complete||s.in_band)return 9;
 if(!L::observe(p,{300000,13,true,true},s)||s.complete)return 10;
 if(!L::observe(p,{300000,23,true,true},s)||!s.complete)return 11;
 L::K::Layer layer{{400,1},{1,1000},{1,100}};
 L::Flux f{};if(!L::flux(layer,{310000,1,true,true},{300000,1,true,true},f)||f.reverse||!L::K::O::equal(f.watts,{400,1}))return 12;
 if(!L::flux(layer,{300000,1,true,true},{310000,1,true,true},f)||!f.reverse)return 13;
 if(L::flux(layer,{300000,1,true,true},{310000,2,true,true},f))return 14;
 return 0;
}
