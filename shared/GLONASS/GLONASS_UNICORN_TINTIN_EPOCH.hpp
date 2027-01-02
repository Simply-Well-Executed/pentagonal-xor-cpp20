// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_TEMBER.hpp"
#include "GLONASS_UNICORN_HERTZMARK.hpp"
namespace GLONASS::UNICORN::TINTIN_EPOCH {
using U=unsigned long long;
// Native clock ticks remain exact rational seconds; never infer UTC or
// cross-clock offset from elapsed ticks. Clock ID and generation are local custody.
struct CLOCK {U source{},generation{},ticks_per_second{};};
struct STAMP {CLOCK clock{};U ticks{};};
struct RATIO {U numerator{},denominator{};};
constexpr bool valid(CLOCK c) noexcept {return c.source&&c.generation&&c.ticks_per_second;}
constexpr bool same(CLOCK a,CLOCK b) noexcept {
 return a.source==b.source&&a.generation==b.generation&&a.ticks_per_second==b.ticks_per_second;
}
constexpr U gcd(U a,U b) noexcept {while(b){U r=a%b;a=b;b=r;}return a;}
constexpr bool elapsed(STAMP a,STAMP b,RATIO& out) noexcept {
 if(!valid(a.clock)||!same(a.clock,b.clock)||b.ticks<a.ticks)return false;
 U n=b.ticks-a.ticks,d=a.clock.ticks_per_second,g=gcd(n,d);
 out={n/g,d/g};return true;
}
// Logical beat and native clock timestamp are distinct units. Mapping is
// admissible only if exact and representable; no rounding to fake agreement.
constexpr bool beat_at(STAMP origin,STAMP now,unsigned hz,U& out) noexcept {
 RATIO r{};if(!hz||hz>HERTZMARK::MAX_HZ||!elapsed(origin,now,r))return false;
 U g=gcd(hz,r.denominator),m=hz/g,d=r.denominator/g;
 if(d!=1||r.numerator>~U{0}/m)return false;
 out=r.numerator*m;return true;
}
struct ID {U model{},source{},session{},epoch{},revision{};};
constexpr bool valid(ID x) noexcept {return x.model&&x.source&&x.session&&x.revision;}
constexpr bool same(ID a,ID b) noexcept {
 return a.model==b.model&&a.source==b.source&&a.session==b.session&&a.epoch==b.epoch&&a.revision==b.revision;
}
struct PEER {U source{},session{};};
struct ACK {ID id{};PEER peer{};U witness{};};
struct RECEIPT {ID id{};U observed{};};
// Fixed local roster, explicit witness labels. Labels are not signatures.
// All configured dependencies must attest the same full model identity.
// No distributed consensus, clock synchronization or network authority claim.
class EPOCH {
 PEER peers_[64]{};U witness_[64]{};
 ID pending_{},committed_{};U mask_{};unsigned count_{};
 bool active_{},ready_{};
public:
 constexpr bool initialize(const PEER* peers,unsigned count) noexcept {
  if(ready_||!peers||!count||count>64)return false;
  for(unsigned i=0;i<count;++i){
   if(!peers[i].source||!peers[i].session)return false;
   for(unsigned j=0;j<i;++j)if(peers[i].source==peers[j].source)return false;
  }
  for(unsigned i=0;i<count;++i)peers_[i]=peers[i];
  count_=count;ready_=true;return true;
 }
 constexpr bool begin(ID id,U beat) noexcept {
  if(!ready_||!valid(id)||TEMBER::spot(beat)!=TEMBER::SPOT::SYN||
     beat/TEMBER::GRID!=id.epoch)return false;
  if(pending_.revision&&(id.model!=pending_.model||id.source!=pending_.source||
     id.session!=pending_.session||id.epoch<=pending_.epoch))return false;
  if(id.revision<=committed_.revision)return false;
  pending_=id;mask_=0;for(auto& w:witness_)w=0;active_=true;return true;
 }
 constexpr bool acknowledge(ACK a,U beat) noexcept {
  if(!active_||!same(a.id,pending_)||beat/TEMBER::GRID!=pending_.epoch||
     TEMBER::spot(beat)!=TEMBER::SPOT::ACK||!a.witness)return false;
  for(unsigned i=0;i<count_;++i)if(witness_[i]==a.witness)return false;
  for(unsigned i=0;i<count_;++i)if(peers_[i].source==a.peer.source&&peers_[i].session==a.peer.session){
   U bit=U{1}<<i;if(mask_&bit)return false;
   mask_|=bit;witness_[i]=a.witness;return true;
  }
  return false;
 }
 constexpr bool commit(U beat,RECEIPT& out) noexcept {
  if(!active_||beat/TEMBER::GRID!=pending_.epoch||TEMBER::spot(beat)!=TEMBER::SPOT::SYN_ACK)return false;
  U required=count_==64?~U{0}:(U{1}<<count_)-1;
  if(mask_!=required)return false;
  committed_=pending_;active_=false;out={committed_,mask_};return true;
 }
};
constexpr bool regression() noexcept {
 CLOCK c{1,2,3};RATIO r{};
 if(!elapsed({c,10},{c,12},r)||r.numerator!=2||r.denominator!=3||
 elapsed({c,12},{c,10},r)||elapsed({c,10},{{1,3,3},12},r))return false;
 U beat=9;
 if(beat_at({c,10},{c,11},1,beat)||beat!=9||
 !beat_at({c,10},{c,12},3,beat)||beat!=2||
 beat_at({{1,1,1},0},{{1,1,1},~U{0}},2,beat))return false;
 EPOCH e;PEER peers[2]={{10,1},{20,2}};ID id{1,2,3,0,7};RECEIPT rec{};
 if(!e.initialize(peers,2)||!e.begin(id,39)||e.commit(156,rec)||
 !e.acknowledge({id,peers[0],1},78)||e.acknowledge({id,peers[1],1},78)||
 e.acknowledge({id,{20,1},2},78)||e.commit(156,rec)||
 !e.acknowledge({id,peers[1],2},78)||!e.commit(156,rec)||rec.observed!=3||
 !same(rec.id,id)||e.commit(156,rec)||e.begin(id,39))return false;
 ++id.epoch;++id.revision;
 return e.begin(id,339)&&!e.acknowledge({id,peers[0],3},78)&&
 !e.commit(456,rec)&&rec.id.revision==7;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,CLOCK_SYNC_VERIFIED=false,
 WITNESSES_AUTHENTICATED=false,DISTRIBUTED_CONSENSUS=false,RELEASE_HOLD=true;
}
