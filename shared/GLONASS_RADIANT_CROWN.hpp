// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RADIANT_COMPASS.hpp"
namespace GLONASS::RADIANT::CROWN {
// Exploratory RF01 coordination profile v1. Three successful transitions
// between four lifecycle states; two directional phase records, one closure.
// No timing, evidence eligibility, authentication or publication authority.
using U=COMPASS::U;
enum class Stage:unsigned {EMPTY,EW_STAGED,NS_STAGED,CLOSED};
enum class Event:unsigned {STAGE_EW,STAGE_NS,CLOSE};
struct Identity {U cycle{},source{},frame{},generation{};};
constexpr bool valid(Identity x) noexcept {
 return x.cycle&&x.source&&x.frame&&x.generation;
}
constexpr bool same(Identity a,Identity b) noexcept {
 return a.cycle==b.cycle&&a.source==b.source&&a.frame==b.frame&&a.generation==b.generation;
}
struct Input {Identity id{};U ordinal{};Event event{};COMPASS::Witness direction{};};
struct Trace {Identity id{};Stage stage{};U ordinal{};COMPASS::Witness ew{},ns{};};
constexpr bool empty(const COMPASS::Witness& w) noexcept {
 return !w.record&&!w.source&&!w.frame&&COMPASS::same(w.original,{})&&
 COMPASS::same(w.rotated,{})&&w.turn==COMPASS::Turn::ZERO;
}
constexpr bool same(const COMPASS::Witness& a,const COMPASS::Witness& b) noexcept {
 return a.record==b.record&&a.source==b.source&&a.frame==b.frame&&
 COMPASS::same(a.original,b.original)&&COMPASS::same(a.rotated,b.rotated)&&a.turn==b.turn;
}
// A directional phase selects a nonzero cardinal-axis vector in the
// ORIGINAL coordinate frame. Rotated view is retained separately.
constexpr bool directional(const COMPASS::Witness& w,Identity id,bool eastwest) noexcept {
 return COMPASS::check(w,w.record,id.source,id.frame)&&
 (eastwest?(w.original.east!=0&&w.original.north==0):
           (w.original.east==0&&w.original.north!=0));
}
constexpr bool invariant(const Trace& t) noexcept {
 if(!valid(t.id))return false;
 switch(t.stage){
 case Stage::EMPTY:return t.ordinal==0&&empty(t.ew)&&empty(t.ns);
 case Stage::EW_STAGED:return t.ordinal==1&&directional(t.ew,t.id,true)&&empty(t.ns);
 case Stage::NS_STAGED:
 case Stage::CLOSED:
  return t.ordinal==(t.stage==Stage::NS_STAGED?2ULL:3ULL)&&
   directional(t.ew,t.id,true)&&directional(t.ns,t.id,false)&&t.ew.record!=t.ns.record;
 }return false;
}
constexpr bool initialize(Identity id,Trace& out) noexcept {
 if(!valid(id))return false;
 out={id,Stage::EMPTY,0,{},{}};return true;
}
// Pure transition; caller retains immutable previous trace and event.
// No restart, rollback, retry or canonical publication implied by closure.
constexpr bool step(const Trace& current,const Input& e,Trace& out) noexcept {
 if(!invariant(current)||!same(current.id,e.id)||current.ordinal>=3||
    e.ordinal!=current.ordinal+1)return false;
 Trace next=current;
 switch(current.stage){
 case Stage::EMPTY:
  if(e.event!=Event::STAGE_EW||!directional(e.direction,e.id,true))return false;
  next.ew=e.direction;next.stage=Stage::EW_STAGED;break;
 case Stage::EW_STAGED:
  if(e.event!=Event::STAGE_NS||!directional(e.direction,e.id,false)||
     e.direction.record==current.ew.record)return false;
  next.ns=e.direction;next.stage=Stage::NS_STAGED;break;
 case Stage::NS_STAGED:
  if(e.event!=Event::CLOSE||!empty(e.direction))return false;
  next.stage=Stage::CLOSED;break;
 default:return false;
 }
 next.ordinal=e.ordinal;
 if(!invariant(next))return false;
 out=next;return true;
}
constexpr bool regression() noexcept {
 Identity id{1,2,3,4};Trace t{},v{};
 COMPASS::Witness ew{},ns{};
 if(!initialize(id,t)||!COMPASS::witness(5,2,3,{3,0},COMPASS::Turn::LEFT,ew)||
 !COMPASS::witness(6,2,3,{0,-4},COMPASS::Turn::RIGHT,ns))return false;
 if(step(t,{id,1,Event::STAGE_NS,ns},v)||!step(t,{id,1,Event::STAGE_EW,ew},t)||
 step(t,{id,1,Event::STAGE_EW,ew},v)||!step(t,{id,2,Event::STAGE_NS,ns},t)||
 step(t,{id,3,Event::CLOSE,ew},v)||!step(t,{id,3,Event::CLOSE,{}},t))return false;
 return invariant(t)&&t.stage==Stage::CLOSED&&same(t.ew,ew)&&same(t.ns,ns)&&
 !step(t,{id,4,Event::CLOSE,{}},v)&&v.stage==Stage::EMPTY;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_MEASURED=false,
 PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
}
