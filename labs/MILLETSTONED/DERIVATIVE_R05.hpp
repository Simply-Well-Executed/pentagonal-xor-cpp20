#pragma once
// SPDX-License-Identifier: 0BSD
#include "ELEMENTARY_R05.hpp"
#include "SCALED_INTERVAL_R04.hpp"
namespace milletstoned::lot16 {
struct Bounds {Interval distance,first,second;};
constexpr bool derivative_r05(double a,double b,double t,Bounds& out){
 if(!(a>=1e-6&&a<=1e9&&b>=1e-6&&b<=1e9&&t>=-3.142&&t<=3.142))return false;
 if(t*0.5*2!=t)return false;
 Interval s{},c{},h{};
 if(!trig_r05(t,true,s)||!trig_r05(t,false,c)||!trig_r05(t*0.5,true,h))return false;
 const auto ab=mul({a,a},{b,b}),d=add({a,a},{-b,-b});
 Bounds z{};
 if(!lot15::root_interval(add(square(d),mul(mul({4,4},ab),square(h))),z.distance))return false;
 if(!(z.distance.lo>1e-8*(a+b)))return false;
 if(!lot15::divide_positive(mul(ab,s),z.distance,z.first))return false;
 if(!lot15::divide_positive(add(mul(ab,c),neg(square(z.first))),z.distance,z.second))return false;
 out=z;return true;
}
}
