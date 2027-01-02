// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_HYBRIDIZER_SHORTCODE.hpp"
#include "GLONASS_UNICORN_OC7.hpp"
#include "GLONASS_MEMORYGON_ORIGIN.hpp"
namespace GLONASS::UNICORN::HYBRIDIZER::MULTIBUS {
namespace S=SHORTCODE;
namespace O=::GLONASS::MEMORYGON_ORIGIN;
// Externally serialized reference scheduler. Independent FIFO per bus,
// fixed backing, one in-flight head per bus. No physical bus or DMA.
// Admission charges logical transmission bytes once; completion releases
// outstanding reservation, not transmission credit. No automatic retries.
struct WORK {S::ROUTE route{};U payload{},overhead{};};
struct COMPLETION {TICKET custody{};unsigned bus{};U sequence{};bool verified{};};
constexpr bool matches(const WORK& w,const COMPLETION& c) noexcept {
 const auto& r=w.route;
 return c.bus==r.request.bus&&c.sequence==r.request.sequence&&
 c.custody.partition==r.custody.partition&&c.custody.path==r.custody.path&&
 c.custody.generation==r.custody.generation;
}
template<unsigned WIDTH,unsigned DEPTH> class SCHEDULER {
 static_assert(S::valid_width(WIDTH)&&DEPTH>=1&&DEPTH<=64);
 struct CHANNEL {WORK items[DEPTH]{};unsigned head{},count{};bool flying{};U bytes{};};
 CHANNEL lanes_[WIDTH]{};
 S::BRIDGE bridge_{};
 OC7::CREDIT credit_{};
 U limit_{},lane_limit_{},control_reserve_{},used_{};
 bool ready_{};
public:
 SCHEDULER() noexcept=default;
 SCHEDULER(const SCHEDULER&)=delete;
 SCHEDULER& operator=(const SCHEDULER&)=delete;
 // host and staging are disjoint caller-accounted actual memory costs.
 // Outstanding logical bytes are conservatively reserved in addition.
 constexpr bool initialize(U host,U staging,U limit,U lane_limit,U reserve) noexcept {
  if(ready_||!limit||!lane_limit||lane_limit>limit||reserve>=limit||
     reserve>OC7::BYTES_SEC||sizeof(SCHEDULER)>O::BANK)return false;
  U total{};
  if(!O::accounted(1,{limit,sizeof(SCHEDULER),staging,host},total))return false;
  limit_=limit;lane_limit_=lane_limit;control_reserve_=reserve;ready_=true;return true;
 }
 constexpr bool advance(U beat) noexcept {return ready_&&credit_.advance(beat);}
 constexpr U outstanding() const noexcept{return used_;}
 constexpr U available() const noexcept{return credit_.available();}
 constexpr unsigned pending(unsigned bus) const noexcept{return bus<WIDTH?lanes_[bus].count:0;}
 constexpr bool submit(const WORK& w,const S::CAPABILITY& cap,const CUSTODY& custody) noexcept {
  unsigned b=w.route.request.bus;
  if(!ready_||b>=WIDTH||!w.payload||w.payload>limit_||w.overhead>limit_-w.payload)return false;
  U n=w.payload+w.overhead;auto& l=lanes_[b];
  if(l.count==DEPTH||n>lane_limit_-l.bytes||n>limit_-used_)return false;
  // MAIN retains shared outstanding and transmission headroom.
  if(b&&(used_>limit_-control_reserve_||n>limit_-control_reserve_-used_||
         credit_.available()<control_reserve_||n>credit_.available()-control_reserve_))return false;
  auto staged=credit_;
  if(!staged.spend(w.payload,w.overhead)||!bridge_.admit(w.route,WIDTH,cap,custody))return false;
  credit_=staged;l.items[(l.head+l.count)%DEPTH]=w;
  ++l.count;l.bytes+=n;used_+=n;return true;
 }
 constexpr bool dispatch(unsigned b,const CUSTODY& custody,WORK& out) noexcept {
  if(!ready_||b>=WIDTH)return false;
  auto& l=lanes_[b];if(!l.count||l.flying||!custody.permits(l.items[l.head].route.custody))return false;
  out=l.items[l.head];l.flying=true;return true;
 }
 constexpr bool complete(const COMPLETION& c,const CUSTODY& custody) noexcept {
  if(!ready_||c.bus>=WIDTH||!c.verified)return false;
  auto& l=lanes_[c.bus];
  if(!l.count||!l.flying||!matches(l.items[l.head],c)||!custody.permits(c.custody))return false;
  pop(l);return true;
 }
 // Stale work is never silently deleted. Explicit reconciliation receipt
 // is required, including externally verified cessation of any in-flight work.
 constexpr bool discard_stale(const COMPLETION& c,const CUSTODY& custody,bool stopped) noexcept {
  if(!ready_||c.bus>=WIDTH||!c.verified||!stopped)return false;
  auto& l=lanes_[c.bus];
  if(!l.count||!matches(l.items[l.head],c)||custody.permits(c.custody))return false;
  pop(l);return true;
 }
private:
 constexpr void pop(CHANNEL& l) noexcept {
  const auto& w=l.items[l.head];U n=w.payload+w.overhead;
  l.bytes-=n;used_-=n;l.items[l.head]={};l.head=(l.head+1)%DEPTH;--l.count;l.flying=false;
 }
};
template<unsigned W> constexpr bool fixture() noexcept {
 SCHEDULER<W,2> q;CUSTODY c;S::CAPABILITY cap{true,true};
 if(q.initialize(O::BANK,0,100,80,20)||!q.initialize(0,0,100,80,20)||!q.advance(1))return false;
 S::REQUEST r{S::OP::PAINTER,W-1,1,1,1};S::ROUTE route{};
 if(!S::calculate(r,W,cap,c,PATH::SOUTH,route))return false;
 WORK w{route,30,10},out{};
 if(!q.submit(w,cap,c)||q.submit(w,cap,c)||q.outstanding()!=40)return false;
 r.sequence=2;if(!S::calculate(r,W,cap,c,PATH::SOUTH,w.route)||!q.submit(w,cap,c))return false;
 r.sequence=3;if(!S::calculate(r,W,cap,c,PATH::SOUTH,w.route)||q.submit(w,cap,c))return false;
 r={S::OP::TINTIN,0,0,1,1};if(!S::calculate(r,W,cap,c,PATH::NORTH,route))return false;
 if(!q.submit({route,16,4},cap,c)||q.outstanding()!=100||!q.dispatch(0,c,out))return false;
 COMPLETION main{out.route.custody,0,1,true};
 if(!q.complete(main,c)||q.complete(main,c)||!q.dispatch(W-1,c,out)||q.dispatch(W-1,c,out))return false;
 COMPLETION done{out.route.custody,W-1,1,true};auto wrong=done;wrong.sequence=2;
 if(q.complete(wrong,c)||!q.complete(done,c)||q.outstanding()!=40||!q.dispatch(W-1,c,out))return false;
 done.sequence=2;
 if(!c.transfer({1,PATH::SOUTH,PATH::NORTH,1,true,true})||q.complete(done,c)||
 q.discard_stale(done,c,false)||!q.discard_stale(done,c,true)||q.outstanding()!=0)return false;
 return q.pending(W-1)==0&&q.available()==OC7::PER_BEAT-100;
}
constexpr bool regression() noexcept {return fixture<8>()&&fixture<16>()&&fixture<32>()&&fixture<64>();}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,CONCURRENT_QUALIFIED=false,RELEASE_HOLD=true;
}
