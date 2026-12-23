// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_ANENA.hpp"
#include "PRINTEXAS_STANDARDS_SLICE_OF_PIE.hpp"
namespace PRINTEXAS::anena::PI_REVIEW {
namespace M=PRINTEXAS::STANDARDS;
namespace G=M::SLICE_OF_PIE;
inline constexpr U SCALE=1000000000000ULL;
inline constexpr U DECIMALS=100000;
struct INTERVAL {S lo{},hi{};};
// Independent arctangent addition identity:
// atan(1/2)+atan(1/3)=pi/4 (positive angles, tangent of sum = 1).
// Alternating series with directed integer rounding and next-term bound.
// Fixed term counts bound every power and denominator below uint64 max.
constexpr bool atan_alt(U q,INTERVAL& out) noexcept {
 if(q!=2&&q!=3)return false;
 const unsigned terms=q==2?20:13;
 U power=q;INTERVAL a{};
 for(unsigned k=0;k<=terms;++k){
  const U d=power*(2*k+1ULL);
  const S l=S(SCALE/d),h=l+S(SCALE%d!=0);
  if(k==terms){if(k%2)a.lo-=h;else a.hi+=h;break;}
  if(k%2){a.lo-=h;a.hi-=l;}else{a.lo+=l;a.hi+=h;}
  power*=q*q;
 }
 out=a;return true;
}
constexpr bool alternate(INTERVAL& out) noexcept {
 INTERVAL a{},b{};
 if(!atan_alt(2,a)||!atan_alt(3,b))return false;
 out={4*(a.lo+b.lo),4*(a.hi+b.hi)};return true;
}
struct REFERENCE {
 M::INTERVAL machin{};INTERVAL alternative{};G::CERTIFICATE area{};U rounded{};
};
// Independently enclose pi by Machin, alternate arctangent, and disk area.
// All three must certify the same five-decimal result. No supplied pi value.
inline bool reference(REFERENCE& out) noexcept {
 REFERENCE c{};G::RESULT g{};U a=0,b=0,x=0,y=0;
 if(!M::pi_bound(192,c.machin)||!alternate(c.alternative)||
    !G::compute(G::MAX_GRID,g))return false;
 constexpr S lift=S(M::SCALE/SCALE);
 if(c.machin.lo>c.alternative.hi*lift||c.machin.hi<c.alternative.lo*lift)return false;
 if(!G::round_odd(U(c.machin.lo),M::SCALE/DECIMALS,a)||
    !G::round_odd(U(c.machin.hi),M::SCALE/DECIMALS,b)||
    !G::round_odd(U(c.alternative.lo),SCALE/DECIMALS,x)||
    !G::round_odd(U(c.alternative.hi),SCALE/DECIMALS,y)||
    a!=b||a!=x||a!=y||a!=g.rounded)return false;
 c.area=g.area;c.rounded=a;out=c;return true;
}
enum class STATE:unsigned {HOLD,ROUNDED_MATCH,ROUNDED_MISMATCH};
struct REPORT {REFERENCE reference{};REDUX::Ratio candidate{};U candidate_rounded{};STATE state{};};
// A rounded match is limited to five decimals; no rational is exactly pi.
// Neither a match nor an interval certificate authorizes flight or release.
inline bool qualify(const ZED_FRAME& frame,REPORT& out) noexcept {
 REPORT r{};CALCI_TRACE t{};
 if(!calci(frame,t)||!calcu(frame,t,r.candidate)||!reference(r.reference))return false;
 if(r.candidate.numerator>~U{0}/DECIMALS||
    !G::round_odd(r.candidate.numerator*DECIMALS,r.candidate.denominator,r.candidate_rounded))return false;
 r.state=r.candidate_rounded==r.reference.rounded?STATE::ROUNDED_MATCH:STATE::ROUNDED_MISMATCH;
 out=r;return true;
}
inline constexpr bool EXACT_FASTPI_EQUALS_PI=false;
inline constexpr bool FLIGHT_AUTHORIZED=false;
inline constexpr bool RELEASE_HOLD=true;
}
