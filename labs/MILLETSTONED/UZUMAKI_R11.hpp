#pragma once
// SPDX-License-Identifier: 0BSD
#include "FIXTULASTAR_R11.hpp"
#include "../../shared/BOOLEANSTAR.hpp"
namespace milletstoned::lot22 {
namespace B=swe::geometry::booleanstar;
constexpr bool qualified(const Model& m){
 if(!valid(m))return false;
 for(unsigned i=0;i<5;++i){
 const auto r=B::evaluate(B::OP::AND,m.stars[i].p.qualified,m.stars[i].q.qualified);
 if(r.status!=B::STATUS::READY||!r.value)return false;
 }
 return true;
}
struct Point {lot14::Interval x{},y{};};
struct Coordinates {Point points[5]{};unsigned step{};};
namespace leronz_equadox {
constexpr bool coordinates(const Model& m,unsigned step,Coordinates& out){
 using namespace lot14;
 if(!qualified(m)||step>99)return false;
 Coordinates z{};z.step=step;
 constexpr Interval pi{3.141592653589793,3.141592653589794};
 for(unsigned i=0;i<5;++i){
 auto a=add({double(step),double(step)},divpos(mul(pi,{double(2*i),double(2*i)}),5));
 const auto turn=mul(pi,{2,2});
 while(a.lo>pi.hi)a=add(a,neg(turn));
 // Midpoint evaluation plus Lipschitz bound for angle uncertainty.
 const double mid=(a.lo+a.hi)*0.5;
 const double err=2*max2(absval(mid-a.lo),absval(a.hi-mid))+1e-14;
 Interval s{},c{},ns{},nc{},ss{},cc{};
 if(!lot16::trig_r05(mid,true,s)||!lot16::trig_r05(mid,false,c)||!lot21::series(mid,true,ns)||!lot21::series(mid,false,nc))return false;
 if(!lot21::intersect(s,ns,ss)||!lot21::intersect(c,nc,cc))return false;
 const auto radius=divpos({double(step+1),double(step+1)},100);
 z.points[i]={mul(radius,add(cc,{-err,err})),mul(radius,add(ss,{-err,err}))};
 }
 out=z;return true;
}
}
}
