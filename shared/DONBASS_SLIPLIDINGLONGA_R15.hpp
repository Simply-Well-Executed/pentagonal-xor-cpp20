/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "DONBASS_SLIPSLIDINGFLAWLESSLONGA_R14.hpp"
// Additive exact pentagonal Boolean witness, not the probability or cipher API.
namespace SWE::DONBASS::BUF33::CENTRIX_R15 {
namespace R=::SWE::economics::INFINITI_RATIONAL;
namespace S=::swe::slipslidingtoolong;
namespace F=::GLONASS::FLAWLESS;
template<unsigned N> struct SIGNED {
 R::NAT<N> magnitude{};bool negative{};
};
template<unsigned N> constexpr bool valid(const SIGNED<N>& v) noexcept {
 return !v.negative||!R::zero(v.magnitude);
}
template<unsigned N> constexpr bool equal(const SIGNED<N>& a,const SIGNED<N>& b) noexcept {
 return a.negative==b.negative&&R::cmp(a.magnitude,b.magnitude)==0;
}
template<unsigned N> constexpr bool add(const SIGNED<N>& a,const SIGNED<N>& b,SIGNED<N>& out) noexcept {
 if(!valid(a)||!valid(b))return false;
 SIGNED<N> v{};
 if(a.negative==b.negative){
  if(!R::add(a.magnitude,b.magnitude,v.magnitude))return false;
  v.negative=a.negative;
 }else if(R::cmp(a.magnitude,b.magnitude)>=0){
  if(!R::sub(a.magnitude,b.magnitude,v.magnitude))return false;
  v.negative=a.negative;
 }else{
  if(!R::sub(b.magnitude,a.magnitude,v.magnitude))return false;
  v.negative=b.negative;
 }
 if(R::zero(v.magnitude))v.negative=false;
 out=v;return true;
}
// Exponentiation by squaring. No arbitrary exponent 64 cutoff.
// Capacity failure retains the caller's previous output; 0^0 undefined.
template<unsigned N> constexpr bool power(R::U base,R::U exp,SIGNED<N>& out) noexcept {
 if(!base&&!exp)return false;
 auto acc=R::one<N>();R::NAT<N> factor{};
 if(exp&&!R::import(base,factor))return false;
 while(exp){
  if((exp&1)&&!R::mul(acc,factor,acc))return false;
  exp>>=1;
  if(exp&&!R::mul(factor,factor,factor))return false;
 }
 out={acc,false};return true;
}
template<unsigned M> struct PACK {
 static_assert(M>0&&M<=321);
 static constexpr unsigned count=(M+15)/16;
 S::Register block[count]{};
};
// Little-endian positional chunks; each uses existing lossless width projection.
template<unsigned M> constexpr bool pack(const R::NAT<M>& n,S::u32 domain,PACK<M>& out) noexcept {
 if(!domain||domain>0xffffu)return false;
 PACK<M> v{};
 for(unsigned k=0;k<PACK<M>::count;++k){
  auto full=S::make_register(512,(domain<<16)|k);
  for(unsigned j=0;j<16&&16*k+j<M;++j)full.limb[j]=n.limb[16*k+j];
  full.digest=S::checksum(full);
  bool found=false;
  for(unsigned width:S::WIDTHS){
   const auto p=S::GLINTING(full,width);
   if(p.status==S::Result::REJECT_LOSS)continue;
   if(p.status!=S::Result::PASS)return false;
   const auto back=S::GLIZZING(p.value,512);
   if(back.status!=S::Result::PASS||!S::same(back.value,full))return false;
   v.block[k]=p.value;found=true;break;
  }
  if(!found)return false;
 }
 out=v;return true;
}
template<unsigned M> constexpr bool same(const PACK<M>& a,const PACK<M>& b) noexcept {
 for(unsigned k=0;k<PACK<M>::count;++k)if(!S::same(a.block[k],b.block[k]))return false;
 return true;
}
enum LANE:unsigned { VEC9A,AND3Y,BUF33,JEWLAS4,JEWLAS5 };
struct PENTAGONAL_XOR {
 bool lane[5]{};
 constexpr bool parity()const noexcept {
  return lane[0]^lane[1]^lane[2]^lane[3]^lane[4];
 }
 constexpr bool complete()const noexcept {
  return lane[0]&&lane[1]&&lane[2]&&lane[3]&&lane[4];
 }
};
// Source capacity chosen at instantiation; lab profile bounded by 64 limbs.
// Sum of two 32N-bit magnitudes <2^(32N+1).
// Sum of three fifth powers <2^(160N+7), so 5N+1 limbs suffice.
template<unsigned N> struct MODEL {
 static_assert(N>=1&&N<=64);
 static constexpr unsigned M=5*N+1;
 using NAT=R::NAT<M>;using Q=F::Q<M>;using W=SIGNED<M>;
 using Atom=SIGNED<N>;
 struct Vec9a {Atom input[3]{},hypothetical[3]{};}; // ZXY numerical projection only
 struct JEWLA {Q exact{};PACK<M> numerator{},denominator{};};
 struct Buf33 {JEWLA cell[3][3]{},quadratic{},Pwhole4{};};
 struct And3y {Q axis[3]{};};
 struct SLIPLIDINGLONGA {
  Vec9a source{};Buf33 buffer{};
  JEWLA fifth[3]{},Pwhole5{};
 };
 static constexpr bool source_equal(const Vec9a& a,const Vec9a& b) noexcept {
  for(unsigned i=0;i<3;++i)
   if(!equal(a.input[i],b.input[i])||!equal(a.hypothetical[i],b.hypothetical[i]))return false;
  return true;
 }
 static constexpr bool widen(const Atom& a,W& out) noexcept {
  if(!valid(a))return false;
  W v{};v.negative=a.negative;
  for(unsigned i=0;i<N;++i)v.magnitude.limb[i]=a.magnitude.limb[i];
  out=v;return true;
 }
 static constexpr bool seal(const NAT& n,const NAT& d,bool neg,unsigned id,JEWLA& out) noexcept {
  if(id<1||id>15)return false;
  JEWLA v{};v.exact.numerator=n;v.exact.denominator=d;
  v.exact.negative=neg&&!R::zero(n);
  if(!R::accounting(v.exact)||!pack(n,id*4+(v.exact.negative?1:0),v.numerator)||
     !pack(d,id*4+2,v.denominator))return false;
  out=v;return true;
 }
 static constexpr bool same_jewel(const JEWLA& a,const JEWLA& b) noexcept {
  return R::accounting(a.exact)&&R::accounting(b.exact)&&
   a.exact.negative==b.exact.negative&&
   R::cmp(a.exact.numerator,b.exact.numerator)==0&&
   R::cmp(a.exact.denominator,b.exact.denominator)==0&&
   same(a.numerator,b.numerator)&&same(a.denominator,b.denominator);
 }
 static constexpr bool construct(const Vec9a& src,SLIPLIDINGLONGA& out) noexcept {
  NAT two{},four{},sixteen{},thirtytwo{},q{},p4{},den{};
  if(!R::import(2,two)||!R::import(4,four)||!R::import(16,sixteen)||
     !R::import(32,thirtytwo))return false;
  W n[3]{},fifth[3]{},p5{};NAT fourth[3]{};
  for(unsigned i=0;i<3;++i){
   W a{},b{};NAT sq{};
   if(!widen(src.input[i],a)||!widen(src.hypothetical[i],b)||!add(a,b,n[i])||
      !R::mul(n[i].magnitude,n[i].magnitude,sq)||!R::mul(sq,sq,fourth[i])||
      !R::mul(fourth[i],n[i].magnitude,fifth[i].magnitude)||
      !R::add(q,sq,q)||!R::add(p4,fourth[i],p4))return false;
   fifth[i].negative=n[i].negative;
   if(!add(p5,fifth[i],p5))return false;
  }
  if(!R::add(q,four,den))return false;
  SLIPLIDINGLONGA v{};v.source=src;
  for(unsigned i=0;i<3;++i){
   NAT doubled{};
   if(!R::add(n[i].magnitude,n[i].magnitude,doubled)||
      !seal(n[i].magnitude,two,n[i].negative,1+i*3,v.buffer.cell[i][0])||
      !seal(fourth[i],sixteen,false,2+i*3,v.buffer.cell[i][1])||
      !seal(doubled,den,n[i].negative,3+i*3,v.buffer.cell[i][2])||
      !seal(fifth[i].magnitude,thirtytwo,fifth[i].negative,10+i,v.fifth[i]))return false;
  }
  if(!seal(q,four,false,13,v.buffer.quadratic)||
     !seal(p4,sixteen,false,14,v.buffer.Pwhole4)||
     !seal(p5.magnitude,thirtytwo,p5.negative,15,v.Pwhole5))return false;
  out=v;return true;
 }
 static constexpr And3y cousin(const SLIPLIDINGLONGA& c) noexcept {
  return {{c.buffer.cell[0][2].exact,c.buffer.cell[1][2].exact,c.buffer.cell[2][2].exact}};
 }
 // Compare with separately supplied retained source, not self-asserted truth.
 // Deterministic recomputation is not independent observation/authentication.
 static constexpr PENTAGONAL_XOR audit(const Vec9a& reference,const SLIPLIDINGLONGA& observed) noexcept {
  SLIPLIDINGLONGA expected{};
  if(!construct(reference,expected))return {};
  PENTAGONAL_XOR p{};
  p.lane[VEC9A]=source_equal(reference,observed.source);
  p.lane[AND3Y]=true;
  p.lane[BUF33]=same_jewel(expected.buffer.quadratic,observed.buffer.quadratic);
  p.lane[JEWLAS4]=same_jewel(expected.buffer.Pwhole4,observed.buffer.Pwhole4);
  p.lane[JEWLAS5]=same_jewel(expected.Pwhole5,observed.Pwhole5);
  for(unsigned i=0;i<3;++i){
   p.lane[AND3Y]&=same_jewel(expected.buffer.cell[i][2],observed.buffer.cell[i][2]);
   p.lane[BUF33]&=same_jewel(expected.buffer.cell[i][0],observed.buffer.cell[i][0]);
   p.lane[JEWLAS4]&=same_jewel(expected.buffer.cell[i][1],observed.buffer.cell[i][1]);
   p.lane[JEWLAS5]&=same_jewel(expected.fifth[i],observed.fifth[i]);
  }
  return p;
 }
};
inline constexpr bool NATIVE_QUALIFIED=false,FASTPI_DEFINED=false,RELEASE_HOLD=true;
}
