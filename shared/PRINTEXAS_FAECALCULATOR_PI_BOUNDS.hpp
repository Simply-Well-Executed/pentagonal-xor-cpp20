// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_FAECALCULATOR.hpp"
namespace PRINTEXAS::FAECALCULATOR::PI_BOUNDS {
// Machin identity: pi=16 atan(1/5)-4 atan(1/239).
// Integer outward rounding on a fixed rational grid, not floating point.
// Every partial sum is enclosed; the first omitted alternating term
// bounds the remainder. No unbounded iteration or overflow fallback.
using S=long long;
inline constexpr U SCALE=1000000000000ULL;
struct INTERVAL {S lo{},hi{};};
constexpr bool atan_reciprocal(U q,unsigned terms,INTERVAL& out) noexcept {
 if((q!=5&&q!=239)||!terms||terms>(q==5?9u:3u))return false;
 U power=q;const U square=q*q;INTERVAL a{};
 for(unsigned k=0;k<=terms;++k){
  const U odd=2ULL*k+1;
  if(power>~U{0}/odd)return false;
  const U den=power*odd;
  const S l=static_cast<S>(SCALE/den),h=l+S(SCALE%den!=0);
  if(k==terms){if(k%2)a.lo-=h;else a.hi+=h;break;}
  if(k%2){a.lo-=h;a.hi-=l;}else{a.lo+=l;a.hi+=h;}
  if(power>~U{0}/square)return false;
  power*=square;
 }
 out=a;return true;
}
constexpr bool bound(unsigned steps,INTERVAL& out) noexcept {
 if(!steps||steps>9)return false;
 INTERVAL best{0,4*static_cast<S>(SCALE)};
 for(unsigned i=1;i<=steps;++i){
  INTERVAL a{},b{};
  if(!atan_reciprocal(5,i,a)||!atan_reciprocal(239,i<3?i:3,b))return false;
  const S lo=16*a.lo-4*b.hi,hi=16*a.hi-4*b.lo;
  if(lo>best.lo)best.lo=lo;if(hi<best.hi)best.hi=hi;
  if(best.lo>best.hi)return false;
 }
 out=best;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
