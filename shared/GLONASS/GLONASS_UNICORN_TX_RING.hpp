// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_PREBREKKI.hpp"
namespace GLONASS::UNICORN::TX_RING {
namespace P=::GLONASS::UNICORN::PREBREKKI;
namespace S=::GLONASS::UNICORN::SLIDING;
using U=S::U;
inline constexpr U TARGET_NS=10000000,FS_PER_NS=1000000;
inline constexpr U TARGET_FS=TARGET_NS*FS_PER_NS;
static_assert(TARGET_FS==10000000000000ULL);
enum class STATUS { HOLD,READY,BACKPRESSURE };
struct TICKET {U ring{},serial{};unsigned slot{};P::TOKEN page{};};
// Single writer / serialized consumer; no OS timer or durable acknowledgement.
// Ring identity must be unique within the caller's custody domain.
template<unsigned B,unsigned N=3> class RING {
 static_assert(N>=2&&N<=64);
 P::GROUND<B> page_[N]{};
 TICKET ticket_[N]{};
 U id_{},serial_{};
 unsigned head_{},tail_{},used_{};
 constexpr bool matches(TICKET t) const noexcept {
  if(t.slot>=N||!id_||t.ring!=id_||!t.serial)return false;
  const auto& a=ticket_[t.slot];
  return t.serial==a.serial&&t.page.generation==a.page.generation&&t.page.source==a.page.source;
 }
public:
 explicit constexpr RING(U id) noexcept:id_(id){}
 RING(const RING&)=delete;RING& operator=(const RING&)=delete;
 constexpr unsigned pending() const noexcept{return used_;}
 constexpr STATUS reserve(U source,TICKET& out) noexcept {
  if(!id_||!source||serial_==~U{0})return STATUS::HOLD;
  if(used_==N)return STATUS::BACKPRESSURE;
  P::TOKEN p{};if(!page_[tail_].reserve(source,p))return STATUS::HOLD;
  TICKET t{id_,++serial_,tail_,p};ticket_[tail_]=t;
  tail_=(tail_+1)%N;++used_;out=t;return STATUS::READY;
 }
 constexpr bool prepare(TICKET t,S::TINGZING& c) noexcept {
  return matches(t)&&page_[t.slot].prepare(t.page,c);
 }
 constexpr bool populate(TICKET t,unsigned i,const S::SLIDINGLONGAS<B>& v,S::TINGZING& c) noexcept {
  return matches(t)&&page_[t.slot].populate(t.page,i,v,c);
 }
 constexpr bool seal(TICKET t) noexcept {
  if(!matches(t))return false;
  auto& g=page_[t.slot];
  if(g.state()==P::STATE::POPULATED&&!g.reconcile(t.page))return false;
  return g.publish(t.page);
 }
 // Only the oldest page may be read or acknowledged, even if later pages finish first.
 constexpr bool read(TICKET t,S::PAGE<B>& out) const noexcept {
  return used_&&t.slot==head_&&matches(t)&&page_[head_].read(t.page,out);
 }
 constexpr bool acknowledge(TICKET t,U consumed_through) noexcept {
  if(!used_||t.slot!=head_||!matches(t)||!page_[head_].release(t.page,consumed_through))return false;
  ticket_[head_]={};head_=(head_+1)%N;--used_;return true;
 }
};
// Timing observations supplied by a host monotonic clock, in nanoseconds.
// Separate frame-generation duration and input-to-display duration.
// No inferred latency from logical TINGZING; no claim of measured GPU parity.
enum class TIMING { HOLD,WITHIN_TARGET,OVER_TARGET };
struct SAMPLE {U record{},clock_source{},begin_ns{},end_ns{};bool observed{};};
struct RESULT {U elapsed_ns{};TIMING status=TIMING::HOLD;};
constexpr RESULT assess(SAMPLE s) noexcept {
 if(!s.record||!s.clock_source||!s.observed||s.end_ns<s.begin_ns)return {};
 U d=s.end_ns-s.begin_ns;return {d,d<=TARGET_NS?TIMING::WITHIN_TARGET:TIMING::OVER_TARGET};
}
static_assert(assess({1,1,0,TARGET_NS,true}).status==TIMING::WITHIN_TARGET);
static_assert(assess({1,1,0,TARGET_NS+1,true}).status==TIMING::OVER_TARGET);
static_assert(assess({1,1,2,1,true}).status==TIMING::HOLD);
template<unsigned B> inline bool regression() noexcept {
 RING<B,2> r(1);TICKET a{},b{},c{};S::TINGZING clock{3072,0,0};
 if(r.reserve(7,a)!=STATUS::READY||r.reserve(7,b)!=STATUS::READY||
 r.reserve(7,c)!=STATUS::BACKPRESSURE||r.pending()!=2)return false;
 S::WORD<B> w{};w.limb[0]=3;
 S::SLIDINGLONGAS<B> v{{{w,w},S::guard(w)},{{0,1,S::ORIGIN::COMPUTED},{1,2,S::ORIGIN::COMPUTED},{2,3,S::ORIGIN::PREDICTED}},true};
 // Complete the second page first: FIFO still blocks its publication to consumer.
 if(!r.prepare(b,clock))return false;
 for(unsigned i=0;i<P::GROUND<B>::capacity();++i)if(!r.populate(b,i,v,clock))return false;
 S::PAGE<B> out{};
 if(!r.seal(b)||r.read(b,out)||r.acknowledge(b,2)||!r.prepare(a,clock))return false;
 for(unsigned i=0;i<P::GROUND<B>::capacity();++i)if(!r.populate(a,i,v,clock))return false;
 if(!r.seal(a)||!r.read(a,out)||r.acknowledge(a,1)||!r.acknowledge(a,2)||
 !r.read(b,out)||!r.acknowledge(b,2)||r.pending()!=0)return false;
 return r.reserve(7,c)==STATUS::READY&&c.slot==a.slot&&c.serial!=a.serial&&
 !r.prepare(a,clock)&&r.prepare(c,clock)&&clock.spent==2560;
}
inline bool SILVERHAND() noexcept {
 return regression<32>()&&regression<64>()&&regression<128>()&&regression<256>()&&regression<512>();
}
inline constexpr bool NATIVE_QUALIFIED=false,TX_DURABLE=false,
 MONITOR_LATENCY_VERIFIED=false,GPU_PARITY_VERIFIED=false,RELEASE_HOLD=true;
}
