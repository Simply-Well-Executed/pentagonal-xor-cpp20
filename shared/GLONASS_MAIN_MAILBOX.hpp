// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEMORYGON_BIND.hpp"
namespace GLONASS::MAIN_MAILBOX {
using U=MEMORYGON_FOUNDATION::U;
inline constexpr bool NATIVE_QUALIFIED=false,PROCESS_ISOLATION=false,RELEASE_HOLD=true;
enum class STATE:unsigned {FREE,QUEUED,INFLIGHT,EXPIRED};
struct ID {U epoch{},serial{},worker{},session{};};
constexpr bool same(ID a,ID b) noexcept {
 return a.epoch==b.epoch&&a.serial==b.serial&&a.worker==b.worker&&a.session==b.session;
}
struct REQUEST {ID id{};U revision{},deadline{},payload{};};
struct SNAPSHOT {U revision{},value{},observed_at{};bool present{};};
struct COUNTS {U admitted{},completed{},cancelled{},outstanding{};};
// Serialized bounded model. No blocking wait, actual IPC or native clock.
// Values are copied, never borrowed; caller proves external lifetime and provenance.
template<unsigned N> class MAILBOX {
 static_assert(N>=1&&N<=64);
 struct SLOT {REQUEST request{};STATE state{};};
 SLOT slots_[N]{};
 U epoch_{},clock_{},now_{},serial_{},admitted_{},completed_{},cancelled_{};
 bool draining_{};
 SNAPSHOT last_{};
 constexpr SLOT* find(ID id) noexcept {
  if(!epoch_||id.epoch!=epoch_||!id.serial)return nullptr;
  for(auto& s:slots_)if(s.state!=STATE::FREE&&same(s.request.id,id))return &s;
  return nullptr;
 }
public:
 constexpr MAILBOX() noexcept=default;
 MAILBOX(const MAILBOX&)=delete;MAILBOX& operator=(const MAILBOX&)=delete;
 constexpr bool initialize(U epoch,U clock,U now) noexcept {
  if(epoch_||!epoch||!clock)return false;
  epoch_=epoch;clock_=clock;now_=now;return true;
 }
 constexpr COUNTS counts() const noexcept {
  return {admitted_,completed_,cancelled_,admitted_-completed_-cancelled_};
 }
 constexpr SNAPSHOT snapshot() const noexcept {return last_;}
 constexpr bool advance(U clock,U now) noexcept {
  if(!epoch_||clock!=clock_||now<now_)return false;
  now_=now;
  for(auto& s:slots_)if(s.state!=STATE::FREE&&now_>s.request.deadline){
   if(s.state==STATE::QUEUED){s={};++cancelled_;}
   else if(s.state==STATE::INFLIGHT)s.state=STATE::EXPIRED;
  }
  return true;
 }
 constexpr bool submit(U worker,U session,U revision,U deadline,U payload,ID& out) noexcept {
  if(!epoch_||draining_||!worker||!session||!revision||deadline<now_||
     serial_==~U{0}||admitted_==~U{0})return false;
  for(auto& s:slots_)if(s.state==STATE::FREE){
   ID id{epoch_,serial_+1,worker,session};
   s={{id,revision,deadline,payload},STATE::QUEUED};
   ++serial_;++admitted_;out=id;return true;
  }return false;
 }
 constexpr bool take(U worker,U session,REQUEST& out) noexcept {
  SLOT* first=nullptr;
  if(!epoch_||draining_)return false;
  for(auto& s:slots_)if(s.state==STATE::QUEUED&&s.request.id.worker==worker&&
   s.request.id.session==session&&(!first||s.request.id.serial<first->request.id.serial))first=&s;
  if(!first)return false;
  first->state=STATE::INFLIGHT;out=first->request;return true;
 }
 // A reply alone is not evidence of quiescence on failure/timeout.
 constexpr bool complete(ID id,U revision,U value,bool witnessed) noexcept {
  auto* s=find(id);
  if(!s||s->state!=STATE::INFLIGHT||!witnessed||revision!=s->request.revision||
     now_>s->request.deadline||(last_.present&&revision<=last_.revision))return false;
  last_={revision,value,now_,true};*s={};++completed_;return true;
 }
 constexpr bool cancel_queued(ID id) noexcept {
  auto* s=find(id);if(!s||s->state!=STATE::QUEUED)return false;
  *s={};++cancelled_;return true;
 }
 // External witness: worker finished and no references/resources remain live.
 constexpr bool acknowledge_stop(ID id,bool quiescent) noexcept {
  auto* s=find(id);
  if(!s||!quiescent||(s->state!=STATE::INFLIGHT&&s->state!=STATE::EXPIRED))return false;
  *s={};++cancelled_;return true;
 }
 constexpr bool drain() noexcept {
  if(!epoch_||draining_)return false;
  draining_=true;
  for(auto& s:slots_)if(s.state==STATE::QUEUED){s={};++cancelled_;}
  return true;
 }
 constexpr bool drained() const noexcept {return draining_&&counts().outstanding==0;}
 constexpr bool age(U clock,U& out) const noexcept {
  if(!last_.present||clock!=clock_)return false;
  out=now_-last_.observed_at;return true;
 }
 constexpr bool audit() const noexcept {
  if(!epoch_||completed_>admitted_||cancelled_>admitted_-completed_)return false;
  U n=0;for(const auto& s:slots_)if(s.state!=STATE::FREE)++n;
  return n==counts().outstanding&&n<=N&&(!last_.present||last_.observed_at<=now_);
 }
};
constexpr bool regression() noexcept {
 MAILBOX<2> m;ID a{},b{},c{99,99,99,99};REQUEST r{};U age=99;
 if(!m.initialize(1,7,100)||!m.submit(2,3,1,105,8,a)||
 !m.submit(2,3,2,110,9,b)||m.submit(2,3,3,120,10,c)||c.epoch!=99||
 m.take(2,4,r)||!m.take(2,3,r)||!same(r.id,a)||
 !m.advance(7,105)||m.complete(a,1,8,false)||!m.complete(a,1,8,true)||
 m.complete(a,1,8,true)||!m.take(2,3,r)||!same(r.id,b)||
 !m.advance(7,111)||m.complete(b,2,9,true)||m.acknowledge_stop(b,false)||
 m.snapshot().revision!=1||m.snapshot().value!=8||m.counts().outstanding!=1||
 m.advance(8,112)||m.advance(7,110)||!m.age(7,age)||age!=6||
 !m.submit(4,5,3,120,10,c)||!m.drain()||m.drained()||
 m.take(4,5,r)||m.submit(4,5,4,120,0,c)||!m.acknowledge_stop(b,true)||
 m.acknowledge_stop(b,true)||!m.drained()||!m.audit())return false;
 const auto n=m.counts();
 return n.admitted==3&&n.completed==1&&n.cancelled==2&&n.outstanding==0&&m.snapshot().value==8;
}
static_assert(regression());
}
