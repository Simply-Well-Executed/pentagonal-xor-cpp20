// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_DOWELL_TEMPORAL_RECOVERY.hpp"
namespace GLONASS::LITERACY::TEXTILE::DOWELL::TELOMERE::SALTY_CRYSTALIS {
namespace R=LOOP0;
namespace T=R::T;
using R::STATE;
enum class OP:unsigned { CONSUME=1, SCHEDULE, COMPLETE, CANCEL };
struct POLICY { U fs_per_unit{},minimum_delay_fs{}; };
struct SNAPSHOT {
 T::CLOCK clock{},due{};
 U reserve=R::MAX_EXTRA,revision{},receipt{},scheduled_units{},schedule_receipt{};
};
constexpr bool SAME(const SNAPSHOT& a,const SNAPSHOT& b) noexcept {
 return R::SAME_CLOCK(a.clock,b.clock)&&R::SAME_CLOCK(a.due,b.due)&&
 a.reserve==b.reserve&&a.revision==b.revision&&a.receipt==b.receipt&&
 a.scheduled_units==b.scheduled_units&&a.schedule_receipt==b.schedule_receipt;
}
struct EVENT {
 R::ANCHOR anchor{}; POLICY policy{}; OP operation{};
 SNAPSHOT before{},after{}; U units{},repair_receipt{};
};
constexpr bool SAME(const EVENT& a,const EVENT& b) noexcept {
 return R::SAME_ANCHOR(a.anchor,b.anchor)&&a.policy.fs_per_unit==b.policy.fs_per_unit&&
 a.policy.minimum_delay_fs==b.policy.minimum_delay_fs&&a.operation==b.operation&&
 SAME(a.before,b.before)&&SAME(a.after,b.after)&&a.units==b.units&&a.repair_receipt==b.repair_receipt;
}
struct REPAIR {
 R::ANCHOR anchor{}; U schedule_receipt{},repair_receipt{},units{};
 T::CLOCK completed{};
 WITNESS original{};
 EVIDENCE independent_review=EVIDENCE::UNKNOWN;
};
class CONTROLLER {
 R::ANCHOR anchor_{}; COIL coil_{}; WITNESS original_{};
 POLICY policy_{}; SNAPSHOT now_{};
 EVENT events_[128]{};
 unsigned count_{},ack_{};
 bool started_=false;
 constexpr bool USED(U id) const noexcept {
  if(!id||id==anchor_.receipt||id==anchor_.coil_receipt||
     id==coil_.packed_receipt||id==original_.original.provenance.receipt)return true;
  for(unsigned i=0;i<count_;++i)
   if(events_[i].after.receipt==id||events_[i].repair_receipt==id)return true;
  return false;
 }
 constexpr STATE APPEND(OP op,SNAPSHOT next,U receipt,U units,U repair=0) noexcept {
  if(!started_||USED(receipt)||(repair&&(USED(repair)||repair==receipt)))return STATE::REJECTED;
  if(count_==128||ack_!=count_)return STATE::HOLD;
  next.revision=now_.revision+1;next.receipt=receipt;
  events_[count_++]={anchor_,policy_,op,now_,next,units,repair};now_=next;
  return STATE::READY;
 }
public:
 CONTROLLER()=default;
 CONTROLLER(const CONTROLLER&)=delete;
 CONTROLLER& operator=(const CONTROLLER&)=delete;
 constexpr STATE START(const R::M::TIMELINE& history,const R::ANCHOR& a,const COIL& c,
  const WITNESS& w,T::CLOCK start,POLICY p) noexcept {
  if(started_||!T::VALID(start)||!p.fs_per_unit||!p.minimum_delay_fs||
     !R::VALID_ANCHOR(history,a)||a.coil_receipt!=c.receipt)return STATE::REJECTED;
  auto q=RECONCILE(c,w);
  if(q!=STATUS::READY)return q==STATUS::HOLD?STATE::HOLD:STATE::REJECTED;
  anchor_=a;coil_=c;original_=w;policy_=p;now_.clock=start;started_=true;
  return STATE::READY;
 }
 constexpr SNAPSHOT READ()const noexcept{return now_;}
 constexpr unsigned COUNT()const noexcept{return count_;}
 constexpr unsigned ACKNOWLEDGED()const noexcept{return ack_;}
 constexpr bool READ_EVENT(unsigned revision,EVENT& out)const noexcept {
  if(!revision||revision>count_)return false;
  out=events_[revision-1];return true;
 }
 // Exclusive recovery window: no new consumption while a job is scheduled.
 // Reserve is gain expenditure capacity, not recovered signal or data.
 constexpr STATE CONSUME(U rounds,U rtt_fs,U rx,U receipt) noexcept {
  if(!started_||USED(receipt)||!rounds||rounds>R::MAX_ROUNDS||!rtt_fs||
     rx<R::SCALE||rx>R::RX_MAX||rtt_fs>~U(0)/rounds)return STATE::REJECTED;
  if(now_.scheduled_units)return STATE::HOLD;
  if(!now_.reserve)return STATE::EXHAUSTED;
  U needed=(now_.reserve+R::INCREMENT-1)/R::INCREMENT;
  if(rounds>needed)return STATE::REJECTED;
  U spent=rounds*R::INCREMENT;if(spent>now_.reserve)spent=now_.reserve;
  auto next=now_;if(!T::ADD(next.clock,rounds*rtt_fs))return STATE::HOLD;
  next.reserve-=spent;return APPEND(OP::CONSUME,next,receipt,spent);
 }
 // Start at an explicitly observed logical time; no reserve credit yet.
 constexpr STATE SCHEDULE(U units,T::CLOCK observed,U receipt) noexcept {
  if(!started_||USED(receipt)||!units||units>R::MAX_EXTRA-now_.reserve||
     !T::VALID(observed)||T::LESS(observed,now_.clock)||
     policy_.fs_per_unit>~U(0)/units)return STATE::REJECTED;
  if(now_.scheduled_units)return STATE::HOLD;
  U delay=units*policy_.fs_per_unit;
  if(delay<policy_.minimum_delay_fs)delay=policy_.minimum_delay_fs;
  auto next=now_;next.clock=observed;next.due=observed;
  if(!T::ADD(next.due,delay))return STATE::HOLD;
  next.scheduled_units=units;next.schedule_receipt=receipt;
  return APPEND(OP::SCHEDULE,next,receipt,units);
 }
 constexpr STATE COMPLETE(const REPAIR& w,U receipt) noexcept {
  if(!started_||USED(receipt)||USED(w.repair_receipt)||receipt==w.repair_receipt||
     !now_.scheduled_units||w.units!=now_.scheduled_units||
     w.schedule_receipt!=now_.schedule_receipt||!R::SAME_ANCHOR(w.anchor,anchor_)||
     !T::VALID(w.completed)||T::LESS(w.completed,now_.clock)||
     !YAWN::SAME(w.original.original,original_.original)||
     w.original.packed_receipt!=original_.packed_receipt||
     w.original.coil_receipt!=original_.coil_receipt)return STATE::REJECTED;
  auto q=RECONCILE(coil_,w.original);
  if(q==STATUS::REJECTED||
     (w.independent_review!=EVIDENCE::UNKNOWN&&w.independent_review!=EVIDENCE::SUPPORTED))
   return STATE::REJECTED;
  if(q!=STATUS::READY||w.independent_review!=EVIDENCE::SUPPORTED||
     T::LESS(w.completed,now_.due))return STATE::HOLD;
  auto next=now_;next.clock=w.completed;next.reserve+=w.units;
  next.due={};next.scheduled_units=0;next.schedule_receipt=0;
  return APPEND(OP::COMPLETE,next,receipt,w.units,w.repair_receipt);
 }
 constexpr STATE CANCEL(T::CLOCK observed,U receipt) noexcept {
  if(!started_||USED(receipt)||!now_.scheduled_units||!T::VALID(observed)||
     T::LESS(observed,now_.clock))return STATE::REJECTED;
  auto next=now_;next.clock=observed;next.due={};next.scheduled_units=0;next.schedule_receipt=0;
  return APPEND(OP::CANCEL,next,receipt,now_.scheduled_units);
 }
 constexpr STATE ACK(const EVENT& readback,EVIDENCE evidence) noexcept {
  if((evidence!=EVIDENCE::SUPPORTED&&evidence!=EVIDENCE::UNKNOWN)||
     ack_>=count_||!SAME(events_[ack_],readback))return STATE::REJECTED;
  if(evidence==EVIDENCE::UNKNOWN)return STATE::HOLD;
  ++ack_;return STATE::READY;
 }
};
}
