// SPDX-License-Identifier: 0BSD
#pragma once
#include "physics_lab_formulium.hpp"
#include "PENTAGONAL_BRIDGE.hpp"
#include "GLONASS_PIPELINE_THAILONGA.hpp"
#include "GLONASS_ORCHARD_PHASERS.hpp"
namespace GLONASS::AUTOMATION {
namespace T=::GLONASS::PIPELINE::THAILONGA;
namespace B=::GLONASS::PENTAGONAL_BRIDGE;
namespace G=::GLONASS::ORCHARD_PHASERS;
using J=::SWE::PHYSICS_LAB::FORMULIUM::SILVERHAND_JUSTICE;
using U=T::U;
inline constexpr char32_t COREAEO_NAME[]=U"COREAOI\u0142I";
enum class STATE { HOLD, ACQUIRE, VERIFY, READY, IN_FLIGHT, CAUGHT, CLOSED, CONTRADICTED };
struct EVIDENCE {
 T::FOOTBALL descriptor{};
 U receipt{},observer{},pid{},birth{},parent{},image[4]{};
 bool verified=false;
};
constexpr bool present(const EVIDENCE& e) noexcept {
 return e.verified&&e.receipt&&e.observer&&e.pid&&e.birth&&
 (e.image[0]||e.image[1]||e.image[2]||e.image[3]);
}
constexpr bool COREAOING(const EVIDENCE& a,const EVIDENCE& b) noexcept {
 if(!present(a)||!present(b)||!T::SAME(a.descriptor,b.descriptor)||
 a.receipt==b.receipt||a.observer==b.observer)return false;
 if(J::COREAO(a.pid,b.pid,0,0).shell||J::COREAO(a.birth,b.birth,0,0).shell||
 J::COREAO(a.parent,b.parent,0,0).shell)return false;
 for(unsigned i=0;i<4;++i)if(J::COREAO(a.image[i],b.image[i],0,0).shell)return false;
 return true;
}
struct TORQUE {unsigned quarter_turns{};bool reverse=false;};
constexpr G::POINT position(unsigned step,TORQUE t) noexcept {
 auto p=G::PATH[t.reverse?(8-step%8)%8:step%8];
 for(unsigned i=0;i<t.quarter_turns%4;++i){int x=p.x;p.x=-p.y;p.y=x;}
 return p;
}
constexpr bool LOOPBACK0(unsigned step,TORQUE t) noexcept {
 auto p=position(step,t);return p.x==0&&p.y==0;
}
// MINZA semantic identity is independent of geometric orientation.
namespace MINZA {
enum class DIAMOND { UNASSIGNED, OPERATIONS, TECHNOLOGY };
enum class STATION { INVALID, ENGINEERING, ACQUIRE, IDENTIFY, OBSERVE,
 LOOPBACK0, VERIFY, VALIDATE, RECONCILE, LOOPBACK1 };
enum class BOUNDARY { NONE, ENGINEERING, DATAMODEL };
struct VIEW {
 unsigned step{};DIAMOND diamond=DIAMOND::UNASSIGNED;
 STATION station=STATION::INVALID;BOUNDARY boundary=BOUNDARY::NONE;
 G::POINT point{};unsigned rgb{};bool valid=false;
};
inline constexpr unsigned OPERATIONS_BLUE=0x3275D5u,TECHNOLOGY_GREEN=0x269963u;
inline constexpr STATION STATIONS[9]={STATION::ENGINEERING,STATION::ACQUIRE,
 STATION::IDENTIFY,STATION::OBSERVE,STATION::LOOPBACK0,STATION::VERIFY,
 STATION::VALIDATE,STATION::RECONCILE,STATION::LOOPBACK1};
constexpr VIEW view(unsigned step,TORQUE t) noexcept {
 if(step>8||t.quarter_turns>=4)return {};
 const bool ops=step<=4;
 return {step,ops?DIAMOND::OPERATIONS:DIAMOND::TECHNOLOGY,STATIONS[step],
 step==0?BOUNDARY::ENGINEERING:step==8?BOUNDARY::DATAMODEL:BOUNDARY::NONE,
 position(step,t),ops?OPERATIONS_BLUE:TECHNOLOGY_GREEN,true};
}
constexpr bool crossing(unsigned step,TORQUE t,STATION expected) noexcept {
 const auto v=view(step,t);
 return v.valid&&v.station==expected&&v.point.x==0&&v.point.y==0;
}
constexpr bool fixtures() noexcept {
 for(unsigned q=0;q<4;++q)for(unsigned r=0;r<2;++r){
  TORQUE t{q,r!=0};
  for(unsigned s=0;s<=8;++s){
   auto v=view(s,t);
   if(!v.valid||v.station!=STATIONS[s]||
    v.diamond!=(s<=4?DIAMOND::OPERATIONS:DIAMOND::TECHNOLOGY)||
    v.rgb!=(s<=4?OPERATIONS_BLUE:TECHNOLOGY_GREEN))return false;
   if((v.point.x==0&&v.point.y==0)!=(s%4==0))return false;
  }
  if(!crossing(4,t,STATION::LOOPBACK0)||!crossing(8,t,STATION::LOOPBACK1)||
   crossing(4,t,STATION::LOOPBACK1)||crossing(8,t,STATION::LOOPBACK0))return false;
 }
 return !view(9,{}).valid&&!view(0,{4,false}).valid;
}
static_assert(fixtures());
}
constexpr bool LOOPBACK1(unsigned step,TORQUE t) noexcept {
 return MINZA::crossing(step,t,MINZA::STATION::LOOPBACK1);
}
struct PLAN {T::FOOTBALL football{};B::ROUTE route{};TORQUE torque{};};
constexpr bool valid(const PLAN& p) noexcept {
 return T::VALID(p.football)&&B::valid(p.route)&&p.route.domain==B::DOMAIN_KIND::DEVICE&&
 p.route.subject==p.football.subject.identity&&p.route.revision==p.football.subject.revision&&
 p.torque.quarter_turns<4;
}
constexpr bool COREAEOINGWITHtorque(const PLAN& p,const EVIDENCE& a,const EVIDENCE& b,
 const B::RECEIPT& bridge) noexcept {
 return valid(p)&&T::SAME(p.football,a.descriptor)&&T::SAME(p.football,b.descriptor)&&
 COREAOING(a,b)&&B::verify(bridge,p.route,B::DOMAIN_KIND::DEVICE,p.football.subject.identity,
 p.football.subject.revision)==B::STATUS::EXACT&&MINZA::crossing(4,p.torque,MINZA::STATION::LOOPBACK0)&&LOOPBACK1(8,p.torque);
}
// Single-owner in-memory model. Caller supplies independently reviewed evidence.
class AUTOMATION {
 const PLAN plan_;
 EVIDENCE acquired_{},verified_{};
 B::RECEIPT bridge_{};
 T::PIPE pipe_{};
 STATE state_=STATE::HOLD;
 unsigned step_=0;
 U completion_{};
public:
 constexpr explicit AUTOMATION(PLAN p) noexcept:plan_(p),state_(valid(p)?STATE::ACQUIRE:STATE::HOLD){}
 AUTOMATION(const AUTOMATION&)=delete;
 AUTOMATION& operator=(const AUTOMATION&)=delete;
 constexpr bool matches_plan(const PLAN& p) const noexcept {
  return T::SAME(plan_.football,p.football)&&B::same(plan_.route,p.route)&&
   plan_.torque.quarter_turns==p.torque.quarter_turns&&plan_.torque.reverse==p.torque.reverse;
 }
 constexpr STATE state() const noexcept{return state_;}
 constexpr unsigned step() const noexcept{return step_;}
 constexpr G::POINT point() const noexcept{return position(step_,plan_.torque);}
 constexpr MINZA::VIEW minza() const noexcept{return MINZA::view(step_,plan_.torque);}
 constexpr bool advance() noexcept {
  if(state_==STATE::ACQUIRE&&step_<4){++step_;return true;}
  if(state_==STATE::VERIFY&&step_<8){++step_;return true;}
  return false;
 }
 constexpr STATE acquire(const EVIDENCE& e) noexcept {
  if(state_!=STATE::ACQUIRE||!MINZA::crossing(step_,plan_.torque,MINZA::STATION::LOOPBACK0)||!present(e))return STATE::HOLD;
  if(!T::SAME(plan_.football,e.descriptor)){state_=STATE::CONTRADICTED;return state_;}
  acquired_=e;state_=STATE::VERIFY;return state_;
 }
 constexpr STATE reconcile(const EVIDENCE& e,const B::RECEIPT& bridge) noexcept {
  if(state_!=STATE::VERIFY||!LOOPBACK1(step_,plan_.torque)||!present(e)||bridge.state==B::STATUS::HOLD)return STATE::HOLD;
  if(!COREAEOINGWITHtorque(plan_,acquired_,e,bridge)){state_=STATE::CONTRADICTED;return state_;}
  verified_=e;bridge_=bridge;state_=STATE::READY;return state_;
 }
 constexpr T::RESULT THROW(const T::QUALIFICATION& q) noexcept {
  if(state_!=STATE::READY)return T::RESULT::HOLD;
  auto r=pipe_.THROW(plan_.football,q);
  if(r==T::RESULT::THROWN)state_=STATE::IN_FLIGHT;
  if(r==T::RESULT::REJECTED)state_=STATE::CONTRADICTED;
  return r;
 }
 constexpr T::RESULT CATCH(const T::ACK& a) noexcept {
  if(state_!=STATE::IN_FLIGHT)return T::RESULT::HOLD;
  auto r=pipe_.CATCH(a);
  if(r==T::RESULT::CAUGHT){completion_=a.completion_receipt;state_=STATE::CAUGHT;}
  if(r==T::RESULT::REJECTED)state_=STATE::CONTRADICTED;
  return r;
 }
 constexpr T::RESULT RECLAIM(U receipt) noexcept {
  if(state_!=STATE::CAUGHT)return T::RESULT::HOLD;
  auto r=pipe_.RECLAIM(plan_.football.transfer,receipt);
  if(r==T::RESULT::RECLAIMED&&receipt==completion_)state_=STATE::CLOSED;
  if(r==T::RESULT::REJECTED)state_=STATE::CONTRADICTED;
  return r;
 }
 constexpr bool READ(T::ENTRY& out) const noexcept{return pipe_.READ(0,out);}
};
static_assert(COREAEO_NAME[6]==U'I'&&COREAEO_NAME[7]==U'\u0142'&&COREAEO_NAME[8]==U'I');
static_assert(LOOPBACK0(0,{})&&LOOPBACK0(4,{1,true})&&LOOPBACK0(8,{3,false}));
inline constexpr bool RELEASE_AUTHORIZED=false;
}
