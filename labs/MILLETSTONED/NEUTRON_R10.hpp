#pragma once
// SPDX-License-Identifier: 0BSD
#include "CALCU_INDEPENDENT_R09.hpp"
namespace milletstoned::lot21 {
using lot14::Interval;
// Direct term recurrence, independent of CALCI Horner coefficients.
// Shared outward arithmetic remains a common dependency.
constexpr bool series(double x,bool sine,Interval& out){
 if(!(x>=-3.142&&x<=3.142))return false;
 Interval term=sine?Interval{x,x}:Interval{1,1},sum=term;
 const auto z=lot14::mul({x,x},{x,x});
 for(int k=1;k<=20;++k){
 term=lot14::divpos(lot14::neg(lot14::mul(term,z)),sine?(2*k)*(2*k+1):(2*k-1)*(2*k));
 sum=lot14::add(sum,term);
 }
 Interval rem{1,1};
 for(int k=1;k<=(sine?43:42);++k)rem=lot14::divpos(lot14::mul(rem,{4,4}),k);
 out=lot14::add(sum,{-rem.hi,rem.hi});return true;
}
// Independent normalized Newton upper bound, lower via x/upper.
// Uses outward padding and intersects valid bounds; no bisection.
constexpr bool root_scalar(double x,Interval& out){
 if(!(x>=0&&x<=1e300))return false;
 if(x==0){out={0,0};return true;}
 double scale=1;
 while(x<1){x*=4;scale*=0.5;}
 while(x>=4){x*=0.25;scale*=2;}
 double lo=1,hi=2;
 for(int i=0;i<12;++i){
 const auto q=lot14::widen(x/hi,x/hi);
 const auto n=lot14::divpos(lot14::add({hi,hi},q),2);
 hi=lot14::min2(hi,n.hi);
 lo=lot14::max2(lo,lot14::widen(x/hi,x/hi).lo);
 }
 out=lot14::widen(lo*scale,hi*scale);return true;
}
constexpr bool root(Interval a,Interval& out){
 Interval l{},h{};
 if(!(a.lo<=a.hi&&a.hi>=0)||!root_scalar(lot14::max2(0,a.lo),l)||!root_scalar(a.hi,h))return false;
 out={lot14::max2(0,l.lo),h.hi};return true;
}
constexpr bool neutron(const lot20::Request& r,lot16::Bounds& out){
 using namespace lot14;
 if(!(r.a>=1e-6&&r.a<=1e9&&r.b>=1e-6&&r.b<=1e9))return false;
 Interval s{},c{};if(!series(r.theta,true,s)||!series(r.theta,false,c))return false;
 const Interval a{r.a,r.a},b{r.b,r.b};
 const auto x=add(a,neg(mul(b,c))),y=mul(b,s),dy=mul(b,c);
 lot16::Bounds z{};
 if(!root(add(lot16::square(x),lot16::square(y)),z.distance)||!(z.distance.lo>1e-8*(r.a+r.b)))return false;
 if(!lot15::divide_positive(add(mul(x,y),mul(y,dy)),z.distance,z.first))return false;
 const auto n=add(add(lot16::square(y),lot16::square(dy)),add(mul(x,dy),neg(lot16::square(y))));
 if(!lot15::divide_positive(add(n,neg(lot16::square(z.first))),z.distance,z.second))return false;
 out=z;return true;
}
}
