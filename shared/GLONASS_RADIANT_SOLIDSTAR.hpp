// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RADIANT_CROWN.hpp"
namespace GLONASS::RADIANT::SOLIDSTAR {
// RF01 exploratory offline profile v1. CROWN owns transition semantics;
// this adapter records bounded accepted history and exact CALCI observations.
// A closed trace is a candidate, never authenticated canonical publication.
using U=CROWN::U;
inline constexpr unsigned PROFILE=1,TRANSITIONS=3,ARCS_RESERVED=3,SIGMOIDS_RESERVED=2;
struct Observation {CROWN::Input event{};CALCI::Seconds time{};CALCI::Sample sample{};};
struct Trace {
 unsigned profile{};
 CROWN::Identity id{};
 CALCI::PhaseLaw law{};
 CROWN::Trace crown{};
 unsigned count{};
 Observation history[TRANSITIONS]{};
};
constexpr bool equal_exact(const CALCI::Exact& a,const CALCI::Exact& b) noexcept {
 namespace R=CALCI::R;
 if(!R::accounting(a)||!R::accounting(b))return false;
 auto x=a,y=b;
 if(R::normalize(x)!=CALCI::State::EXACT||R::normalize(y)!=CALCI::State::EXACT)return false;
 return x.negative==y.negative&&R::cmp(x.numerator,y.numerator)==0&&R::cmp(x.denominator,y.denominator)==0;
}
constexpr bool equal_sample(const CALCI::Sample& a,const CALCI::Sample& b) noexcept {
 return equal_exact(a.phase.value,b.phase.value)&&equal_exact(a.instantaneous.value,b.instantaneous.value);
}
constexpr bool later(CALCI::Seconds a,CALCI::Seconds b) noexcept {
 // Strict increasing supplied simulation time; never a Q concurrence claim.
 namespace R=CALCI::R;
 if(!CALCI::nonnegative(a.value)||!CALCI::nonnegative(b.value))return false;
 R::RATIONAL<4> x{},y{};
 R::NAT<4> left{},right{};
 return R::resize(a.value,x)==CALCI::State::EXACT&&R::resize(b.value,y)==CALCI::State::EXACT&&
 R::mul(x.numerator,y.denominator,left)&&R::mul(y.numerator,x.denominator,right)&&R::cmp(left,right)>0;
}
constexpr bool equal_crown(const CROWN::Trace& a,const CROWN::Trace& b) noexcept {
 return CROWN::same(a.id,b.id)&&a.stage==b.stage&&a.ordinal==b.ordinal&&
 CROWN::same(a.ew,b.ew)&&CROWN::same(a.ns,b.ns);
}
constexpr bool initialize(CROWN::Identity id,const CALCI::PhaseLaw& law,Trace& out) noexcept {
 CALCI::Sample zero{};Trace v{};
 if(!CROWN::initialize(id,v.crown)||CALCI::sample(law,{},zero)!=CALCI::State::EXACT)return false;
 v.profile=PROFILE;v.id=id;v.law=law;out=v;return true;
}
// Replay every accepted event from empty. Unused slots are not evidence.
// This is a consistency check, not an independent oracle or source authentication.
constexpr bool verify(const Trace& t) noexcept {
 if(t.profile!=PROFILE||t.count>TRANSITIONS)return false;
 CROWN::Trace c{};CALCI::Sample zero{};
 if(!CROWN::initialize(t.id,c)||CALCI::sample(t.law,{},zero)!=CALCI::State::EXACT)return false;
 for(unsigned i=0;i<t.count;++i){
  const auto& h=t.history[i];CALCI::Sample s{};
  if((i&&!later(h.time,t.history[i-1].time))||
     !CROWN::step(c,h.event,c)||
     CALCI::sample(t.law,h.time,s)!=CALCI::State::EXACT||!equal_sample(s,h.sample))return false;
 }
 return equal_crown(c,t.crown);
}
constexpr bool advance(const Trace& current,const CROWN::Input& event,CALCI::Seconds time,Trace& out) noexcept {
 if(!verify(current)||current.count>=TRANSITIONS||
    (current.count&&!later(time,current.history[current.count-1].time)))return false;
 Trace v=current;CALCI::Sample s{};
 if(!CROWN::step(v.crown,event,v.crown)||CALCI::sample(v.law,time,s)!=CALCI::State::EXACT)return false;
 v.history[v.count]={event,time,s};++v.count;
 out=v;return true;
}
constexpr bool closed_candidate(const Trace& t) noexcept {
 return verify(t)&&t.count==TRANSITIONS&&t.crown.stage==CROWN::Stage::CLOSED;
}
// No candidate-to-MAIN API; ARCSTAR and SIGMOIDSTAR are reserved, not computed.
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_MEASURED=false,
 PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
static_assert(TRANSITIONS==3&&ARCS_RESERVED==3&&SIGMOIDS_RESERVED==2);
static_assert(sizeof(Trace)<=4096); // object only; not aggregate runtime accounting
}
