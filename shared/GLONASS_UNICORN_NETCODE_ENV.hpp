// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_TEMBER.hpp"
#include "GLONASS_UNICORN_CRITTER_WINDOW.hpp"
namespace GLONASS::UNICORN::NETCODE_ENV {
using U=unsigned long long;
namespace J=CRITTER_WINDOW;
using GAME=TEMBER::GAME;
enum class LINK:unsigned {LAN,WAN,LTE};
struct PROFILE {unsigned updates_hz{},presentation_hz{};U jitter_ns{},rtt_ns{},queue_bytes{};};
// Proposed policy targets only, not measured link characteristics.
constexpr bool profile(GAME game,LINK link,PROFILE& out) noexcept {
 if(static_cast<unsigned>(game)>3||static_cast<unsigned>(link)>2)return false;
 auto p=TEMBER::profile(game,link==LINK::LAN?TEMBER::LINK::LAN:TEMBER::LINK::WAN);
 PROFILE r{p.updates_hz,p.presentation_hz,p.jitter_budget_ns,p.rtt_target_ns,65536};
 if(link==LINK::WAN)r.queue_bytes=131072;
 if(link==LINK::LTE){r.queue_bytes=131072;r.rtt_ns+=40000000ULL;r.jitter_ns+=10000000ULL;}
 out=r;return true;
}
constexpr bool add(U a,U b,U& out) noexcept {
 if(b>~U{0}-a)return false;out=a+b;return true;
}
// All quantities are disjoint application payload bytes in one interval.
// Offered = admitted + refused. Before + admitted = delivered + dropped + after.
// Delivered must be unique verified payload, not transmitted/retried wire bytes.
struct INTERVAL {U source{},session{},sequence{},begin_ns{},end_ns{};
 U offered{},admitted{},refused{},delivered{},dropped{},after{},wire_bytes{};};
struct RATIO {U numerator{},denominator{};}; // bytes per nanosecond, exact
struct REPORT {U queued{},refused{},dropped{};RATIO goodput{};bool jitter_eligible{};};
class QUEUE {
 PROFILE p_{};U source_{},session_{},sequence_{},end_{},queued_{};
 bool ready_{};
public:
 constexpr bool initialize(GAME game,LINK link,U source,U session,U start,U initial) noexcept {
  PROFILE p{};
  if(ready_||!source||!session||!profile(game,link,p)||initial>p.queue_bytes)return false;
  p_=p;source_=source;session_=session;end_=start;queued_=initial;ready_=true;return true;
 }
 constexpr U queued() const noexcept{return queued_;}
 // Caller must independently bind jitter report and delivery evidence to
 // this source/session and interval. No live IO, allocation or scheduler.
 constexpr bool observe(const INTERVAL& x,const J::REPORT& jitter,REPORT& out) noexcept {
  if(!ready_||x.source!=source_||x.session!=session_||sequence_==~U{0}||
     x.sequence!=sequence_+1||x.begin_ns!=end_||x.end_ns<=x.begin_ns||
     x.delivered>x.wire_bytes||x.after>p_.queue_bytes)return false;
  U offered{},available{},used{};
  if(!add(x.admitted,x.refused,offered)||offered!=x.offered||
     !add(queued_,x.admitted,available)||available>p_.queue_bytes||
     !add(x.delivered,x.dropped,used)||!add(used,x.after,used)||used!=available)return false;
  // Conservative batch policy: admission precedes service, so peak <= cap.
  bool eligible=jitter.state==J::STATE::WITHIN&&jitter.count&&
    jitter.peak_ns<=p_.jitter_ns&&jitter.last_ns>=x.begin_ns&&jitter.last_ns<=x.end_ns;
  REPORT r{x.after,x.refused,x.dropped,{x.delivered,x.end_ns-x.begin_ns},eligible};
  queued_=x.after;sequence_=x.sequence;end_=x.end_ns;out=r;return true;
 }
};
constexpr bool regression() noexcept {
 PROFILE p{};
 for(unsigned g=0;g<4;++g)for(unsigned l=0;l<3;++l)
  if(!profile(static_cast<GAME>(g),static_cast<LINK>(l),p)||!p.updates_hz||!p.queue_bytes)return false;
 if(profile(static_cast<GAME>(4),LINK::LAN,p)||profile(GAME::FPS,static_cast<LINK>(3),p))return false;
 QUEUE q;REPORT r{};J::REPORT j{J::STATE::WITHIN,2,1,2,100};
 if(q.initialize(GAME::FPS,LINK::LAN,1,2,0,65537)||
 !q.initialize(GAME::FPS,LINK::LAN,1,2,0,100))return false;
 INTERVAL x{1,2,1,0,100,1000,800,200,500,100,300,700};
 if(!q.observe(x,j,r)||q.queued()!=300||r.goodput.numerator!=500||
 r.goodput.denominator!=100||!r.jitter_eligible||q.observe(x,j,r))return false;
 x={1,2,2,100,200,100,100,0,200,0,200,200};
 auto bad=x;bad.after=201;
 if(q.observe(bad,j,r)||q.queued()!=300||r.queued!=300)return false;
 bad=x;bad.session=3;if(q.observe(bad,j,r))return false;
 bad=x;bad.admitted=~U{0};bad.offered=~U{0};
 if(q.observe(bad,j,r))return false;
 j.state=J::STATE::STALE;
 return q.observe(x,j,r)&&!r.jitter_eligible&&q.queued()==200;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,NETWORK_MEASURED=false,LIVE_IO=false,RELEASE_HOLD=true;
}
