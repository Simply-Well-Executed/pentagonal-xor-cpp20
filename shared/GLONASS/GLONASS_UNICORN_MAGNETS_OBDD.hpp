// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_NETCODE_ENV.hpp"
namespace GLONASS::UNICORN::MAGNETS_OBDD {
using U=unsigned long long;
inline constexpr unsigned GON=64,MAX_NODES=128;
static_assert(GON==TEMBER::GON&&sizeof(U)==8);
// An ordered decision diagram over six bits of a logical topic coordinate.
// Terminals 0/1 reject/accept. Node references 2..129, children earlier.
// Canonical reduced form is not asserted; bounded ordering is validated.
struct NODE {unsigned variable{},low{},high{};};
struct OBDD {NODE nodes[MAX_NODES]{};unsigned count{},root{};};
constexpr bool valid(const OBDD& d) noexcept {
 if(d.count>MAX_NODES||d.root>d.count+1)return false;
 for(unsigned i=0;i<d.count;++i){
  const auto& n=d.nodes[i];
  if(n.variable>=6||n.low>=i+2||n.high>=i+2||n.low==n.high)return false;
  if(n.low>=2&&d.nodes[n.low-2].variable<=n.variable)return false;
  if(n.high>=2&&d.nodes[n.high-2].variable<=n.variable)return false;
 }
 return true;
}
constexpr bool evaluate(const OBDD& d,unsigned topic,bool& out) noexcept {
 if(topic>=GON||!valid(d))return false;
 unsigned r=d.root;
 for(unsigned i=0;i<6&&r>=2;++i){
  const auto& n=d.nodes[r-2];
  r=(topic&(1U<<n.variable))?n.high:n.low;
 }
 if(r>=2)return false;
 out=r==1;return true;
}
// Independent peer identity and session, not a geometric coordinate or owner.
// Interests are an explicit logical subscription mask; default is no interest.
struct PEER {U identity{},session{},interests{},credit_bytes{};};
struct DIRECTORY {PEER peers[GON]{};unsigned count{};U epoch{};};
constexpr bool valid(const DIRECTORY& d) noexcept {
 if(!d.epoch||d.count>GON)return false;
 for(unsigned i=0;i<d.count;++i){
  const auto& p=d.peers[i];
  if(!p.identity||!p.session)return false;
  for(unsigned j=0;j<i;++j)if(d.peers[j].identity==p.identity)return false;
 }
 return true;
}
struct REQUEST {U source{},session{},epoch{},payload{},overhead{},budget{};unsigned topic{};};
struct PLAN {U selected{},deferred{},charged{},remaining{};};
// Deterministic directory-order planning; no credit mutation or live send.
// Source must be independently registered; never route back to source.
// Charge payload and overhead for each selected recipient, including copies.
constexpr bool plan(const DIRECTORY& d,const OBDD& policy,const REQUEST& q,PLAN& out) noexcept {
 bool allowed=false;U cost{};
 if(!valid(d)||q.epoch!=d.epoch||!q.source||!q.session||!q.payload||
 !NETCODE_ENV::add(q.payload,q.overhead,cost)||!evaluate(policy,q.topic,allowed))return false;
 bool source=false;
 for(unsigned i=0;i<d.count;++i)
  if(d.peers[i].identity==q.source&&d.peers[i].session==q.session)source=true;
 if(!source)return false;
 PLAN p{};p.remaining=q.budget;
 if(allowed)for(unsigned i=0;i<d.count;++i){
  const auto& peer=d.peers[i];
  if(peer.identity==q.source||!(peer.interests&(U{1}<<q.topic)))continue;
  U bit=U{1}<<i;
  if(cost>peer.credit_bytes||cost>p.remaining){p.deferred|=bit;continue;}
  p.selected|=bit;p.remaining-=cost;p.charged+=cost;
 }
 out=p;return true;
}
constexpr bool regression() noexcept {
 OBDD b{};b.count=1;b.root=2;b.nodes[0]={0,0,1};
 bool accept=false;
 for(unsigned i=0;i<GON;++i)if(!evaluate(b,i,accept)||accept!=bool(i&1))return false;
 if(evaluate(b,GON,accept))return false;
 auto bad=b;bad.nodes[0].high=2;if(valid(bad))return false;
 bad=b;bad.count=2;bad.root=3;bad.nodes[1]={1,0,2};if(valid(bad))return false;
 DIRECTORY d{};d.epoch=7;d.count=4;
 d.peers[0]={10,1,~U{0},100};
 d.peers[1]={20,1,2,100};d.peers[2]={30,1,2,9};d.peers[3]={40,1,2,100};
 REQUEST q{10,1,7,8,2,15,1};PLAN p{};
 if(!plan(d,b,q,p)||p.selected!=2||p.deferred!=12||p.charged!=10||p.remaining!=5)return false;
 q.budget=20;if(!plan(d,b,q,p)||p.selected!=10||p.deferred!=4||p.charged!=20||p.remaining)return false;
 q.session=2;if(plan(d,b,q,p)||p.selected!=10)return false;q.session=1;
 q.epoch=8;if(plan(d,b,q,p))return false;q.epoch=7;
 q.payload=~U{0};if(plan(d,b,q,p))return false;q.payload=8;
 q.topic=0;if(!plan(d,b,q,p)||p.selected||p.charged||p.remaining!=20)return false;
 d.peers[3].identity=20;if(plan(d,b,q,p))return false;
 DIRECTORY full{};full.epoch=1;full.count=GON;
 for(unsigned i=0;i<GON;++i)full.peers[i]={U(i)+1,1,~U{0},1};
 return plan(full,{ {},0,1 },{1,1,1,1,0,63,63},p)&&
 p.selected==~U{1}&&p.charged==63&&!p.remaining&&!p.deferred;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,LIVE_IO=false,CREDIT_COMMITTED=false,
 IDENTITY_AUTHENTICATED=false,RELEASE_HOLD=true;
}
