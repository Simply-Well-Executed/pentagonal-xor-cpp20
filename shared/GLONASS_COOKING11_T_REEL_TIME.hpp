/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_COOKING11_T_ESSENCE.hpp"
namespace GLONASS::COOKING11::T::REEL_TIME {
namespace T=::GLONASS::COOKING11::T;
using U=T::J::U64;
inline constexpr bool RELEASE_HOLD=true;
enum class OP:unsigned { BEGIN,STEP,SAVEPOINT,COMPENSATE,COMMIT,ABORT };
enum class RESULT:unsigned { ACCEPTED,HOLD,REJECTED };
struct RECORD {
 U lsn{},previous{},transaction{},target{};
 OP op{};unsigned before{},after{};
};
constexpr bool SAME(RECORD a,RECORD b) noexcept {
 return a.lsn==b.lsn&&a.previous==b.previous&&a.transaction==b.transaction&&
 a.target==b.target&&a.op==b.op&&a.before==b.before&&a.after==b.after;
}
// One transaction per journal, one writer, no external effects. LSN is not a clock.
// A compensation record denotes an exact seam restoration, not a SQL CLR.
template<unsigned Capacity> class JOURNAL {
 static_assert(Capacity>=2);
 RECORD log_[Capacity]{};
 unsigned count_{};
 T::K::BINDING binding_{};
 T::G::CLOCK origin_{};
 T::ESSENCE essence_;
 T::STATE state_{};
 U transaction_{},base_{};
 bool active_{},started_{};
 constexpr RESULT APPEND(OP op,unsigned after,U target=0) noexcept {
  if(count_>=Capacity||base_>~U{0}-count_-1)return RESULT::HOLD;
  T::STATE next=state_;
  if(op==OP::BEGIN){
   if(started_||!T::ZIPPER(next,essence_,binding_,origin_))return RESULT::REJECTED;
  }else{
   if(!active_||!T::VERIFY(state_,essence_.COREAO(),binding_))return RESULT::REJECTED;
   if(op==OP::STEP){
    if(!T::UNZIPPER(next,essence_,binding_)||next.seam!=after)return RESULT::REJECTED;
   }else if(op==OP::COMPENSATE||op==OP::ABORT){
    if(!T::SEEK(next,essence_.COREAO(),binding_,after))return RESULT::REJECTED;
   }else if(after!=state_.seam)return RESULT::REJECTED;
  }
  const U lsn=base_+count_+1;
  log_[count_]={lsn,count_?log_[count_-1].lsn:0,transaction_,target,op,state_.seam,after};
  ++count_;state_=next;
  if(op==OP::BEGIN){started_=true;active_=true;}
  if(op==OP::COMMIT||op==OP::ABORT)active_=false;
  return RESULT::ACCEPTED;
 }
public:
 constexpr JOURNAL(const T::ESSENCE& e,T::K::BINDING b,T::G::CLOCK origin,U tx,U base=0) noexcept
 :binding_(b),origin_(origin),essence_(e),transaction_(tx),base_(base){}
 JOURNAL(const JOURNAL&)=default;
 JOURNAL& operator=(const JOURNAL&)=delete;
 constexpr unsigned SIZE() const noexcept{return count_;}
 constexpr bool ACTIVE() const noexcept{return active_;}
 constexpr const T::STATE& STATE() const noexcept{return state_;}
 constexpr bool READ(unsigned i,RECORD& out) const noexcept {
  if(i>=count_)return false;out=log_[i];return true;
 }
 constexpr RESULT BEGIN() noexcept {
  if(!transaction_||started_)return RESULT::REJECTED;
  return APPEND(OP::BEGIN,0);
 }
 constexpr RESULT STEP() noexcept {
  if(!active_||state_.seam>=T::N)return RESULT::REJECTED;
  return APPEND(OP::STEP,state_.seam+1);
 }
 constexpr RESULT SAVEPOINT() noexcept {
  if(!active_||state_.seam!=T::MID)return RESULT::REJECTED;
  return APPEND(OP::SAVEPOINT,state_.seam);
 }
 constexpr RESULT ROLLBACK(U target) noexcept {
  if(!active_||!target)return RESULT::REJECTED;
  // Only the latest still-reachable savepoint is supported in R01.
  for(unsigned i=count_;i>0;--i){
   const auto& r=log_[i-1];
   if(r.op!=OP::SAVEPOINT)continue;
   if(r.lsn!=target||r.after>=state_.seam)return RESULT::REJECTED;
   return APPEND(OP::COMPENSATE,r.after,target);
  }
  return RESULT::REJECTED;
 }
 constexpr RESULT COMMIT() noexcept {
  if(!active_||state_.seam!=T::N)return RESULT::REJECTED;
  return APPEND(OP::COMMIT,state_.seam);
 }
 constexpr RESULT ABORT() noexcept {
  if(!active_)return RESULT::REJECTED;
  return APPEND(OP::ABORT,0,log_[0].lsn);
 }
 // Replay validates every supplied record against canonical generated record.
 // Caller should discard a candidate journal after any rejected replay.
 constexpr RESULT REPLAY(RECORD r) noexcept {
  if(count_>=Capacity||base_>~U{0}-count_-1)return RESULT::HOLD;
  if(r.lsn!=base_+count_+1||r.previous!=(count_?log_[count_-1].lsn:0)||
     r.transaction!=transaction_||r.before!=state_.seam)return RESULT::REJECTED;
  JOURNAL candidate(*this);RESULT result=RESULT::REJECTED;
  switch(r.op){
   case OP::BEGIN:result=candidate.BEGIN();break;
   case OP::STEP:result=candidate.STEP();break;
   case OP::SAVEPOINT:result=candidate.SAVEPOINT();break;
   case OP::COMPENSATE:result=candidate.ROLLBACK(r.target);break;
   case OP::COMMIT:result=candidate.COMMIT();break;
   case OP::ABORT:result=candidate.ABORT();break;
  }
  if(result!=RESULT::ACCEPTED)return result;
  if(!SAME(candidate.log_[count_],r))return RESULT::REJECTED;
  log_[count_]=r;++count_;state_=candidate.state_;
  active_=candidate.active_;started_=candidate.started_;
  return RESULT::ACCEPTED;
 }
};
// Volatile logical commit only. No durable log watermark, flush, WAL,
// synchronization, crash-safe disk recovery, or external transaction authority.
}
