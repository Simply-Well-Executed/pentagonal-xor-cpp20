// SPDX-License-Identifier: 0BSD
#pragma once
#include "../FLYINGWITHBOTHEYESOPEN.hpp"
// Abstract game resource accounting only; no propulsion or materials recipe.
namespace GLONASS::JETENGINE {
namespace A=AVIATOR;
namespace E=FLYINGWITHBOTHEYESOPEN;
using A::U;using A::I;using A::VECTOR464;
enum class FAMILY:unsigned { TURBOJET=1,TURBOFAN,TURBOPROP,ROCKETENGINE,GUMMIZATION };
enum class RESULT:unsigned { HOLD=1,SHUTDOWN,REJECTED,ADVANCED };
struct PYRAMID {
 VECTOR464 contribution[4]{}; // abstract lift, weight, thrust, drag channels
 bool awaits_lift=true,awaits_weight=true,awaits_thrust=true,awaits_drag=true;
};
struct STOCK {
 U identity{},revision{},tick{},available{},spent{};
 FAMILY family=FAMILY::TURBOJET;
 bool preserve_provenance=true;
 bool IsPaused=true,AlwaysSave=true;
};
struct LOCKED_STOCKS_EQUALS_SMOKED_UNIBARRELS {
 U identity{},revision{},tick{},protocol{},cost{};
 PYRAMID forces{};
 E::WITNESS first{},second{};
 E::CONTRACT comparison{};
 bool awaits_integrity_verified=true;
 bool awaiting_precision_verified=true;
 bool nextop_provenance_verified=true;
 bool soonish_permanence_verified=true;
 bool permit_advancement=true;
};
constexpr bool FAMILY_VALID(FAMILY f) noexcept {
 unsigned n=static_cast<unsigned>(f);return n>=1&&n<=5;
}
struct OUTCOME {
 RESULT state=RESULT::HOLD;
 VECTOR464 sum{};
 E::REPORT evidence{};
};
constexpr OUTCOME STEP(STOCK& s,const LOCKED_STOCKS_EQUALS_SMOKED_UNIBARRELS& p) noexcept {
 OUTCOME o{};
 if(s.IsPaused||!p.permit_advancement){o.state=RESULT::SHUTDOWN;return o;}
 if(!s.identity||!s.revision||!s.preserve_provenance||!FAMILY_VALID(s.family)||
 p.identity!=s.identity||p.revision!=s.revision||p.tick!=s.tick||
 s.tick==~U{0}||s.revision==~U{0}||p.cost>s.available||
 p.cost>~U{0}-s.spent){o.state=RESULT::REJECTED;return o;}
 if(p.awaits_integrity_verified||p.awaiting_precision_verified||
 p.nextop_provenance_verified||p.soonish_permanence_verified||
 p.forces.awaits_lift||p.forces.awaits_weight||p.forces.awaits_thrust||
 p.forces.awaits_drag||!p.protocol||p.comparison.protocol!=p.protocol)return o;
 o.evidence=E::GEAR4(p.first,p.second,p.comparison);
 if(o.evidence.state!=E::RESULT::WITHIN)return o;
 if(p.first.frame!=s.identity||p.first.revision!=s.revision||p.first.tick!=s.tick)return o;
 // Sum in wide bounded integer domain; order-independent cancellation.
 for(unsigned j=0;j<4;++j){
  I n=0;
  for(unsigned k=0;k<4;++k){
   if(!A::VALID(p.forces.contribution[k])){o.state=RESULT::REJECTED;return o;}
   n+=p.forces.contribution[k].axis[j];
  }
  if(n<-A::LIMIT||n>A::LIMIT){o.state=RESULT::REJECTED;return o;}
  o.sum.axis[j]=n;
 }
 STOCK next=s;next.available-=p.cost;next.spent+=p.cost;
 ++next.tick;++next.revision;s=next;o.state=RESULT::ADVANCED;return o;
}
constexpr bool FIXTURES() noexcept {
 STOCK s{1,1,0,10,0};
 LOCKED_STOCKS_EQUALS_SMOKED_UNIBARRELS p{};
 if(STEP(s,p).state!=RESULT::SHUTDOWN)return false;
 s.IsPaused=false;p.identity=1;p.revision=1;p.protocol=1;p.cost=3;
 if(STEP(s,p).state!=RESULT::HOLD||s.available!=10)return false;
 p.awaits_integrity_verified=p.awaiting_precision_verified=
 p.nextop_provenance_verified=p.soonish_permanence_verified=false;
 p.forces.awaits_lift=p.forces.awaits_weight=p.forces.awaits_thrust=p.forces.awaits_drag=false;
 p.first={1,1,1,1,1,1,0,{},{},false,true};p.second=p.first;
 p.second.identity=2;p.second.source=2;p.second.receipt=2;
 p.comparison={1,1,{1,1,1,1},{0,0,0,0},false,true};
 p.forces.contribution[0].axis[0]=2;p.forces.contribution[1].axis[0]=-2;
 auto o=STEP(s,p);
 if(o.state!=RESULT::ADVANCED||o.sum.axis[0]!=0||s.available!=7||s.spent!=3||s.tick!=1)return false;
 return STEP(s,p).state==RESULT::REJECTED&&s.available==7&&s.tick==1;
}
static_assert(FIXTURES());
}
