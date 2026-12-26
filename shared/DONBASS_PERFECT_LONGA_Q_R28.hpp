/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "DONBASS_PERFECT_LONGA_R27.hpp"
// Exploratory Q-coefficient mode, not a redefinition of DONBASS cycle Q.
// Exact factored rational field; no hidden unity coefficient or matrix product.
namespace SWE::DONBASS::BUF33::PERFECT_LONGA_Q_R28 {
namespace P=::SWE::DONBASS::BUF33::CENTRIX_R15;
namespace C=::SWE::DONBASS::BUF33::COREAO_R25;
namespace R=P::R;
namespace S=P::S;
using STATUS=::SWE::DONBASS::BUF33::PERFECT_LONGA_R27::STATUS;
enum class FIELD:unsigned { X,Y,Z,Q_NUMERATOR,Q_DENOMINATOR,RADIUS_SQUARED };
template<unsigned N> struct MODEL {
 // Derived from NAT's existing index bound, not from R15's PACK<321> profile.
 // Actual storage admission and operation budget are independent constraints.
 static_assert(N>=1&&N<=0x03ffffffu);
 static constexpr unsigned M=2*N+1;
 using AXIS=P::SIGNED<N>;using NAT=R::NAT<M>;using RATIO=R::RATIONAL<N>;
 struct SOURCE {
  AXIS x{},y{},z{};
  RATIO Q{}; // explicitly supplied dimensionless rational coefficient
  bool q_supplied{}; // caller assertion; omission is not implicit zero or unity
 };
 struct LONGA {
  SOURCE source{};
  NAT radius_squared{};
  bool formed{};
  // Exact factored value: signed Q.numerator / (Q.denominator * radius_squared).
  // Neither denominator product nor quotient is evaluated by this contract.
 };
 static constexpr bool valid(const SOURCE& s) noexcept {
  return s.q_supplied&&P::valid(s.x)&&P::valid(s.y)&&P::valid(s.z)&&R::accounting(s.Q);
 }
 static constexpr bool same(const SOURCE& a,const SOURCE& b) noexcept {
  return a.q_supplied==b.q_supplied&&P::equal(a.x,b.x)&&P::equal(a.y,b.y)&&P::equal(a.z,b.z)&&
   a.Q.kind==b.Q.kind&&a.Q.negative==b.Q.negative&&
   !R::cmp(a.Q.numerator,b.Q.numerator)&&!R::cmp(a.Q.denominator,b.Q.denominator);
 }
 static constexpr STATUS add(C::BUDGET& b,const NAT& a,const NAT& c,NAT& out) noexcept {
  C::RESULT<M> r{};auto s=C::execute(b,C::OP::ADD,a,c,r);
  if(s==C::STEP::O_LIMIT)return STATUS::O_LIMIT;
  if(s!=C::STEP::EXACT)return STATUS::CAPACITY;
  out=r.value;return STATUS::EXACT;
 }
 static constexpr STATUS square(C::BUDGET& b,const AXIS& a,NAT& out) noexcept {
  NAT f{},total{};auto k=a.magnitude;
  for(unsigned i=0;i<N;++i)f.limb[i]=k.limb[i];
  while(!R::zero(k)){
   if(k.limb[0]&1u){auto s=add(b,total,f,total);if(s!=STATUS::EXACT)return s;}
   k=R::shr(k);
   if(!R::zero(k)){auto s=add(b,f,f,f);if(s!=STATUS::EXACT)return s;}
  }
  out=total;return STATUS::EXACT;
 }
 static constexpr STATUS construct(C::BUDGET& b,const SOURCE& src,LONGA& out) noexcept {
  if(b.stopped())return STATUS::O_LIMIT;
  if(!valid(src))return STATUS::INVALID;
  if(R::zero(src.x.magnitude)&&R::zero(src.y.magnitude)&&R::zero(src.z.magnitude))
   return STATUS::SINGULAR;
  NAT d{};const AXIS a[3]={src.x,src.y,src.z};
  for(const auto& x:a){
   NAT q{};auto s=square(b,x,q);if(s!=STATUS::EXACT)return s;
   s=add(b,d,q,d);if(s!=STATUS::EXACT)return s;
  }
  out={src,d,true};return STATUS::EXACT;
 }
 static constexpr bool shaped(const LONGA& v) noexcept {
  return v.formed&&valid(v.source)&&!R::zero(v.radius_squared)&&
   !(R::zero(v.source.x.magnitude)&&R::zero(v.source.y.magnitude)&&R::zero(v.source.z.magnitude));
 }
 static constexpr STATUS audit(C::BUDGET& b,const SOURCE& reference,const LONGA& observed) noexcept {
  if(!shaped(observed))return STATUS::INVALID;
  if(!same(reference,observed.source))return STATUS::MISMATCH;
  LONGA expected{};auto s=construct(b,reference,expected);
  if(s!=STATUS::EXACT)return s;
  return R::cmp(expected.radius_squared,observed.radius_squared)==0?STATUS::EXACT:STATUS::MISMATCH;
 }
 // R28 transport uses FULL 512-bit registers, including zero padding.
 // Tag = domain/sign (high byte) | block index (low 24 bits).
 // NAT bound implies at most 2^23 blocks; no old 16-bit index collision.
 // New tag layout is not wire-compatible with R15 PACK.
 template<unsigned K> static constexpr bool block(const R::NAT<K>& n,
  FIELD field,bool negative,unsigned index,S::Register& out) noexcept {
  const auto f=static_cast<unsigned>(field);
  if(f>5||index>=(K+15u)/16u||index>=0x01000000u)return false;
  auto v=S::make_register(512u,((1u+2u*f+unsigned(negative))<<24)|index);
  for(unsigned j=0;j<16u&&16u*index+j<K;++j)v.limb[j]=n.limb[16u*index+j];
  v.digest=S::checksum(v);
  if(!S::GUARDMEMORYGUARD(v))return false;
  out=v;return true;
 }
 static constexpr unsigned blocks(FIELD field) noexcept {
  const unsigned f=static_cast<unsigned>(field);
  return f>5?0u:field==FIELD::RADIUS_SQUARED?(M+15u)/16u:(N+15u)/16u;
 }
 static constexpr bool read_block(const LONGA& v,FIELD f,unsigned i,S::Register& out) noexcept {
  if(!shaped(v))return false;
  switch(f){
   case FIELD::X:return block(v.source.x.magnitude,f,v.source.x.negative,i,out);
   case FIELD::Y:return block(v.source.y.magnitude,f,v.source.y.negative,i,out);
   case FIELD::Z:return block(v.source.z.magnitude,f,v.source.z.negative,i,out);
   case FIELD::Q_NUMERATOR:return block(v.source.Q.numerator,f,v.source.Q.negative,i,out);
   case FIELD::Q_DENOMINATOR:return block(v.source.Q.denominator,f,false,i,out);
   case FIELD::RADIUS_SQUARED:return block(v.radius_squared,f,false,i,out);
  }
  return false;
 }
 // Reference-derived per-block verification, not authenticated durable custody.
 static constexpr bool check_block(const LONGA& reference,FIELD f,unsigned i,
  const S::Register& observed) noexcept {
  S::Register expected{};
  return read_block(reference,f,i,expected)&&S::same(expected,observed);
 }
};
inline constexpr bool Q_ROLE_CONFIRMED=false;
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
