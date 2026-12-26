#pragma once
// SPDX-License-Identifier: 0BSD
#include "THERMITE_PROPERTIES_R15.hpp"
namespace milletstoned::lot27 {
namespace O=lot26; namespace T=lot25; using U=O::U;
struct Dimension {int mass,length,time,temperature;};
constexpr Dimension mul(Dimension a,Dimension b){return {a.mass+b.mass,a.length+b.length,a.time+b.time,a.temperature+b.temperature};}
constexpr bool same(Dimension a,Dimension b){return a.mass==b.mass&&a.length==b.length&&a.time==b.time&&a.temperature==b.temperature;}
inline constexpr Dimension energy{1,2,-2,0},conductance{1,2,-3,-1},temperature{0,0,0,1},duration{0,0,1,0};
static_assert(same(mul(mul(conductance,temperature),duration),energy));
// Independently cancel unit denominator before multiplying to avoid false overflow.
constexpr bool heat(const O::Transfer& t,T::Ratio& out){
 if(!T::temperature(t.hot_mk)||!T::temperature(t.cold_mk)||t.hot_mk<t.cold_mk||
 t.conductance_mw_per_k>T::LIMIT||t.duration_ms>T::LIMIT)return false;
 U a[]={t.hot_mk-t.cold_mk,t.conductance_mw_per_k,t.duration_ms},d=1000000,n=1;
 for(auto& x:a){const U g=O::gcd(x,d);x/=g;d/=g;}
 for(auto x:a){if(x&&n>~0ULL/x)return false;n*=x;}
 out={n,d};return true;
}
constexpr bool boundary(const T::Request& r,const T::Result& z){
 if(!O::oracle(r,z))return false;
 int cmp=0;if(!O::compare(z.performance,z.carnot,cmp)||cmp>0)return false;
 return (cmp==0)==(z.entropy_mj_per_mk.n==0);
}
inline constexpr bool RELEASE_HOLD=true;
}
