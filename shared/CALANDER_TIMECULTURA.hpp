// SPDX-License-Identifier: 0BSD
#pragma once
#include "CALANDER.hpp"
#include "TIMECULTURA.hpp"
#include "YINYANG.hpp"
#include "CONCERTO_RATIONAL_PHASE.hpp"
namespace GLONASS::CALANDER::ACTIVITY {
namespace A=::GLONASS::TIMECULTURA;
namespace Y=::GLONASS::YINYANG;
namespace R=C::R;
namespace P=C::RATIONAL_PHASE;
template<unsigned N>using Q=R::RATIONAL<N>;
inline constexpr unsigned FACES=5,SLOTS=Y::SLOTS;
inline constexpr U SLOT_SECONDS=300;
static_assert(SLOTS*SLOT_SECONDS==86400);
enum class PURPOSE:U { OBSERVATION=1,PROPOSAL=2 };
struct CONTEXT {
 X::RECORD day{};
 U subject{},source{},revision{},authorization{};
 PURPOSE purpose{};
};
constexpr STATUS assess(const CONTEXT& c) noexcept {
 const auto s=X::assess(c.day);if(s!=STATUS::EXACT)return s;
 if(c.day.elapsed.seconds%86400||c.day.elapsed.femtoseconds||
 !c.subject||!c.source||!c.revision||
 (c.purpose!=PURPOSE::OBSERVATION&&c.purpose!=PURPOSE::PROPOSAL))return STATUS::REJECTED;
 if(c.day.identity.role!=(c.purpose==PURPOSE::OBSERVATION?X::ROLE::OBSERVATION:X::ROLE::EVENT))
 return STATUS::REJECTED;
 if(c.day.elapsed.seconds>~U(0)-86399)return STATUS::HOLD;
 return STATUS::EXACT;
}
template<unsigned N>struct PROFILE {
 CONTEXT context{};
 Q<N> hours[SLOTS][FACES]{};
};
template<unsigned N>struct REPORT {
 CONTEXT context{};
 A::ALLOCATION<N> allocation{};
 CALANDER::VIEW calendar{};
};
// Every slot is 1/12 hour, exclusive primary activity only. No inference
// about travel, sleep needs, simultaneous secondary activity or consent.
template<unsigned N,class V>constexpr STATUS inspect(const PROFILE<N>& p,CONFIG config,
 const V& verifier,REPORT<N>& out) noexcept {
 const auto s=assess(p.context);if(s!=STATUS::EXACT)return s;
 REPORT<N> r{};r.context=p.context;
 auto& a=r.allocation;
 a.subject=p.context.subject;a.source=p.context.source;
 a.revision=p.context.revision;a.protocol=p.context.day.basis.protocol;
 Q<N> slot{};if(R::make(false,1,12,slot)!=R::STATE::EXACT)return STATUS::HOLD;
 for(unsigned i=0;i<SLOTS;++i){
  Q<N> total{};
  for(unsigned j=0;j<FACES;++j){
   const auto& q=p.hours[i][j];
   if(!P::canonical(q))return STATUS::REJECTED;
   if(R::sum(total,q,total)!=R::STATE::EXACT||
    R::sum(a.hours[j],q,a.hours[j])!=R::STATE::EXACT)return STATUS::HOLD;
  }
  int cmp=0;if(!A::L::compare(total,slot,cmp))return STATUS::HOLD;
  if(cmp)return STATUS::REJECTED;
 }
 const auto av=A::validate(a);
 if(av!=A::STATUS::EXACT)return av==A::STATUS::HOLD?STATUS::HOLD:STATUS::REJECTED;
 const auto cv=CALANDER::project(p.context.day,config,r.calendar);
 if(cv!=STATUS::EXACT)return cv;
 // Explicit caller-supplied verifier must bind the entire profile and config.
 // No stored token alone, no default approval, no scheduling actuator.
 if(!p.context.authorization||!verifier.verify(p,config))return STATUS::HOLD;
 out=r;return STATUS::EXACT;
}
template<unsigned N>struct EQUIVALENTS {
 D::PERIOD period{};
 Q<N> days[FACES]{};
};
// Hypothetical repetition of a supplied daily allocation, not observed history.
template<unsigned N>constexpr STATUS equivalents(const REPORT<N>& r,const D::PERIOD& p,
 EQUIVALENTS<N>& out) noexcept {
 const auto s=assess(r.context);if(s!=STATUS::EXACT)return s;
 const auto& a=r.allocation;
 if(a.subject!=r.context.subject||a.source!=r.context.source||
 a.revision!=r.context.revision||a.protocol!=r.context.day.basis.protocol)return STATUS::REJECTED;
 if(p.protocol!=a.protocol)return STATUS::INCOMPARABLE;
 const auto av=A::validate(a);if(av!=A::STATUS::EXACT)
 return av==A::STATUS::HOLD?STATUS::HOLD:STATUS::REJECTED;
 U n=0;if(!D::days(p,n))return STATUS::REJECTED;
 Q<N> factor{},total{},expected{};
 if(R::make(false,n,24,factor)!=R::STATE::EXACT||
 R::make(false,n,1,expected)!=R::STATE::EXACT)return STATUS::HOLD;
 EQUIVALENTS<N> e{};e.period=p;
 for(unsigned i=0;i<FACES;++i)
  if(R::product(a.hours[i],factor,e.days[i])!=R::STATE::EXACT||
   R::sum(total,e.days[i],total)!=R::STATE::EXACT)return STATUS::HOLD;
 int cmp=0;if(!A::L::compare(total,expected,cmp))return STATUS::HOLD;
 if(cmp)return STATUS::REJECTED;
 out=e;return STATUS::EXACT;
}
// Authorization for a travel profile is separate from activity authorization.
// Delegate to original YINYANG verifier and aggregation; no conversion from
// activity to arrivals and no phase changes. Day basis supplied explicitly.
template<unsigned N,class V>constexpr STATUS travel(const X::RECORD& day,
 const Y::PROFILE<N>* profiles,U count,Y::T::SCOPE scope,const V& verifier,
 Y::DEMAND<N>& out) noexcept {
 const auto s=X::assess(day);if(s!=STATUS::EXACT)return s;
 if(day.elapsed.seconds%86400||day.elapsed.femtoseconds||
 day.identity.role!=X::ROLE::EVENT)return STATUS::REJECTED;
 if(day.elapsed.seconds>~U(0)-86399)return STATUS::HOLD;
 // External verifier binds the exact temporal record, scope and profile.
 struct BOUND {
  const X::RECORD& day;const V& v;
  constexpr bool verify(const Y::PROFILE<N>& p) const noexcept{return v.verify(day,p);}
 };
 const auto q=Y::aggregate(profiles,count,scope,day.elapsed.seconds,BOUND{day,verifier},out);
 return q==Y::STATUS::EXACT?STATUS::EXACT:q==Y::STATUS::HOLD?STATUS::HOLD:STATUS::REJECTED;
}
inline constexpr bool COMPULSORY_SCHEDULING=false,RELEASE_HOLD=true;
}
