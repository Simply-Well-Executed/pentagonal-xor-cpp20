/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "DONBASS_PERFECT_LONGA_Q_R28.hpp"
namespace SWE::DONBASS::BUF33::TANDEM_R29 {
namespace H=::SWE::DONBASS::BUF33::PERFECT_LONGA_Q_R28;
namespace R=H::R;namespace C=H::C;namespace P=H::P;
using STATUS=H::STATUS;using U=R::U;
template<unsigned N> constexpr STATUS add(C::BUDGET& b,const R::NAT<N>& a,
 const R::NAT<N>& c,R::NAT<N>& out) noexcept {
 C::RESULT<N> v{};auto s=C::execute(b,C::OP::ADD,a,c,v);
 if(s==C::STEP::O_LIMIT)return STATUS::O_LIMIT;
 if(s!=C::STEP::EXACT)return STATUS::CAPACITY;
 out=v.value;return STATUS::EXACT;
}
// Exact product via admitted wide additions; no matrix product or hidden reset.
template<unsigned N> constexpr STATUS scale(C::BUDGET& b,R::NAT<N> f,
 R::NAT<N> k,R::NAT<N>& out) noexcept {
 if(b.stopped())return STATUS::O_LIMIT;
 R::NAT<N> total{};
 while(!R::zero(k)){
  if(k.limb[0]&1u){auto s=add(b,total,f,total);if(s!=STATUS::EXACT)return s;}
  k=R::shr(k);
  if(!R::zero(k)){auto s=add(b,f,f,f);if(s!=STATUS::EXACT)return s;}
 }
 out=total;return STATUS::EXACT;
}
template<unsigned N> struct MODEL {
 using OLD=H::MODEL<N>;using SOURCE=typename OLD::SOURCE;
 using NAT=typename OLD::NAT;using AXIS=typename OLD::AXIS;
 struct LONGA {SOURCE source{};NAT radius_squared{};bool formed{};};
 // A factored exact rational: sign * a * b / (c * d).
 // Numerators are unit or original coordinate magnitudes, with Q denominator
 // moved upstairs algebraically; neither product is evaluated here.
 struct TERM {bool negative{};R::NAT<N> a{},b{},c{};NAT d{};};
 enum class LANE:unsigned { SCALAR,X,Y,Z };
 static constexpr bool valid(const SOURCE& src) noexcept {
  return OLD::valid(src)&&!R::zero(src.Q.numerator);
 }
 static constexpr STATUS construct(C::BUDGET& b,const SOURCE& src,LONGA& out) noexcept {
  if(b.stopped())return STATUS::O_LIMIT;
  if(!OLD::valid(src))return STATUS::INVALID;
  if(R::zero(src.Q.numerator))return STATUS::SINGULAR;
  if(R::zero(src.x.magnitude)&&R::zero(src.y.magnitude)&&R::zero(src.z.magnitude))
   return STATUS::SINGULAR;
  NAT total{};const AXIS axes[3]={src.x,src.y,src.z};
  for(const auto& a:axes){
   NAT sq{};auto s=OLD::square(b,a,sq);if(s!=STATUS::EXACT)return s;
   s=OLD::add(b,total,sq,total);if(s!=STATUS::EXACT)return s;
  }
  out={src,total,true};return STATUS::EXACT;
 }
 static constexpr bool shaped(const LONGA& a) noexcept {
  return a.formed&&valid(a.source)&&!R::zero(a.radius_squared)&&
   !(R::zero(a.source.x.magnitude)&&R::zero(a.source.y.magnitude)&&R::zero(a.source.z.magnitude));
 }
 static constexpr bool term(const LONGA& a,LANE lane,TERM& out) noexcept {
  if(!shaped(a))return false;
  AXIS v{};
  switch(lane){
   case LANE::SCALAR:v.magnitude=R::one<N>();break;
   case LANE::X:v=a.source.x;break;
   case LANE::Y:v=a.source.y;break;
   case LANE::Z:v=a.source.z;break;
   default:return false;
  }
  const auto& q=a.source.Q;
  out={(v.negative!=q.negative)&&!R::zero(v.magnitude),v.magnitude,
       q.denominator,q.numerator,a.radius_squared};
  return true;
 }
 static constexpr STATUS audit(C::BUDGET& b,const SOURCE& reference,const LONGA& v) noexcept {
  if(!shaped(v))return STATUS::INVALID;
  if(!OLD::same(reference,v.source))return STATUS::MISMATCH;
  LONGA expected{};auto s=construct(b,reference,expected);
  if(s!=STATUS::EXACT)return s;
  return R::cmp(expected.radius_squared,v.radius_squared)==0?STATUS::EXACT:STATUS::MISMATCH;
 }
 // Preserve raw R28 field tags only; interpretation is separately versioned R29.
 static constexpr bool read_block(const LONGA& v,H::FIELD f,unsigned i,H::S::Register& out) noexcept {
  if(!shaped(v))return false;
  switch(f){
   case H::FIELD::X:return OLD::block(v.source.x.magnitude,f,v.source.x.negative,i,out);
   case H::FIELD::Y:return OLD::block(v.source.y.magnitude,f,v.source.y.negative,i,out);
   case H::FIELD::Z:return OLD::block(v.source.z.magnitude,f,v.source.z.negative,i,out);
   case H::FIELD::Q_NUMERATOR:return OLD::block(v.source.Q.numerator,f,v.source.Q.negative,i,out);
   case H::FIELD::Q_DENOMINATOR:return OLD::block(v.source.Q.denominator,f,false,i,out);
   case H::FIELD::RADIUS_SQUARED:return OLD::block(v.radius_squared,f,false,i,out);
  }
  return false;
 }
};
enum class UNIT:unsigned { INCH,MILLIMETRE };
template<unsigned N> struct RULER {
 R::RATIONAL<N> source{};
 UNIT from{},to{};
 R::RATIONAL<1> Q{}; // source units per target unit
 R::RATIONAL<N+1> result{}; // exact unreduced; numerator/denominator widened
};
template<unsigned N> constexpr STATUS ruler(C::BUDGET& b,const R::RATIONAL<N>& a,
 UNIT from,UNIT to,RULER<N>& out) noexcept {
 if(b.stopped())return STATUS::O_LIMIT;
 if(!R::accounting(a)||(from!=UNIT::INCH&&from!=UNIT::MILLIMETRE)||
    (to!=UNIT::INCH&&to!=UNIT::MILLIMETRE))return STATUS::INVALID;
 unsigned qn=1,qd=1;
 if(from!=to){qn=from==UNIT::MILLIMETRE?127u:5u;qd=from==UNIT::MILLIMETRE?5u:127u;}
 RULER<N> v{};v.source=a;v.from=from;v.to=to;
 v.Q.numerator.limb[0]=qn;v.Q.denominator.limb[0]=qd;
 R::NAT<N+1> n{},d{},k{};
 for(unsigned i=0;i<N;++i){n.limb[i]=a.numerator.limb[i];d.limb[i]=a.denominator.limb[i];}
 k.limb[0]=qd;auto s=scale(b,n,k,v.result.numerator);if(s!=STATUS::EXACT)return s;
 k.limb[0]=qn;s=scale(b,d,k,v.result.denominator);if(s!=STATUS::EXACT)return s;
 v.result.negative=a.negative;
 if(!R::accounting(v.result))return STATUS::INVALID;
 out=v;return STATUS::EXACT;
}
// Separate size planning from copying. Q is a positive rational size scale.
// Reserve ceil(base * Q) bytes, never confuse requested bytes with actual RAM.
inline constexpr U CAP_BYTES=4294967296ULL;
struct PLAN {U base{},reserved{};R::RATIONAL<2> Q{};};
constexpr STATUS plan(C::BUDGET& b,U base,const R::RATIONAL<2>& q,PLAN& out) noexcept {
 if(b.stopped())return STATUS::O_LIMIT;
 if(!base||base>CAP_BYTES||!R::accounting(q)||q.negative||R::zero(q.numerator))
  return STATUS::INVALID;
 R::NAT<4> a{},n{},d{},product{},cap{};
 if(!R::import(base,a)||!R::import(CAP_BYTES,cap))return STATUS::CAPACITY;
 for(unsigned i=0;i<2;++i){n.limb[i]=q.numerator.limb[i];d.limb[i]=q.denominator.limb[i];}
 auto s=scale(b,a,n,product);if(s!=STATUS::EXACT)return s;
 C::RESULT<4> div{};auto t=C::execute(b,C::OP::DIVIDE,product,d,div);
 if(t==C::STEP::O_LIMIT)return STATUS::O_LIMIT;
 if(t!=C::STEP::EXACT)return STATUS::CAPACITY;
 if(!R::zero(div.remainder)){s=add(b,div.value,R::one<4>(),div.value);if(s!=STATUS::EXACT)return s;}
 if(R::cmp(div.value,cap)>0)return STATUS::CAPACITY;
 out={base,U(div.value.limb[0])|(U(div.value.limb[1])<<32),q};return STATUS::EXACT;
}
// Fixed preallocated fixture; JMP is logical admission, not an OS allocation.
// PLAN is a caller record, not an authenticated receipt. Copy once per buffer.
template<unsigned K> requires(K>0) class BUFFER {
 unsigned char storage_[K]{};
 unsigned reserved_{},written_{};
 bool admitted_{},copied_{};
public:
 BUFFER() noexcept=default;
 BUFFER(const BUFFER&)=delete;BUFFER& operator=(const BUFFER&)=delete;
 STATUS JMP(C::BUDGET& budget,const PLAN& p) noexcept {
  if(admitted_||!p.base||!p.reserved||p.reserved>K||p.reserved>CAP_BYTES)return STATUS::INVALID;
  PLAN expected{};auto s=plan(budget,p.base,p.Q,expected);
  if(s!=STATUS::EXACT)return s;
  if(expected.reserved!=p.reserved)return STATUS::MISMATCH;
  reserved_=static_cast<unsigned>(p.reserved);admitted_=true;return STATUS::EXACT;
 }
 template<unsigned L> bool CPY(const unsigned char (&src)[L]) noexcept {
  if(!admitted_||copied_||L>reserved_)return false;
  for(unsigned i=0;i<L;++i)storage_[i]=src[i];
  written_=L;copied_=true;return true;
 }
 bool read(unsigned i,unsigned char& out)const noexcept {
  if(!copied_||i>=written_)return false;
  out=storage_[i];return true;
 }
 unsigned reserved()const noexcept{return reserved_;}
 unsigned written()const noexcept{return written_;}
};
inline constexpr bool TANDEM_NUMERATOR_CONFIRMED=false;
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
