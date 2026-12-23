// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_STANDARDS.hpp"
namespace PRINTEXAS::STANDARDS::GEOMETRIC_PI {
// Independent Euclidean unit-circle enclosure. For n >= 4,
// n*sin(pi/n) < pi < n*tan(pi/n). Start with the square,
// t=tan(pi/4)=1; halve the angle by t/(1+sqrt(1+t*t)).
// Outward integer rounding, no floating point or transcendental runtime.
inline constexpr U GRID=1000000000ULL;
struct RANGE {U lo{},hi{};};
constexpr U sqrt_floor(U x) noexcept {
 U lo=0,hi=2*GRID;
 while(lo<hi){U m=lo+(hi-lo+1)/2;if(m*m<=x)lo=m;else hi=m-1;}
 return lo;
}
constexpr U ceil_div(U n,U d) noexcept {return n/d+U(n%d!=0);}
constexpr RANGE secant(RANGE t) noexcept {
 U a=GRID*GRID+t.lo*t.lo,b=GRID*GRID+t.hi*t.hi;
 U l=sqrt_floor(a),h=sqrt_floor(b);
 return {l,h+U(h*h!=b)};
}
constexpr bool enclosure(unsigned refinements,RANGE& out) noexcept {
 if(refinements>10)return false;
 RANGE t{GRID,GRID},best{0,4*GRID};U n=4;
 for(unsigned i=0;i<=refinements;++i){
  const auto s=secant(t);
  U lo=n*(t.lo*GRID/s.hi),hi=n*t.hi;
  if(lo>best.lo)best.lo=lo;if(hi<best.hi)best.hi=hi;
  if(best.lo>best.hi)return false;
  if(i<refinements){
   t={t.lo*GRID/(GRID+s.hi),ceil_div(t.hi*GRID,GRID+s.lo)};
   n*=2;
  }
 }
 out=best;return true;
}
// The two enclosures must overlap, but overlap is not a proof of
// either algorithm on its own. Their proofs have distinct foundations.
constexpr bool reconcile(unsigned refinements,U maximum_width,INTERVAL& out) noexcept {
 RANGE g{};INTERVAL p{};
 if(!enclosure(refinements,g)||!pi_bound(maximum_width,p))return false;
 constexpr U lift=SCALE/GRID;
 const S lower=S(g.lo*lift),upper=S(g.hi*lift);
 if(p.lo>upper||p.hi<lower)return false;
 out=p;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
