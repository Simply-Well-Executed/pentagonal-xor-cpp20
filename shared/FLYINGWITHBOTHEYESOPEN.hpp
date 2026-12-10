// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_AVIATOR_TAXI.hpp"
// Abstract game-state evidence gate; not an operational aviation decision aid.
namespace GLONASS::FLYINGWITHBOTHEYESOPEN {
namespace T=AVIATOR::TAXI;
using T::U;using T::I;using T::VECTOR464;
enum class RESULT:unsigned { HOLD=1, WITHIN, BOUNDARY, OUTSIDE, CONTRADICTION };
struct MERCURY {
 U deviation{},uncertainty{},tolerance{};
};
constexpr RESULT MINIMA(MERCURY m) noexcept {
 if(!m.tolerance)return RESULT::HOLD;
 if(m.deviation>m.tolerance)
  return m.deviation-m.tolerance>m.uncertainty?RESULT::OUTSIDE:RESULT::HOLD;
 U margin=m.tolerance-m.deviation;
 if(m.uncertainty>margin)return RESULT::HOLD;
 return m.uncertainty==margin?RESULT::BOUNDARY:RESULT::WITHIN;
}
struct WITNESS {
 U identity{},source{},receipt{},protocol{},frame{},revision{},tick{};
 VECTOR464 local{},velocity{};
 bool awaits_independent_verification=true;
 bool preserve_provenance=true;
};
struct CONTRACT {
 U protocol{},independence_receipt{};
 U tolerance[4]{},uncertainty[4]{};
 bool awaits_independence_review=true;
 bool preserve_dissent=true;
};
constexpr bool VALID(const WITNESS& w) noexcept {
 return w.identity&&w.source&&w.receipt&&w.protocol&&w.frame&&w.revision&&
 !w.awaits_independent_verification&&w.preserve_provenance&&
 AVIATOR::VALID(w.local)&&AVIATOR::VALID(w.velocity);
}
constexpr U DIFF(I a,I b) noexcept {
 // Called only after bounded vector validation.
 return static_cast<U>(a>=b?a-b:b-a);
}
struct REPORT {
 RESULT state=RESULT::HOLD;
 WITNESS first{},second{};
 CONTRACT contract{};
 RESULT position[4]{},velocity[4]{};
};
constexpr REPORT GEAR4(WITNESS a,WITNESS b,CONTRACT c) noexcept {
 REPORT r{};r.first=a;r.second=b;r.contract=c;
 for(unsigned i=0;i<4;++i)r.position[i]=r.velocity[i]=RESULT::HOLD;
 if(!VALID(a)||!VALID(b)||!c.protocol||!c.independence_receipt||
 c.awaits_independence_review||!c.preserve_dissent)return r;
 if(a.identity==b.identity||a.source==b.source||a.receipt==b.receipt||
 a.protocol!=c.protocol||b.protocol!=c.protocol||a.frame!=b.frame||
 a.revision!=b.revision||a.tick!=b.tick){r.state=RESULT::CONTRADICTION;return r;}
 bool outside=false,hold=false,boundary=false;
 for(unsigned i=0;i<4;++i){
  r.position[i]=MINIMA({DIFF(a.local.axis[i],b.local.axis[i]),c.uncertainty[i],c.tolerance[i]});
  r.velocity[i]=MINIMA({DIFF(a.velocity.axis[i],b.velocity.axis[i]),c.uncertainty[i],c.tolerance[i]});
  RESULT pair[2]={r.position[i],r.velocity[i]};
  for(unsigned j=0;j<2;++j){outside=outside||pair[j]==RESULT::OUTSIDE;hold=hold||pair[j]==RESULT::HOLD;boundary=boundary||pair[j]==RESULT::BOUNDARY; }
 }
 r.state=outside?RESULT::OUTSIDE:hold?RESULT::HOLD:boundary?RESULT::BOUNDARY:RESULT::WITHIN;
 return r;
}
constexpr bool FIXTURES() noexcept {
 if(MINIMA({0,0,0})!=RESULT::HOLD||MINIMA({1,0,1})!=RESULT::BOUNDARY||MINIMA({2,1,1})!=RESULT::HOLD||MINIMA({3,1,1})!=RESULT::OUTSIDE)return false;
 WITNESS a{1,1,1,1,1,1,0,{},{},false,true},b=a;
 b.identity=2;b.source=2;b.receipt=2;
 CONTRACT c{1,1,{1,1,1,1},{0,0,0,0},false,true};
 if(GEAR4(a,b,c).state!=RESULT::WITHIN)return false;
 b.local.axis[3]=2;if(GEAR4(a,b,c).state!=RESULT::OUTSIDE)return false;
 b.local.axis[3]=1;if(GEAR4(a,b,c).state!=RESULT::BOUNDARY)return false;
 b.tick=1;if(GEAR4(a,b,c).state!=RESULT::CONTRADICTION)return false;
 b.tick=0;c.awaits_independence_review=true;
 return GEAR4(a,b,c).state==RESULT::HOLD;
}
static_assert(FIXTURES());
}
