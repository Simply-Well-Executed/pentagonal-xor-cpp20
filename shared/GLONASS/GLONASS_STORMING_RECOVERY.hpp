// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_LITERACY_TEXTILE.hpp"
namespace GLONASS::STORMING::RECOVERY {
namespace L=::GLONASS::LITERACY;
namespace X=L::TEXTILE;
namespace D=X::DOWELL;
using U=L::U;
using L::EVIDENCE;
enum class FLOW:unsigned { CIRCULATING=1,STORMING,PLATELETS,RECONSTRUCTING,RECONCILING_MYLIN,PROTECTING_MYLAR,QUALIFYING_TESTOSTERONE,RESTORED };
enum class RESULT:unsigned { DEFERRED=1,REJECTED,ADVANCED,EXHAUSTED };
struct SCOPE { U route{},generation{},begin{},length{}; };
constexpr bool SAME(SCOPE a,SCOPE b) noexcept {
 return a.route==b.route&&a.generation==b.generation&&a.begin==b.begin&&a.length==b.length;
}
struct WITNESS {
 SCOPE scope{}; FLOW stage{}; U receipt{},previous{},tick{};
 EVIDENCE primary=EVIDENCE::UNKNOWN,independent=EVIDENCE::UNKNOWN;
};
struct EVENT { WITNESS witness{}; FLOW before{},after{}; U spent{},reserve{}; };
constexpr bool KNOWN(EVIDENCE e) noexcept {
 return e==EVIDENCE::SUPPORTED||e==EVIDENCE::UNKNOWN;
}
class CONTROLLER {
 struct LANE { SCOPE scope{}; FLOW flow=FLOW::CIRCULATING; U receipt{},tick{}; bool active=false; };
 LANE lanes_[16]{}; D::WITNESS originals_[16]{}; EVENT log_[128]{};
 U reserve_{},capacity_{}; unsigned count_{};
 bool started_=false;
 constexpr bool USED(U id)const noexcept {
  if(!id)return true;
  for(unsigned i=0;i<count_;++i)if(log_[i].witness.receipt==id)return true;
  return false;
 }
 constexpr unsigned FIND(U route)const noexcept {
  for(unsigned i=0;i<16;++i)if(lanes_[i].active&&lanes_[i].scope.route==route)return i;
  return 16;
 }
 constexpr RESULT APPEND(unsigned i,const WITNESS& w,FLOW next,U spent) noexcept {
  if(count_==128)return RESULT::EXHAUSTED;
  if(spent>reserve_)return RESULT::EXHAUSTED;
  auto& lane=lanes_[i];
  reserve_-=spent;
  log_[count_++]={w,lane.flow,next,spent,reserve_};
  lane.scope=w.scope;lane.flow=next;lane.receipt=w.receipt;lane.tick=w.tick;lane.active=true;
  return RESULT::ADVANCED;
 }
public:
 CONTROLLER()=default;
 CONTROLLER(const CONTROLLER&)=delete;
 CONTROLLER& operator=(const CONTROLLER&)=delete;
 constexpr bool START(U capacity) noexcept {
  if(started_||!capacity)return false;
  capacity_=capacity;reserve_=capacity;started_=true;return true;
 }
 constexpr U RESERVE()const noexcept{return reserve_;}
 constexpr U CAPACITY()const noexcept{return capacity_;}
 constexpr unsigned COUNT()const noexcept{return count_;}
 constexpr bool READ(unsigned index,EVENT& out)const noexcept {
  if(index>=count_)return false;out=log_[index];return true;
 }
 // Unknown routes are not assumed admitted. Admission is local to registered routes.
 constexpr bool REGISTER(U route,U generation,const D::COIL& coil,const D::WITNESS& original) noexcept {
  const U extent=original.original.original.size;
  if(!started_||!route||!generation||!extent||FIND(route)!=16||D::RECONCILE(coil,original)!=L::STATUS::READY)return false;
  for(unsigned i=0;i<16;++i)if(!lanes_[i].active){
   lanes_[i]={{route,generation,0,extent},FLOW::CIRCULATING,0,0,true};originals_[i]=original;return true;
  }
  return false;
 }
 constexpr bool CIRCULATES(U route)const noexcept {
  unsigned i=FIND(route);
  return i<16&&(lanes_[i].flow==FLOW::CIRCULATING||lanes_[i].flow==FLOW::RESTORED);
 }
 // Generation-bound read-only admission query; unknown identity never defaults to admitted.
 constexpr bool ROUTE_STATE(U route,U generation,FLOW& out)const noexcept {
  unsigned i=FIND(route);
  if(i==16||!generation||lanes_[i].scope.generation!=generation)return false;
  out=lanes_[i].flow;return true;
 }
 constexpr RESULT DETECT(const WITNESS& w) noexcept {
  unsigned i=FIND(w.scope.route);
  if(i==16||USED(w.receipt)||w.stage!=FLOW::STORMING||!KNOWN(w.primary)||!KNOWN(w.independent))return RESULT::REJECTED;
  const auto& lane=lanes_[i];
  // R01 one repair episode per registered route. No implicit generation reuse.
  if(lane.flow!=FLOW::CIRCULATING||w.previous||w.scope.generation!=lane.scope.generation||
     !w.scope.length||w.scope.begin>lane.scope.length||w.scope.length>lane.scope.length-w.scope.begin||
     w.tick<lane.tick)return RESULT::REJECTED;
  if(w.primary!=EVIDENCE::SUPPORTED||w.independent!=EVIDENCE::SUPPORTED)return RESULT::DEFERRED;
  return APPEND(i,w,FLOW::STORMING,0);
 }
 // Every transition binds exact scope and previous receipt. Only PLATELETS spends units.
 // Evidence labels are supplied by an external verifier, not authentication.
 constexpr RESULT ADVANCE(const WITNESS& w,U units=0) noexcept {
  unsigned i=FIND(w.scope.route);
  if(i==16||USED(w.receipt)||!KNOWN(w.primary)||!KNOWN(w.independent))return RESULT::REJECTED;
  const auto& lane=lanes_[i];
  if(!SAME(lane.scope,w.scope)||w.previous!=lane.receipt||w.tick<lane.tick)return RESULT::REJECTED;
  FLOW next{};
  switch(lane.flow){
   case FLOW::STORMING:next=FLOW::PLATELETS;break;
   case FLOW::PLATELETS:next=FLOW::RECONSTRUCTING;break;
   case FLOW::RECONSTRUCTING:next=FLOW::RECONCILING_MYLIN;break;
   case FLOW::RECONCILING_MYLIN:next=FLOW::PROTECTING_MYLAR;break;
   case FLOW::PROTECTING_MYLAR:next=FLOW::QUALIFYING_TESTOSTERONE;break;
   case FLOW::QUALIFYING_TESTOSTERONE:next=FLOW::RESTORED;break;
   default:return RESULT::REJECTED;
  }
  if(w.stage!=next||(next==FLOW::PLATELETS?!units:units!=0))return RESULT::REJECTED;
  if(next==FLOW::RESTORED)return RESULT::REJECTED; // separate exact data reconciliation
  if(w.primary!=EVIDENCE::SUPPORTED||w.independent!=EVIDENCE::SUPPORTED)return RESULT::DEFERRED;
  return APPEND(i,w,next,units);
 }
 // Final gate compares actual recovered bytes and provenance against original witness.
 constexpr RESULT RESTORE(const WITNESS& w,const D::COIL& recovered,const D::WITNESS& original) noexcept {
  unsigned i=FIND(w.scope.route);
  if(i==16||USED(w.receipt)||w.stage!=FLOW::RESTORED||!KNOWN(w.primary)||!KNOWN(w.independent))return RESULT::REJECTED;
  const auto& lane=lanes_[i];
  if(lane.flow!=FLOW::QUALIFYING_TESTOSTERONE||!SAME(lane.scope,w.scope)||
     w.previous!=lane.receipt||w.tick<lane.tick)return RESULT::REJECTED;
  const auto& bound=originals_[i];
  if(!X::YAWN::SAME(bound.original,original.original)||bound.packed_receipt!=original.packed_receipt||bound.coil_receipt!=original.coil_receipt)return RESULT::REJECTED;
  auto q=D::RECONCILE(recovered,original);
  if(q==L::STATUS::REJECTED)return RESULT::REJECTED;
  if(q!=L::STATUS::READY||w.primary!=EVIDENCE::SUPPORTED||w.independent!=EVIDENCE::SUPPORTED)return RESULT::DEFERRED;
  return APPEND(i,w,FLOW::RESTORED,0);
 }
};
}
