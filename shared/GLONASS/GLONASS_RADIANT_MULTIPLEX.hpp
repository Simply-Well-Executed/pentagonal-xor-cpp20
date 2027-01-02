// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RADIANT_MODULATION.hpp"
namespace GLONASS::RADIANT::MULTIPLEX {
namespace S=SPECTRUM;
namespace Q=QUADRATURE;
namespace R=CALCI::R;
using U=CALCI::U;
using State=CALCI::State;
inline constexpr unsigned LANES=S::N;
struct Slot {U channel{},source{},record{};};
struct Plan {U epoch{},block{};S::SampleRate rate{};Slot slot[LANES]{};};
struct Channel {unsigned bin{};Slot id{};Q::IQ symbol{};};
struct Composite {Plan plan{};S::Block samples{};};
struct Decoded {Plan plan{};S::Block bins{};};
constexpr bool same(Slot a,Slot b) noexcept {
 return a.channel==b.channel&&a.source==b.source&&a.record==b.record;
}
constexpr bool occupied(Slot s) noexcept {return s.channel!=0;}
constexpr bool zero(const Q::IQ& z) noexcept {
 return Q::valid(z)&&R::zero(z.i.amplitude.numerator)&&R::zero(z.q.amplitude.numerator);
}
constexpr bool valid(const Plan& p) noexcept {
 if(!p.epoch||!p.block||!CALCI::positive(p.rate.value.value))return false;
 for(unsigned k=0;k<LANES;++k){
  const auto s=p.slot[k];
  if(!occupied(s)){if(s.source||s.record)return false;continue;}
  if(!s.source||!s.record)return false;
  for(unsigned j=0;j<k;++j)
   if(occupied(p.slot[j])&&(p.slot[j].channel==s.channel||
       (p.slot[j].source==s.source&&p.slot[j].record==s.record)))return false;
 }
 return true;
}
constexpr bool same_plan(const Plan& a,const Plan& b) noexcept {
 if(!valid(a)||!valid(b)||a.epoch!=b.epoch||a.block!=b.block||
 !SOLIDSTAR::equal_exact(a.rate.value.value,b.rate.value.value))return false;
 for(unsigned k=0;k<LANES;++k)if(!same(a.slot[k],b.slot[k]))return false;
 return true;
}
// Frequency-domain symbols are unnormalized DFT coefficients.
// Time-domain block uses inverse DFT, hence the explicit factor 1/4.
// Occupancy metadata is independent of a zero-valued symbol.
constexpr State encode(const Plan& p,const Channel* channels,unsigned count,Composite& out) noexcept {
 if(!valid(p)||count>LANES||(count&&!channels))return State::UNDEFINED;
 unsigned seen=0;S::Block bins{};
 for(unsigned n=0;n<count;++n){
  const auto& c=channels[n];
  if(c.bin>=LANES||!occupied(c.id)||!same(c.id,p.slot[c.bin])||
     !Q::valid(c.symbol))return State::UNDEFINED;
  unsigned bit=1u<<c.bin;
  if(seen&bit)return State::UNDEFINED;
  seen|=bit;bins.value[c.bin]=c.symbol;
 }
 for(unsigned k=0;k<LANES;++k)
  if(occupied(p.slot[k])!=bool(seen&(1u<<k)))return State::UNDEFINED;
 Composite v{};v.plan=p;
 auto state=S::inverse(bins,v.samples);if(state!=State::EXACT)return state;
 out=v;return State::EXACT;
}
// Expected plan must come from external custody. Matching labels are not
// authentication. Nonzero energy in an unoccupied bin rejects; occupied-bin
// tampering is not detectable without independent evidence.
constexpr State decode(const Plan& expected,const Composite& in,Decoded& out) noexcept {
 if(!same_plan(expected,in.plan))return State::UNDEFINED;
 Decoded v{};v.plan=expected;
 auto state=S::forward(in.samples,v.bins);if(state!=State::EXACT)return state;
 for(unsigned k=0;k<LANES;++k)
  if(!occupied(expected.slot[k])&&!zero(v.bins.value[k]))return State::UNDEFINED;
 out=v;return State::EXACT;
}
static_assert(LANES==4&&sizeof(Composite)<=4096&&sizeof(Decoded)<=4096);
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_MEASURED=false,
 AUTHENTICATED=false,LIVE_IO=false,PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
}
