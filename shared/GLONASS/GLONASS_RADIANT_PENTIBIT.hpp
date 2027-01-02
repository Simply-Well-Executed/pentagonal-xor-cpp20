// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RADIANT_MULTIPLEX.hpp"
#include "GLONASS_UNICORN_PENTIBIT_FRAME.hpp"
namespace GLONASS::RADIANT::PENTIBIT {
namespace F=::GLONASS::UNICORN::PENTIBIT_FRAME;
namespace M=MULTIPLEX;
namespace R=CALCI::R;
using U=F::U;
using Exact=CALCI::Exact;
using Page=F::H::PAGE;
inline constexpr U TAG=0x52414449414E5401ULL;
inline constexpr unsigned USED=42;
// Canonical logical words, not native struct bytes. Existing frame supplies LE wire.
constexpr U pack(const R::NAT<2>& n) noexcept {
 return U(n.limb[0])|(U(n.limb[1])<<32);
}
constexpr bool write_exact(Exact x,Page& p,unsigned at) noexcept {
 if(!R::accounting(x)||R::normalize(x)!=CALCI::State::EXACT)return false;
 p.word[at]=x.negative?1:0;p.word[at+1]=pack(x.numerator);
 p.word[at+2]=pack(x.denominator);return true;
}
constexpr bool read_exact(const Page& p,unsigned at,Exact& out) noexcept {
 Exact x{};
 if(p.word[at]>1||R::make(p.word[at]!=0,p.word[at+1],p.word[at+2],x)!=CALCI::State::EXACT||
    x.negative!=(p.word[at]!=0)||pack(x.numerator)!=p.word[at+1]||
    pack(x.denominator)!=p.word[at+2])return false;
 out=x;return true;
}
// 0 tag, 1 epoch, 2 block, 3..5 rate, 6..17 slots,
// 18..41 eight exact sample components, 42..511 reserved zero.
constexpr bool serialize(const M::Composite& x,Page& out) noexcept {
 if(!M::valid(x.plan))return false;
 M::Decoded check{};if(M::decode(x.plan,x,check)!=CALCI::State::EXACT)return false;
 Page p{};p.word[0]=TAG;p.word[1]=x.plan.epoch;p.word[2]=x.plan.block;
 if(!write_exact(x.plan.rate.value.value,p,3))return false;
 for(unsigned k=0;k<4;++k){
  const auto s=x.plan.slot[k];unsigned a=6+3*k;
  p.word[a]=s.channel;p.word[a+1]=s.source;p.word[a+2]=s.record;
  if(!write_exact(x.samples.value[k].i.amplitude,p,18+6*k)||
     !write_exact(x.samples.value[k].q.amplitude,p,21+6*k))return false;
 }
 out=p;return true;
}
constexpr bool deserialize(const Page& p,const M::Plan& expected,M::Composite& out) noexcept {
 if(p.word[0]!=TAG)return false;
 for(unsigned k=USED;k<F::H::WORDS;++k)if(p.word[k])return false;
 M::Composite x{};x.plan.epoch=p.word[1];x.plan.block=p.word[2];
 if(!read_exact(p,3,x.plan.rate.value.value))return false;
 for(unsigned k=0;k<4;++k){
  unsigned a=6+3*k;x.plan.slot[k]={p.word[a],p.word[a+1],p.word[a+2]};
  if(!read_exact(p,18+6*k,x.samples.value[k].i.amplitude)||
     !read_exact(p,21+6*k,x.samples.value[k].q.amplitude))return false;
 }
 if(!M::same_plan(expected,x.plan))return false;
 M::Decoded check{};if(M::decode(expected,x,check)!=CALCI::State::EXACT)return false;
 out=x;return true;
}
// Structural candidate only. External expected frame ID and baseline required.
// Authentication and replay consumption remain in existing native OWNER.
constexpr bool frame(F::ID id,const Page& base,const M::Composite& x,F::FRAME& out) noexcept {
 Page p{};return serialize(x,p)&&F::encode(id,base,p,out);
}
constexpr bool reconstruct(F::ID id,const Page& base,const F::FRAME& f,
 const M::Plan& expected,M::Composite& out) noexcept {
 Page p{};return F::decode(f.data,f.size,id,base,p)&&deserialize(p,expected,out);
}
inline constexpr bool AUTHENTICATED=false,PUBLICATION_AUTHORIZED=false,
 NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
