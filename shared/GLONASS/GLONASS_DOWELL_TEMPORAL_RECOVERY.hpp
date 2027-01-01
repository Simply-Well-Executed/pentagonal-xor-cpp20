// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_LITERACY_TEXTILE.hpp"
#include "GLONASS_MANGO_KEEPERS.hpp"
namespace GLONASS::LITERACY::TEXTILE::DOWELL::TELOMERE::LOOP0 {
namespace K=::GLONASS::MANGO::KEEPERS;
namespace M=::GLONASS::MANGO;
namespace T=::DAVINCI::OPTIMAL::THAIZARKEEPERS;
inline constexpr U SCALE=100000,SIGNAL=60000,RX_MAX=133000,INCREMENT=7,MAX_EXTRA=300000;
inline constexpr U MAX_ROUNDS=(MAX_EXTRA+INCREMENT-1)/INCREMENT;
static_assert(MAX_ROUNDS==42858);
enum class STATE:unsigned { HOLD=1,REJECTED,READY,EXHAUSTED };
enum class OP:unsigned { PUNT=1,REGENERATE };
constexpr bool SAME_CLOCK(T::CLOCK a,T::CLOCK b) noexcept {
 return a.seconds==b.seconds&&a.femtoseconds==b.femtoseconds;
}
struct ANCHOR {
 U epoch{},revision{},receipt{},coil_receipt{};
 K::FRAME frame{};
};
constexpr bool SAME_ANCHOR(const ANCHOR& a,const ANCHOR& b) noexcept {
 return a.epoch==b.epoch&&a.revision==b.revision&&a.receipt==b.receipt&&
 a.coil_receipt==b.coil_receipt&&K::EQUAL(a.frame,b.frame);
}
constexpr bool VALID_ANCHOR(const M::TIMELINE& history,const ANCHOR& a) noexcept {
 if(!a.epoch||!a.revision||a.revision>63||!a.receipt||!a.coil_receipt)return false;
 M::SEASON s{};
 return history.READ_SEASON(static_cast<unsigned>(a.revision),s)&&
 s.epoch==a.epoch&&s.receipt==a.receipt&&a.frame.size&&
 K::EQUAL(a.frame,K::PREPARE(history,static_cast<unsigned>(a.revision)));
}
struct SNAPSHOT {
 T::CLOCK clock{};
 U reserve=MAX_EXTRA,extra{},rounds{},revision{},receipt{};
};
constexpr bool SAME_SNAPSHOT(const SNAPSHOT& a,const SNAPSHOT& b) noexcept {
 return SAME_CLOCK(a.clock,b.clock)&&a.reserve==b.reserve&&a.extra==b.extra&&
 a.rounds==b.rounds&&a.revision==b.revision&&a.receipt==b.receipt;
}
struct EVENT {
 ANCHOR anchor{};
 OP operation{};
 SNAPSHOT before{},after{};
 U duration_fs{},rounds{},rx_gain{},repair_receipt{};
};
constexpr bool SAME_EVENT(const EVENT& a,const EVENT& b) noexcept {
 return SAME_ANCHOR(a.anchor,b.anchor)&&a.operation==b.operation&&
 SAME_SNAPSHOT(a.before,b.before)&&SAME_SNAPSHOT(a.after,b.after)&&
 a.duration_fs==b.duration_fs&&a.rounds==b.rounds&&a.rx_gain==b.rx_gain&&
 a.repair_receipt==b.repair_receipt;
}
// Pure checked transition. No wall clock, network, or disk IO.
constexpr STATE TRANSITION(const SNAPSHOT& before,OP op,U rounds,U duration,U rx,
 U receipt,U repair,SNAPSHOT& out) noexcept {
 if(!T::VALID(before.clock)||before.reserve>MAX_EXTRA||before.extra!=MAX_EXTRA-before.reserve||
 before.rounds>MAX_ROUNDS||!receipt||receipt==before.receipt||before.revision==~U(0)||
 !duration||rx<SCALE||rx>RX_MAX)return STATE::REJECTED;
 auto next=before;
 if(op==OP::PUNT){
  if(!rounds||repair||rounds>MAX_ROUNDS-before.rounds)return STATE::REJECTED;
  if(!before.reserve)return STATE::EXHAUSTED;
  const U needed=(before.reserve+INCREMENT-1)/INCREMENT;
  if(rounds>needed||duration<rounds)return STATE::REJECTED;
  U amount=rounds*INCREMENT;if(amount>before.reserve)amount=before.reserve;
  next.reserve-=amount;next.extra+=amount;next.rounds+=rounds;
 }else if(op==OP::REGENERATE){
  if(rounds||!repair||repair==receipt||repair==before.receipt)return STATE::REJECTED;
  next.reserve=MAX_EXTRA;next.extra=0;next.rounds=0;
 }else return STATE::REJECTED;
 if(!T::ADD(next.clock,duration))return STATE::HOLD;
 ++next.revision;next.receipt=receipt;out=next;return STATE::READY;
}
class SCHEDULER {
 ANCHOR anchor_{};
 COIL coil_{};
 SNAPSHOT current_{};
 EVENT log_[128]{};
 unsigned count_{},acknowledged_{};
 U minimum_regeneration_fs_{};
 bool initialized_=false;
 constexpr bool USED(U receipt)const noexcept {
  if(receipt==anchor_.receipt||receipt==anchor_.coil_receipt)return true;
  for(unsigned i=0;i<count_;++i)
   if(log_[i].after.receipt==receipt||log_[i].repair_receipt==receipt)return true;
  return false;
 }
 constexpr STATE APPEND(OP op,U rounds,U duration,U rx,U receipt,U repair) noexcept {
  if(!initialized_||!receipt||USED(receipt)||(repair&&USED(repair)))return STATE::REJECTED;
  SNAPSHOT next{};
  auto q=TRANSITION(current_,op,rounds,duration,rx,receipt,repair,next);
  if(q!=STATE::READY)return q;
  if(count_==128||acknowledged_!=count_)return STATE::HOLD;
  log_[count_++]={anchor_,op,current_,next,duration,rounds,rx,repair};current_=next;
  return STATE::READY;
 }
public:
 SCHEDULER()=default;
 SCHEDULER(const SCHEDULER&)=delete;
 SCHEDULER& operator=(const SCHEDULER&)=delete;
 constexpr STATE START(const M::TIMELINE& history,const ANCHOR& a,const COIL& c,
 const WITNESS& w,T::CLOCK start,U minimum_regeneration_fs) noexcept {
  if(initialized_||!T::VALID(start)||!minimum_regeneration_fs||
     !VALID_ANCHOR(history,a)||a.coil_receipt!=c.receipt)return STATE::REJECTED;
  auto q=RECONCILE(c,w);
  if(q!=STATUS::READY)return q==STATUS::HOLD?STATE::HOLD:STATE::REJECTED;
  anchor_=a;coil_=c;current_.clock=start;minimum_regeneration_fs_=minimum_regeneration_fs;
  initialized_=true;return STATE::READY;
 }
 constexpr SNAPSHOT READ()const noexcept{return current_;}
 constexpr unsigned COUNT()const noexcept{return count_;}
 constexpr unsigned ACKNOWLEDGED()const noexcept{return acknowledged_;}
 constexpr bool READ_EVENT(unsigned revision,EVENT& out)const noexcept {
  if(!revision||revision>count_)return false;
  out=log_[revision-1];return true;
 }
 // Batch of sequential completed RTTs, with constant measured RTT supplied.
 // No speculative credit; total duration checked before mutation.
 constexpr STATE PUNT(U rounds,U rtt_fs,U rx,U receipt) noexcept {
  if(!rounds||!rtt_fs||rounds>MAX_ROUNDS||rtt_fs>~U(0)/rounds)return STATE::REJECTED;
  return APPEND(OP::PUNT,rounds,rounds*rtt_fs,rx,receipt,0);
 }
 // Regeneration requires exact original coil reconciliation and an independently
 // supplied repair receipt. Duration is supplied elapsed recovery time.
 constexpr STATE REGENERATE(const WITNESS& w,U elapsed_fs,U receipt,U repair) noexcept {
  if(!initialized_||!repair||!receipt||USED(receipt)||USED(repair)||repair==receipt)return STATE::REJECTED;
  auto q=RECONCILE(coil_,w);
  if(q==STATUS::REJECTED)return STATE::REJECTED;
  if(q!=STATUS::READY||elapsed_fs<minimum_regeneration_fs_)return STATE::HOLD;
  return APPEND(OP::REGENERATE,0,elapsed_fs,SCALE,receipt,repair);
 }
 // External readback evidence only. Does not claim native fsync or authentication.
 constexpr STATE ACK(const EVENT& readback,EVIDENCE durability) noexcept {
  if(durability!=EVIDENCE::SUPPORTED&&durability!=EVIDENCE::UNKNOWN)return STATE::REJECTED;
  if(acknowledged_>=count_||!SAME_EVENT(log_[acknowledged_],readback))return STATE::REJECTED;
  if(durability==EVIDENCE::UNKNOWN)return STATE::HOLD;
  ++acknowledged_;return STATE::READY;
 }
};
}
