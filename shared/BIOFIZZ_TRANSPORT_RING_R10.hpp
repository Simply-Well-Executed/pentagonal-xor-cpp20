/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// Offline single-writer model. Not IEEE 802.5, Cisco REP or Internet QUIC.
namespace GLONASS::BIOFIZZ::TRANSPORT_RING_R10 {
using U=unsigned long long;
inline constexpr unsigned nodes=7,all=(1u<<nodes)-1;
enum class Role:unsigned {XVA,XAT,VELULARI,VEVFA,VECTOR,ACCELERATION,TPS};
enum class Result:unsigned {PASS,REJECTED,HOLD};
struct Topology {unsigned alternate{},failed{};};
constexpr unsigned count(unsigned m) noexcept {unsigned n=0;for(;m;m>>=1)n+=m&1u;return n;}
constexpr bool valid(Topology t) noexcept {return t.alternate<nodes&&!(t.failed&~all);}
constexpr unsigned forwarding(Topology t) noexcept {
 if(!valid(t))return 0;
 return t.failed?all^t.failed:all^(1u<<t.alternate);
}
constexpr bool connected(Topology t) noexcept {return valid(t)&&count(t.failed)<=1;}
struct Route {unsigned count{};unsigned station[nodes]{};};
constexpr bool same(const Route& a,const Route& b) noexcept {
 if(a.count!=b.count)return false;
 for(unsigned i=0;i<nodes;++i)if(a.station[i]!=b.station[i])return false;
 return true;
}
// Adjacent logical stations may use the long physical path when their
// direct edge is blocked. Intermediate forwarding is not token ownership.
constexpr bool route(Topology t,unsigned from,Route& out) noexcept {
 if(!connected(t)||from>=nodes)return false;
 Route z{};z.station[z.count++]=from;
 const unsigned target=(from+1)%nodes,mask=forwarding(t);
 if(mask&(1u<<from))z.station[z.count++]=target;
 else{
  unsigned at=from;
  while(at!=target){
   const unsigned prev=(at+nodes-1)%nodes;
   if(z.count>=nodes||!(mask&(1u<<prev)))return false;
   z.station[z.count++]=prev;at=prev;
  }
 }
 out=z;return true;
}
struct Token {U session{},epoch{},serial{};unsigned owner{};};
constexpr bool same(Token a,Token b) noexcept {
 return a.session==b.session&&a.epoch==b.epoch&&a.serial==b.serial&&a.owner==b.owner;
}
struct State {Topology topology{};Token token{};bool frozen=true;};
constexpr bool valid(const State& s) noexcept {
 return valid(s.topology)&&s.token.session&&s.token.epoch&&s.token.owner<nodes&&
 s.frozen==!connected(s.topology);
}
constexpr bool initialize(U session,unsigned alternate,State& out) noexcept {
 if(!session||alternate>=nodes)return false;
 out={{alternate,0},{session,1,0,0},false};return true;
}
struct Handoff {Token before{},after{};Route path{};};
// Caller serializes a single authoritative state. Preview never mutates it.
constexpr Result propose(const State& s,Token expected,Handoff& out) noexcept {
 if(!valid(s)||!same(expected,s.token))return Result::REJECTED;
 if(s.frozen||s.token.serial==~U{0})return Result::HOLD;
 Handoff z{};z.before=s.token;z.after=s.token;
 ++z.after.serial;z.after.owner=(s.token.owner+1)%nodes;
 if(!route(s.topology,s.token.owner,z.path))return Result::HOLD;
 out=z;return Result::PASS;
}
constexpr Result commit(State& s,const Handoff& supplied) noexcept {
 Handoff z{};const auto r=propose(s,supplied.before,z);if(r!=Result::PASS)return r;
 if(!same(z.after,supplied.after)||!same(z.path,supplied.path))return Result::REJECTED;
 s.token=z.after;return Result::PASS;
}
struct Change {Token before{},after{};Topology old_topology{},new_topology{};unsigned old_mask{},new_mask{};bool frozen{};};
// Explicit supervisor decision, not authentication or real switch state.
// Atomic graph snapshot: no intermediate all-forwarding cycle is modeled.
// Epoch invalidates in-flight handoff receipts; retain owner/serial.
constexpr Result reconfigure(State& s,Token expected,Topology next,bool confirmed,Change& out) noexcept {
 if(!valid(s)||!valid(next)||!same(expected,s.token))return Result::REJECTED;
 if(!confirmed||s.token.epoch==~U{0})return Result::HOLD;
 if(next.alternate==s.topology.alternate&&next.failed==s.topology.failed)return Result::REJECTED;
 Change z{};z.before=s.token;z.old_topology=s.topology;z.new_topology=next;
 z.old_mask=forwarding(s.topology);z.new_mask=forwarding(next);
 State n=s;n.topology=next;++n.token.epoch;n.frozen=!connected(next);
 z.after=n.token;z.frozen=n.frozen;s=n;out=z;return Result::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
