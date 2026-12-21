// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_EVIDENCE_QUALIFICATION.hpp"
#include "GLONASS_NETWORK_QUALIFICATION.hpp"
namespace GLONASS::SIDECHANNEL {
namespace F=UNICORN::PENTIBIT_FRAME;
namespace E=EVIDENCE_QUALIFICATION;
namespace N=UNICORN::NOVETRAINBONED;
using U=F::U;
inline constexpr bool NATIVE_QUALIFIED=false,LIVE_IO=false,AUTHENTICATED=false,RELEASE_HOLD=true;
// Logical ticks: exactly three units per main period, not UTC or physical clock sync.
enum class PHASE:unsigned {SYN_ACK,MAIN,SYN};
constexpr PHASE phase(U tick) noexcept {return static_cast<PHASE>(tick%3);}
struct Q {U source{},session{},route{},generation{},agreement{};unsigned hz{};};
constexpr bool valid(Q q) noexcept {
 return q.source&&q.session&&q.route&&q.generation&&q.agreement&&q.hz&&q.hz<=10000;
}
constexpr bool same(Q a,Q b) noexcept {
 return a.source==b.source&&a.session==b.session&&a.route==b.route&&
 a.generation==b.generation&&a.agreement==b.agreement&&a.hz==b.hz;
}
struct PERIOD {U numerator{},denominator{};};
constexpr bool third(Q q,PERIOD& out) noexcept {
 if(!valid(q))return false;out={1,3ULL*q.hz};return true;
}
// Nonnegative integer logical-time profile, no modular wrapping or text parsing.
template<unsigned K> struct ARRAY_ABC {unsigned char A[K]{},B[K]{},C[K]{};};
template<unsigned K> constexpr bool quadratic(const ARRAY_ABC<K>& a,U t,U (&out)[K]) noexcept {
 static_assert(K>=1&&K<=256);
 U tmp[K]{};
 for(unsigned i=0;i<K;++i){
  U x=a.A[i],b=a.B[i],c=a.C[i];
  if(x&&t>(~U{0}-b)/x)return false;
  x=x*t+b;
  if(x&&t>(~U{0}-c)/x)return false;
  tmp[i]=x*t+c;
 }
 for(unsigned i=0;i<K;++i)out[i]=tmp[i];return true;
}
// Proposed ZED meaning: ten-bit packed P,Q; observations remain separate.
// Never equate this projection with the full twenty-bit wire or authentication.
constexpr bool zed(unsigned p,unsigned q,unsigned independent) noexcept {
 return p<32&&q<32&&independent==p+32*q;
}
struct REQUEST {Q q{};F::ID id{};U transaction{},syn_tick{};};
constexpr bool same(REQUEST a,REQUEST b) noexcept {
 return same(a.q,b.q)&&F::same(a.id,b.id)&&a.transaction==b.transaction&&a.syn_tick==b.syn_tick;
}
// Externally serialized single outstanding RPC model. No live networking.
// MAIN baseline and CLEAN candidate are separately copied. Only MAIN can
// replace canonical baseline, with an external current publication witness.
class CHANNEL {
 Q q_{};F::H::PAGE main_{},fresh_{},clean_{};
 REQUEST pending_{};
 U revision_{},last_tick_{},sequence_{},transaction_{},clean_revision_{};
 bool ready_{},active_{};
public:
 CHANNEL()=default;CHANNEL(const CHANNEL&)=delete;CHANNEL& operator=(const CHANNEL&)=delete;
 constexpr bool establish(Q local,Q peer,U revision,U tick,const F::H::PAGE& page,
 bool main_witness) noexcept {
  if(ready_||revision_||!valid(local)||!same(local,peer)||!revision||phase(tick)!=PHASE::MAIN||!main_witness)return false;
  q_=local;revision_=revision;last_tick_=tick;main_=page;ready_=true;return true;
 }
 constexpr bool syn(REQUEST r,const F::FRAME& frame,bool reserved) noexcept {
  if(!ready_||active_||!reserved||!same(r.q,q_)||!F::valid(r.id)||
   r.id.source!=q_.source||r.id.session!=q_.session||r.id.route!=q_.route||
   r.id.base!=revision_||r.id.sequence<=sequence_||r.transaction<=transaction_||
   r.syn_tick<=last_tick_||phase(r.syn_tick)!=PHASE::SYN||
   r.syn_tick>~U{0}-2||r.syn_tick/3!=last_tick_/3||
   frame.data[1]!=static_cast<unsigned char>(F::MODE::SPARSE))return false;
  F::H::PAGE staged{};
  if(!F::decode(frame.data,frame.size,r.id,main_,staged))return false;
  fresh_=staged;pending_=r;active_=true;sequence_=r.id.sequence;
  transaction_=r.transaction;last_tick_=r.syn_tick;return true;
 }
 constexpr bool syn_ack(REQUEST r,U tick,const E::D::CLAIM (&claims)[5],
 unsigned p,unsigned q,unsigned independent_zed,const F::H::PAGE& oracle) noexcept {
  if(!ready_||!active_||!same(r,pending_)||tick!=r.syn_tick+1||
   phase(tick)!=PHASE::SYN_ACK||!E::eligible(r.id,r.transaction,claims)||
   !zed(p,q,independent_zed)||!F::H::equal(fresh_,oracle))return false;
  clean_=fresh_;clean_revision_=r.id.next;fresh_={};pending_={};
  active_=false;last_tick_=tick;return true;
 }
 constexpr bool main_update(Q q,U tick,U revision,const F::H::PAGE& page,
 bool publication_witness,bool staging_released) noexcept {
  if(!ready_||!same(q,q_)||phase(tick)!=PHASE::MAIN||tick<=last_tick_||
   revision<=revision_||!publication_witness||(active_&&!staging_released))return false;
  main_=page;revision_=revision;last_tick_=tick;active_=false;
  pending_={};fresh_={};clean_={};clean_revision_=0;return true;
 }
 constexpr bool main_snapshot(F::H::PAGE& out) const noexcept {
  if(!ready_)return false;out=main_;return true;
 }
 constexpr bool clean_snapshot(F::H::PAGE& out,U& revision) const noexcept {
  if(!ready_||!clean_revision_)return false;out=clean_;revision=clean_revision_;return true;
 }
 constexpr bool invalidate(bool quiescent) noexcept {
  if(!ready_||!quiescent)return false;
  // Terminal object: cannot re-establish by recycling replay high-water.
  active_=false;pending_={};fresh_={};clean_={};clean_revision_=0;ready_=false;q_={};
  return true;
 }
};
constexpr bool arithmetic_regression() noexcept {
 ARRAY_ABC<2> a{{1,0},{2,0},{3,0}};U out[2]{99,99};
 if(!quadratic(a,4,out)||out[0]!=27||out[1]||
 quadratic(a,~U{0},out)||out[0]!=27)return false;
 for(unsigned p=0;p<32;++p)for(unsigned q=0;q<32;++q){
  unsigned word{};if(!N::fusion({p,q,0},word)||!zed(p,q,word)||zed(p,q,word+1))return false;
 }
 return phase(0)==PHASE::SYN_ACK&&phase(1)==PHASE::MAIN&&phase(2)==PHASE::SYN;
}
static_assert(arithmetic_regression());
inline bool regression() noexcept {
 Q q{1,2,9,3,4,60};PERIOD period{};
 if(!third(q,period)||period.numerator!=1||period.denominator!=180)return false;
 F::H::PAGE base{},target{},out{};target.word[0]=7;U rev{};
 F::ID id{1,2,9,1,2,1};F::FRAME frame{};if(!F::encode(id,base,target,frame))return false;
 REQUEST r{q,id,7,2};CHANNEL c;
 auto wrong=q;++wrong.agreement;
 if(c.syn(r,frame,true)||c.establish(q,wrong,1,1,base,true)||
 !c.establish(q,q,1,1,base,true)||c.syn(r,frame,false)||!c.syn(r,frame,true)||
 c.clean_snapshot(out,rev)||!c.main_snapshot(out)||!F::H::equal(out,base))return false;
 E::D::CLAIM claims[5]{};
 for(unsigned i=0;i<5;++i)claims[i]={static_cast<E::D::GATE>(i),id,7,i+1,E::D::STATE::ACCEPTED};
 if(c.syn_ack(r,2,claims,1,2,65,target)||c.syn_ack(r,4,claims,1,2,65,target)||
 c.syn_ack(r,3,claims,1,2,64,target)||c.syn_ack(r,3,claims,1,2,65,base)||
 !c.syn_ack(r,3,claims,1,2,65,target)||!c.clean_snapshot(out,rev)||rev!=2||
 !F::H::equal(out,target)||!c.main_snapshot(out)||!F::H::equal(out,base)||
 c.syn_ack(r,3,claims,1,2,65,target)||!c.main_update(q,4,2,target,true,true)||
 c.clean_snapshot(out,rev)||!c.main_snapshot(out)||!F::H::equal(out,target)||
 !c.invalidate(true)||c.syn(r,frame,true))return false;
 return arithmetic_regression();
}
}
