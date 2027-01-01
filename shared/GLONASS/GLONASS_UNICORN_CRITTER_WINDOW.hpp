// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_HERTZMARK.hpp"
namespace GLONASS::UNICORN::CRITTER_WINDOW {
using U=unsigned long long;
inline constexpr unsigned CAP=16;
inline constexpr U SECOND=HERTZMARK::SECOND;
enum class STATE:unsigned {INSUFFICIENT,WITHIN,EXCURSION,STALE};
struct POLICY {unsigned window{},minimum{};U budget_ns{},max_age_ns{};};
struct SAMPLE {U source{},session{},sequence{},send_ns{},recv_ns{};};
struct REPORT {STATE state{};unsigned count{};U peak_ns{},sum_ns{},last_ns{};};
constexpr bool valid(POLICY p) noexcept {
 return p.window&&p.window<=CAP&&p.minimum&&p.minimum<=p.window&&
 p.max_age_ns&&p.budget_ns<=~U{0}/CAP;
}
class WINDOW {
 POLICY p_{};SAMPLE last_{};U values_[CAP]{};
 unsigned count_{},next_{};bool ready_{},anchored_{};
public:
 constexpr bool initialize(POLICY p,U source,U session) noexcept {
  if(ready_||!valid(p)||!source||!session)return false;
  p_=p;last_.source=source;last_.session=session;ready_=true;return true;
 }
 // Source/session fixed; consecutive packets only. A sequence gap requires
 // explicit resynchronization, never a fabricated zero variation.
 constexpr bool observe(SAMPLE s) noexcept {
  if(!ready_||s.source!=last_.source||s.session!=last_.session||!s.sequence)return false;
  if(!anchored_){last_=s;anchored_=true;return true;}
  if(last_.sequence==~U{0}||s.sequence!=last_.sequence+1||
     s.send_ns<=last_.send_ns||s.recv_ns<last_.recv_ns)return false;
  U a=s.send_ns-last_.send_ns,b=s.recv_ns-last_.recv_ns;
  U delta=a>b?a-b:b-a;
  if(delta>~U{0}/CAP)return false;
  // A long unobserved interval invalidates prior window evidence.
  if(b>p_.max_age_ns||a>p_.max_age_ns)return false;
  values_[next_]=delta;next_=(next_+1)%p_.window;
  if(count_<p_.window)++count_;
  last_=s;return true;
 }
 // Explicit same-session recovery after loss or long silence; discard only
 // derived window samples, preserve strict sequence and timestamp progression.
 constexpr bool reanchor(SAMPLE s) noexcept {
  if(!ready_||!anchored_||s.source!=last_.source||s.session!=last_.session||
     s.sequence<=last_.sequence||s.send_ns<=last_.send_ns||
     s.recv_ns<last_.recv_ns)return false;
  for(auto& v:values_)v=0;
  count_=next_=0;last_=s;return true;
 }
 constexpr bool inspect(U now_recv_ns,REPORT& out) const noexcept {
  if(!ready_||(anchored_&&now_recv_ns<last_.recv_ns))return false;
  REPORT r{};r.count=count_;
  if(anchored_)r.last_ns=last_.recv_ns;
  for(unsigned i=0;i<count_;++i){U v=values_[i];r.sum_ns+=v;if(v>r.peak_ns)r.peak_ns=v;}
  if(anchored_&&now_recv_ns-last_.recv_ns>=p_.max_age_ns)r.state=STATE::STALE;
  else if(count_<p_.minimum)r.state=STATE::INSUFFICIENT;
  else r.state=r.peak_ns>p_.budget_ns?STATE::EXCURSION:STATE::WITHIN;
  out=r;return true;
 }
};
// Raw absolute spacing variation, not one-way delay, RTT, or RFC3550 EWMA.
// Equivalent-rate monotonic clocks and authenticated sample provenance are
// external requirements. Recovery means window eligibility, not link repair.
constexpr bool regression() noexcept {
 WINDOW w;REPORT r{};
 if(w.initialize({CAP+1,2,10,100},1,2)||!w.initialize({3,2,10,100},1,2)||
 !w.inspect(0,r)||r.state!=STATE::INSUFFICIENT||
 !w.observe({1,2,1,0,0})||!w.inspect(0,r)||r.count||
 !w.observe({1,2,2,20,40})||!w.inspect(40,r)||r.state!=STATE::INSUFFICIENT||
 !w.observe({1,2,3,40,60})||!w.inspect(60,r)||r.state!=STATE::EXCURSION||r.peak_ns!=20||
 w.observe({1,2,3,60,80})||w.observe({1,3,4,60,80})||
 w.observe({1,2,5,60,80})||w.observe({1,2,4,39,80})||
 !w.observe({1,2,4,60,80})||!w.observe({1,2,5,80,100})||
 !w.inspect(100,r)||r.state!=STATE::WITHIN||r.count!=3||r.sum_ns||
 !w.inspect(200,r)||r.state!=STATE::STALE||w.inspect(99,r)||
 w.observe({1,2,6,200,220})||!w.reanchor({1,2,8,220,240})||
 !w.inspect(240,r)||r.state!=STATE::INSUFFICIENT||r.count||
 w.reanchor({1,2,8,240,260})||!w.observe({1,2,9,240,260})||
 !w.observe({1,2,10,260,280})||!w.inspect(280,r)||r.state!=STATE::WITHIN)return false;
 WINDOW edge;
 return edge.initialize({1,1,0,100},1,2)&&edge.observe({1,2,~U{0}-1,~U{0}-1,~U{0}-1})&&
 edge.observe({1,2,~U{0},~U{0},~U{0}})&&edge.inspect(~U{0},r)&&
 r.state==STATE::WITHIN&&!edge.observe({1,2,0,0,0});
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,NETWORK_MEASURED=false,RELEASE_HOLD=true;
}
