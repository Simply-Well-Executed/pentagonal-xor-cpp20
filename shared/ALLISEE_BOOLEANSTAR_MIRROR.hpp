// SPDX-License-Identifier: 0BSD
#pragma once
#include "ALLISEE_PRINT_LOT19.hpp"
namespace GLONASS::ALLISEE::ODBD::MIRROR {
namespace L=::GLONASS::ALLISEE::ODBD::LOT19;
namespace C=A::T;
using ACCOUNT=P::PIPE_ACCOUNT;
inline constexpr U PROTOCOL=0x4d4952524f520001ULL;
// Observer only: no SERVICE, queue, replica vote, dispatch or mutation capability.
struct SAMPLE {
 U protocol=PROTOCOL,node{},session{},epoch{},sequence{},clock_source{};
 C::CLOCK clock{};
 ACCOUNT account{};
 U attempts{},accepted{},busy{},held{},invalid{},conflicts{},lost{};
};
constexpr bool same_account(const ACCOUNT& a,const ACCOUNT& b) noexcept {
 return a.queue.admitted==b.queue.admitted&&a.queue.transferred==b.queue.transferred&&
 a.queue.cancelled==b.queue.cancelled&&a.queue.pending==b.queue.pending&&
 a.succeeded==b.succeeded&&a.failed==b.failed&&a.in_flight==b.in_flight;
}
constexpr bool equal(const SAMPLE& a,const SAMPLE& b) noexcept {
 return a.protocol==b.protocol&&a.node==b.node&&a.session==b.session&&a.epoch==b.epoch&&
 a.sequence==b.sequence&&a.clock_source==b.clock_source&&a.clock.seconds==b.clock.seconds&&
 a.clock.femtoseconds==b.clock.femtoseconds&&same_account(a.account,b.account)&&
 a.attempts==b.attempts&&a.accepted==b.accepted&&a.busy==b.busy&&a.held==b.held&&
 a.invalid==b.invalid&&a.conflicts==b.conflicts&&a.lost==b.lost;
}
constexpr bool identity(const SAMPLE& s) noexcept {
 return s.protocol==PROTOCOL&&s.node&&s.session&&s.epoch&&s.sequence&&s.clock_source;
}
constexpr bool counters(const SAMPLE& s) noexcept {
 U n=s.attempts;
 const U parts[]={s.accepted,s.busy,s.held,s.invalid,s.conflicts};
 for(U p:parts){if(p>n)return false;n-=p;}
 return !n&&s.accepted==s.account.queue.admitted;
}
// Single serialized owner mailbox reference model. Fixed work, no wait/retry.
// Full drops telemetry only; loss count saturates. Host must serialize access.
template<unsigned N> class MAILBOX {
 static_assert(N>0&&N<=256);
 SAMPLE rows_[N]{};unsigned head_{},count_{};U dropped_{};
public:
 constexpr bool offer(const SAMPLE& s) noexcept {
  if(count_==N){if(dropped_!=~U(0))++dropped_;return false;}
  rows_[(head_+count_)%N]=s;++count_;return true;
 }
 constexpr bool take(SAMPLE& out) noexcept {
  if(!count_)return false;out=rows_[head_];head_=(head_+1)%N;--count_;return true;
 }
 constexpr U dropped() const noexcept{return dropped_;}
 constexpr unsigned pending() const noexcept{return count_;}
};
// Five P gates: ALLISEE identity; FEARYAMID clock; PRINTEXAS conservation;
// ODBD counters and sequence; N+1 independent reconciliation observation.
// Q1 exact sample retrieval; Q2 comparison to separately retained expected sample.
enum class HEALTH { HOLD,HEALTHY,DEGRADED,CONTRADICTED };
struct REPORT {
 A::S::I::WITNESS gate[7]{};
 HEALTH health=HEALTH::HOLD;
 U attempts_delta{},accepted_delta{},busy_delta{},lost_delta{},failed_delta{};
 bool interval_known=false;
};
constexpr bool monotone(const SAMPLE& p,const SAMPLE& s) noexcept {
 return p.node==s.node&&p.session==s.session&&p.epoch==s.epoch&&p.clock_source==s.clock_source&&
 p.sequence<s.sequence&&C::LESS(p.clock,s.clock)&&p.attempts<=s.attempts&&p.accepted<=s.accepted&&
 p.busy<=s.busy&&p.held<=s.held&&p.invalid<=s.invalid&&p.conflicts<=s.conflicts&&p.lost<=s.lost&&
 p.account.queue.admitted<=s.account.queue.admitted&&p.account.queue.transferred<=s.account.queue.transferred&&
 p.account.queue.cancelled<=s.account.queue.cancelled&&p.account.succeeded<=s.account.succeeded&&p.account.failed<=s.account.failed;
}
template<unsigned N> constexpr REPORT inspect(const SAMPLE& s,const SAMPLE* previous,
 const SAMPLE* expected,const REQUEST& request,const REPLICA (&replicas)[N+1],
 bool replica_observed,bool retrieved) noexcept {
 REPORT r{};
 r.gate[0]={true,identity(s)};
 r.gate[1]={true,C::VALID(s.clock)};
 r.gate[2]={true,s.account.conserved()};
 r.gate[3]={true,counters(s)&&(!previous||monotone(*previous,s))};
 const auto status=replica_observed?reconcile<N>(request,replicas):STATUS::HOLD;
 r.gate[4]={replica_observed&&status!=STATUS::HOLD,status==STATUS::READY&&request.session==s.session&&request.epoch==s.epoch};
 r.gate[5]={true,retrieved};
 r.gate[6]={expected!=nullptr,expected&&equal(s,*expected)};
 A::B::STEP steps[7]{};
 bool missing=false,rejected=false;
 for(unsigned i=0;i<7;++i){const auto w=r.gate[i];steps[i]={A::B::OP::AND,w.value,w.present};
  missing|=!w.present;rejected|=w.present&&!w.value;}
 const auto trace=A::B::chain(true,steps,7);
 // A known contradiction is visible even if another gate is missing.
 if(rejected){r.health=HEALTH::CONTRADICTED;return r;}
 if(missing||trace.result.status!=A::B::STATUS::READY||!trace.result.value)return r;
 if(previous){r.interval_known=true;r.attempts_delta=s.attempts-previous->attempts;
  r.accepted_delta=s.accepted-previous->accepted;r.busy_delta=s.busy-previous->busy;
  r.lost_delta=s.lost-previous->lost;r.failed_delta=s.account.failed-previous->account.failed;}
 r.health=(r.busy_delta||r.lost_delta||r.failed_delta||s.account.queue.pending==P::D::LANES)?
 HEALTH::DEGRADED:HEALTH::HEALTHY;
 return r;
}
inline constexpr bool OPERATIONAL_REPLICA=false,VOTING=false,RELEASE_HOLD=true;
}
