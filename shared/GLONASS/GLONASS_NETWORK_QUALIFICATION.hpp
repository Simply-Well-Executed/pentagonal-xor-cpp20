// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_NETCODE_ENV.hpp"
#include "GLONASS_UNICORN_LACP_DRYRUN.hpp"
#include "GLONASS_UNICORN_TINTIN_EPOCH.hpp"
namespace GLONASS::NETWORK_QUALIFICATION {
namespace H=UNICORN::HERTZMARK;
namespace J=UNICORN::CRITTER_WINDOW;
namespace N=UNICORN::NETCODE_ENV;
namespace L=UNICORN::LACP_DRYRUN;
using U=H::U;
inline constexpr bool NATIVE_QUALIFIED=false,LIVE_IO=false,RELEASE_HOLD=true;
// Model binds window and queue to one declared epoch and clock pair.
// No clock synchronization, authenticated receipts or network operations.
class SESSION {
 J::WINDOW window_{};
 N::QUEUE queue_{};
 U source_{},session_{},epoch_{},send_clock_{},receive_clock_{};
 bool ready_{};
public:
 constexpr bool initialize(N::GAME game,N::LINK link,J::POLICY policy,
 U source,U session,U epoch,U send_clock,U receive_clock,U start,U initial) noexcept {
  N::PROFILE profile{};
  if(ready_||!source||!session||!epoch||!send_clock||!receive_clock||
   !J::valid(policy)||!N::profile(game,link,profile)||initial>profile.queue_bytes||
   policy.budget_ns>profile.jitter_ns)return false;
  if(!window_.initialize(policy,source,session)||
   !queue_.initialize(game,link,source,session,start,initial))return false;
  source_=source;session_=session;epoch_=epoch;send_clock_=send_clock;
  receive_clock_=receive_clock;ready_=true;return true;
 }
 constexpr bool sample(U epoch,U send_clock,U receive_clock,J::SAMPLE s) noexcept {
  return ready_&&epoch==epoch_&&send_clock==send_clock_&&receive_clock==receive_clock_&&window_.observe(s);
 }
 constexpr bool reanchor(U epoch,U send_clock,U receive_clock,J::SAMPLE s) noexcept {
  return ready_&&epoch==epoch_&&send_clock==send_clock_&&receive_clock==receive_clock_&&window_.reanchor(s);
 }
 constexpr bool interval(U epoch,U receive_clock,const N::INTERVAL& x,N::REPORT& out) noexcept {
  if(!ready_||epoch!=epoch_||receive_clock!=receive_clock_||
   x.source!=source_||x.session!=session_)return false;
  J::REPORT j{};
  if(!window_.inspect(x.end_ns,j))return false;
  return queue_.observe(x,j,out);
 }
 constexpr U queued() const noexcept{return queue_.queued();}
};
// Independent bounded reference for phase accumulation. Restrict elapsed
// to <= 1 second so the direct product is representable.
constexpr bool phase_oracle(unsigned hz,U elapsed,U phase,H::STEP& out) noexcept {
 if(!hz||hz>H::MAX_HZ||elapsed>H::SECOND||phase>=H::SECOND)return false;
 U total=elapsed*hz+phase;out={total/H::SECOND,total%H::SECOND};return true;
}
constexpr bool regression() noexcept {
 SESSION s;N::REPORT r{};
 if(!s.initialize(N::GAME::FPS,N::LINK::LAN,{3,2,10,100},1,2,3,4,5,0,100)||
 !s.sample(3,4,5,{1,2,1,0,0})||s.sample(4,4,5,{1,2,2,20,20})||
 s.sample(3,9,5,{1,2,2,20,20})||
 !s.sample(3,4,5,{1,2,2,20,20})||!s.sample(3,4,5,{1,2,3,40,40}))return false;
 N::INTERVAL x{1,2,1,0,40,100,80,20,100,0,80,120};
 if(s.interval(4,5,x,r)||s.interval(3,6,x,r)||!s.interval(3,5,x,r)||
 !r.jitter_eligible||r.goodput.numerator!=100||r.goodput.denominator!=40||s.queued()!=80||
 s.interval(3,5,x,r))return false;
 x={1,2,2,40,140,0,0,0,0,0,80,0};
 if(!s.interval(3,5,x,r)||r.jitter_eligible||s.queued()!=80)return false;
 if(!s.reanchor(3,4,5,{1,2,5,150,150}))return false;
 return true;
}
static_assert(regression());
inline bool exhaustive() noexcept {
 const U elapsed[]={0,1,16666666,16666667,999999999,1000000000};
 const U phases[]={0,1,999999999};
 for(unsigned hz=1;hz<=H::MAX_HZ;++hz)for(U t:elapsed)for(U p:phases){
  H::STEP a{},b{};
  if(!H::advance({hz},t,p,a)||!phase_oracle(hz,t,p,b)||a.due!=b.due||a.remainder!=b.remainder)return false;
 }
 return true;
}
}
