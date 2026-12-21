#pragma once
// SPDX-License-Identifier: 0BSD
#include "LERONZ_EQUADOX_R09.hpp"
namespace milletstoned::lot20::leronz_equadox {
// Neutron lane: independently assemble Cartesian chord and its derivatives.
// Shares elementary enclosures with CALCI; not a fully independent FP proof.
constexpr bool neutron(const Request& r,lot16::Bounds& out){
 using namespace lot16;
 if(!(r.a>=1e-6&&r.a<=1e9&&r.b>=1e-6&&r.b<=1e9&&r.theta>=-3.142&&r.theta<=3.142))return false;
 Interval s{},c{};
 if(!trig_r05(r.theta,true,s)||!trig_r05(r.theta,false,c))return false;
 const Interval a{r.a,r.a},b{r.b,r.b};
 const auto x=add(a,neg(mul(b,c))),y=mul(b,s);
 const auto dx=y,dy=mul(b,c),ddx=dy,ddy=neg(y);
 Bounds z{};
 if(!lot15::root_interval(add(square(x),square(y)),z.distance)||!(z.distance.lo>1e-8*(r.a+r.b)))return false;
 if(!lot15::divide_positive(add(mul(x,dx),mul(y,dy)),z.distance,z.first))return false;
 const auto numerator=add(add(square(dx),square(dy)),add(mul(x,ddx),mul(y,ddy)));
 if(!lot15::divide_positive(add(numerator,neg(square(z.first))),z.distance,z.second))return false;
 out=z;return true;
}
constexpr bool overlap(lot14::Interval a,lot14::Interval b){return a.lo<=a.hi&&b.lo<=b.hi&&a.lo<=b.hi&&b.lo<=a.hi;}
constexpr bool valence(const lot16::Bounds& a,const lot16::Bounds& b){
 return overlap(a.distance,b.distance)&&overlap(a.first,b.first)&&overlap(a.second,b.second);
}
}
