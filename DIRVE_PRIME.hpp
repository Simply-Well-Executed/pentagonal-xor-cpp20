// SPDX-License-Identifier: 0BSD
#pragma once
#include "shared/PENTAGONAL_BRIDGE.hpp"
#include "NETWORK_PRIME_INTEGRITY.hpp"
#include "shared/NETWORK_PRIME.hpp"
// Reference driver control plane only. No MMIO, DMA, interrupts or hardware access.
namespace DIRVE_PRIME {
namespace N=::NETWORK_PRIME::INTEGRITY_ROLLUP;
namespace R=N::BOOLEANSTAR::RECYCLER;
namespace W=::SWE::NETWORK_PRIME;
using U=N::U64;using BYTE=N::U8;
inline constexpr unsigned GROUPS=11,LANES_PER_GROUP=9,LANES=99,WIDTH=396;
using VIDEO_PIPELINING_396=R::REGISTER<WIDTH>;
enum class DEVICE { GRAPHICS, STORAGE_CONTROLLER, ETHERNET, WIRELESS, FIREWIRE_CONTROLLER, DISK, PARALLEL_CONTROLLER };
enum class BUS { PCI_EXPRESS, SATA, SAS, USB, IEEE1394, VIRTUAL };
enum class STATE { HOLD, ACCEPTED, CONTRADICTED, INVALID, BUSY, COMPLETE };
enum class STAGE : BYTE { SUBMIT=R::CATCH, DISPATCH=R::FOLD, OBSERVE=R::RECOVER, RETIRE=R::REDIRECT };
struct ENDPOINT {U identity{},generation{};DEVICE device{};BUS bus{};};
struct REQUEST {ENDPOINT endpoint{};U sequence{},buffer_id{},offset{},bytes{};unsigned lane{};};
struct COMPLETION {ENDPOINT endpoint{};U sequence{},buffer_id{},bytes{};unsigned lane{};bool success=false;};
constexpr bool valid(ENDPOINT e) noexcept {
 return e.identity&&e.generation&&static_cast<unsigned>(e.device)<=static_cast<unsigned>(DEVICE::PARALLEL_CONTROLLER)&&
 static_cast<unsigned>(e.bus)<=static_cast<unsigned>(BUS::VIRTUAL);
}
constexpr bool same(ENDPOINT a,ENDPOINT b) noexcept {
 return a.identity==b.identity&&a.generation==b.generation&&a.device==b.device&&a.bus==b.bus;
}
struct SLOT {REQUEST request{};COMPLETION completion{};};
class PIPELINE {
 ENDPOINT endpoint_{};VIDEO_PIPELINING_396 state_{};SLOT slots_[LANES]{};U watermark_[LANES]{};
public:
 constexpr explicit PIPELINE(ENDPOINT endpoint) noexcept:endpoint_(endpoint){}
 constexpr BYTE status(unsigned lane) const noexcept {return state_.get(lane);}
 constexpr bool watermark_at(unsigned lane,U& out) const noexcept {
  if(lane>=LANES)return false;
  out=watermark_[lane];return true;
 }
 constexpr bool completion_at(unsigned lane,COMPLETION& out) const noexcept {
  if(lane>=LANES)return false;
  const auto s=state_.get(lane);
  if(s!=(R::CATCH|R::FOLD|R::RECOVER)&&s!=R::MASK)return false;
  out=slots_[lane].completion;return true;
 }
 constexpr const VIDEO_PIPELINING_396& register_view() const noexcept {return state_;}
 constexpr STATE submit(REQUEST q) noexcept {
  if(!valid(endpoint_)||!same(q.endpoint,endpoint_)||q.lane>=LANES||!q.sequence||!q.buffer_id||!q.bytes||
     q.offset>~U(0)-q.bytes)return STATE::INVALID;
  if(state_.get(q.lane)!=0)return STATE::BUSY;
  if(q.sequence<=watermark_[q.lane])return STATE::CONTRADICTED;
  if(!state_.put(q.lane,R::CATCH))return STATE::INVALID;
  slots_[q.lane]={q,{}};watermark_[q.lane]=q.sequence;return STATE::ACCEPTED;
 }
 constexpr STATE submit_bridged(REQUEST q,const ::GLONASS::PENTAGONAL_BRIDGE::RECEIPT& receipt,const ::GLONASS::PENTAGONAL_BRIDGE::ROUTE& expected) noexcept {
  namespace B=::GLONASS::PENTAGONAL_BRIDGE;
  if(B::verify(receipt,expected,B::DOMAIN_KIND::DEVICE,q.endpoint.identity,q.endpoint.generation)!=B::STATUS::EXACT)return STATE::CONTRADICTED;
  return submit(q);
 }
 constexpr STATE dispatch(unsigned lane,U sequence) noexcept {
  if(lane>=LANES||!sequence)return STATE::INVALID;
  if(state_.get(lane)!=R::CATCH)return STATE::HOLD;
  if(slots_[lane].request.sequence!=sequence)return STATE::CONTRADICTED;
  return state_.put(lane,R::CATCH|R::FOLD)?STATE::ACCEPTED:STATE::INVALID;
 }
 constexpr STATE observe(COMPLETION c) noexcept {
  if(c.lane>=LANES||!valid(c.endpoint)||!c.sequence)return STATE::INVALID;
  if(state_.get(c.lane)!=(R::CATCH|R::FOLD))return STATE::HOLD;
  const auto q=slots_[c.lane].request;
  if(!same(c.endpoint,q.endpoint)||c.sequence!=q.sequence||c.buffer_id!=q.buffer_id||c.bytes>q.bytes||
     (c.success&&c.bytes!=q.bytes))return STATE::CONTRADICTED;
  if(!state_.put(c.lane,R::CATCH|R::FOLD|R::RECOVER))return STATE::INVALID;
  slots_[c.lane].completion=c;return STATE::ACCEPTED;
 }
 constexpr STATE retire(unsigned lane,U sequence,COMPLETION& out) noexcept {
  if(lane>=LANES||!sequence)return STATE::INVALID;
  if(state_.get(lane)!=(R::CATCH|R::FOLD|R::RECOVER))return STATE::HOLD;
  if(slots_[lane].request.sequence!=sequence)return STATE::CONTRADICTED;
  if(!state_.put(lane,R::MASK))return STATE::INVALID;
  out=slots_[lane].completion;return STATE::COMPLETE;
 }
 constexpr STATE recycle(unsigned lane,U sequence) noexcept {
  if(lane>=LANES||!sequence)return STATE::INVALID;
  if(state_.get(lane)!=R::MASK)return STATE::HOLD;
  if(slots_[lane].request.sequence!=sequence)return STATE::CONTRADICTED;
  if(!state_.put(lane,0))return STATE::INVALID;
  slots_[lane]={};return STATE::ACCEPTED;
 }
};
// Optional NETWORK_PRIME byte witness, not a PCIe transaction encoding.
constexpr bool byte_witness(unsigned value,unsigned light,U sequence) noexcept {
 return value<256&&W::MPEG_LAB::RX(W::MPEG_LAB::TX(value,light,sequence),sequence)==value;
}
constexpr bool fixture(unsigned lane,DEVICE device) noexcept {
 ENDPOINT e{1,1,device,BUS::PCI_EXPRESS};PIPELINE p(e);
 REQUEST q{e,1,2,0,64,lane};COMPLETION c{e,1,2,64,lane,true},out{};
 if(p.dispatch(lane,1)!=STATE::HOLD||p.submit(q)!=STATE::ACCEPTED||p.submit(q)!=STATE::BUSY)return false;
 if(p.dispatch(lane,2)!=STATE::CONTRADICTED||p.dispatch(lane,1)!=STATE::ACCEPTED)return false;
 auto bad=c;bad.bytes=65;if(p.observe(bad)!=STATE::CONTRADICTED||p.status(lane)!=3)return false;
 if(p.observe(c)!=STATE::ACCEPTED||p.retire(lane,1,out)!=STATE::COMPLETE||!out.success||out.bytes!=64)return false;
 for(unsigned i=0;i<LANES;++i)if(p.status(i)!=(i==lane?15:0))return false;
 if(p.recycle(lane,1)!=STATE::ACCEPTED||p.submit(q)!=STATE::CONTRADICTED)return false;
 q.sequence=2;return p.submit(q)==STATE::ACCEPTED&&p.register_view().canonical();
}
constexpr bool fixture_range(unsigned begin,unsigned end) noexcept {
 for(unsigned i=begin;i<end;++i)if(!fixture(i,static_cast<DEVICE>(i%7)))return false;
 return true;
}
static_assert(fixture_range(0,9));
static_assert(fixture_range(9,18));
static_assert(fixture_range(18,27));
static_assert(fixture_range(27,36));
static_assert(fixture_range(36,45));
static_assert(fixture_range(45,54));
static_assert(fixture_range(54,63));
static_assert(fixture_range(63,72));
static_assert(fixture_range(72,81));
static_assert(fixture_range(81,90));
static_assert(fixture_range(90,99));
static_assert(WIDTH==LANES*4&&LANES==GROUPS*LANES_PER_GROUP&&VIDEO_PIPELINING_396::WORDS==7);
static_assert(byte_witness(190,65,1));
inline constexpr bool NATIVE_DRIVER_QUALIFIED=false,RELEASE_HOLD=true;
}
