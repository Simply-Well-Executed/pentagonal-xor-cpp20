#pragma once
// SPDX-License-Identifier: 0BSD
#include "SCALED_INTERVAL_R04.hpp"
namespace milletstoned::lot15 {
struct DerivativeBounds { Interval distance,first,second; };
// Input lengths and radians are exact represented binary64 values.
// Bounded domain and positive distance floor keep intermediates finite.
constexpr bool derivative_bounds(double a,double b,double t,DerivativeBounds& out){
 if(!(a>=1e-6&&a<=1e9&&b>=1e-6&&b<=1e9&&t>=-3.141592653589793&&t<=3.141592653589793))return false;
 Interval s{},c{},h{};
 if(!trig_enclosure(t,true,s)||!trig_enclosure(t,false,c)||!trig_enclosure(t*0.5,true,h))return false;
 // Additional conservative truncation padding; 4^34/34! < 1e-17.
 s=add(s,{-1e-16,1e-16});c=add(c,{-1e-16,1e-16});h=add(h,{-1e-16,1e-16});
 // For subnormal t, half-angle rounding may lose information: reject.
 if(t!=0&&t*0.5*2!=t)return false;
 const Interval ab=mul({a,a},{b,b});
 const auto d=add({a,a},{-b,-b});
 DerivativeBounds z{};
 if(!root_interval(add(mul(d,d),mul(mul({4,4},ab),mul(h,h))),z.distance))return false;
 if(!(z.distance.lo>1e-8*(a+b)))return false;
 if(!divide_positive(mul(ab,s),z.distance,z.first))return false;
 if(!divide_positive(add(mul(ab,c),neg(mul(z.first,z.first))),z.distance,z.second))return false;
 out=z;return true;
}
}
