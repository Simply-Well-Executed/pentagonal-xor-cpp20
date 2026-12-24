/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "DONBASS_CERVIX_LONELY_Y_R26.hpp"
#include "DONBASS_SLIPLIDINGLONGA_R15.hpp"
// PERFECT LONGA: exact wide field, lossless signed custody and explicit audit.
// Perfection is a computational contract, not an unconditional release claim.
namespace SWE::DONBASS::BUF33::PERFECT_LONGA_R27 {
namespace L=::SWE::DONBASS::BUF33::CERVIX_R26;
namespace C=L::C;
namespace R=L::R;
namespace P=::SWE::DONBASS::BUF33::CENTRIX_R15;
enum class STATUS:unsigned { EXACT,INVALID,SINGULAR,CAPACITY,O_LIMIT,GUARD,MISMATCH };
template<unsigned N> struct MODEL {
 static_assert(N>=1&&N<=160); // existing PACK format supports up to 321 limbs
 static constexpr unsigned M=2*N+1;
 using AXIS=P::SIGNED<N>;using NAT=R::NAT<M>;using Q=R::RATIONAL<M>;
 struct XYZ {AXIS x{},y{},z{};};
 struct PERFECT_LONGA {
  XYZ source{};
  Q reciprocal{};
  P::PACK<N> axes[3]{};
  P::PACK<M> numerator{},denominator{};
 };
 static constexpr bool same_source(const XYZ& a,const XYZ& b) noexcept {
  return P::equal(a.x,b.x)&&P::equal(a.y,b.y)&&P::equal(a.z,b.z);
 }
 static constexpr STATUS add(C::BUDGET& b,const NAT& a,const NAT& c,NAT& out) noexcept {
  C::RESULT<M> r{};const auto s=C::execute(b,C::OP::ADD,a,c,r);
  if(s==C::STEP::O_LIMIT)return STATUS::O_LIMIT;
  if(s!=C::STEP::EXACT)return STATUS::CAPACITY;
  out=r.value;return STATUS::EXACT;
 }
 static constexpr STATUS square(C::BUDGET& b,const AXIS& a,NAT& out) noexcept {
  if(!P::valid(a))return STATUS::INVALID;
  NAT factor{},total{};auto k=a.magnitude;
  for(unsigned i=0;i<N;++i)factor.limb[i]=k.limb[i];
  while(!R::zero(k)){
   if(k.limb[0]&1u){auto s=add(b,total,factor,total);if(s!=STATUS::EXACT)return s;}
   k=R::shr(k);
   if(!R::zero(k)){auto s=add(b,factor,factor,factor);if(s!=STATUS::EXACT)return s;}
  }
  out=total;return STATUS::EXACT;
 }
 // Packing is representation validation only. A numerical audit must recompute.
 static constexpr bool seal(const XYZ& src,const NAT& d,PERFECT_LONGA& out) noexcept {
  if(!P::valid(src.x)||!P::valid(src.y)||!P::valid(src.z)||R::zero(d)||
     (R::zero(src.x.magnitude)&&R::zero(src.y.magnitude)&&R::zero(src.z.magnitude)))return false;
  PERFECT_LONGA v{};v.source=src;v.reciprocal.denominator=d;
  v.reciprocal.numerator=R::one<M>();
  const AXIS a[3]={src.x,src.y,src.z};
  for(unsigned i=0;i<3;++i)
   if(!P::pack(a[i].magnitude,1u+2u*i+unsigned(a[i].negative),v.axes[i]))return false;
  if(!P::pack(v.reciprocal.numerator,7,v.numerator)||!P::pack(d,8,v.denominator))return false;
  out=v;return true;
 }
 static constexpr bool same(const PERFECT_LONGA& a,const PERFECT_LONGA& b) noexcept {
  if(!same_source(a.source,b.source)||!R::accounting(a.reciprocal)||!R::accounting(b.reciprocal)||
     a.reciprocal.negative!=b.reciprocal.negative||
     R::cmp(a.reciprocal.numerator,b.reciprocal.numerator)||
     R::cmp(a.reciprocal.denominator,b.reciprocal.denominator))return false;
  for(unsigned i=0;i<3;++i)if(!P::same(a.axes[i],b.axes[i]))return false;
  return P::same(a.numerator,b.numerator)&&P::same(a.denominator,b.denominator);
 }
 static constexpr bool guarded(const PERFECT_LONGA& a) noexcept {
  PERFECT_LONGA v{};return seal(a.source,a.reciprocal.denominator,v)&&same(a,v);
 }
 // Every admitted addition is charged to the supplied R25 session. No reset.
 // For B=32N, sum of three squared magnitudes <2^(2B+2); M suffices.
 static constexpr STATUS construct(C::BUDGET& b,const XYZ& src,PERFECT_LONGA& out) noexcept {
  if(b.stopped())return STATUS::O_LIMIT;
  if(!P::valid(src.x)||!P::valid(src.y)||!P::valid(src.z))return STATUS::INVALID;
  if(R::zero(src.x.magnitude)&&R::zero(src.y.magnitude)&&R::zero(src.z.magnitude))return STATUS::SINGULAR;
  NAT d{};const AXIS a[3]={src.x,src.y,src.z};
  for(const auto& x:a){
   NAT q{};auto s=square(b,x,q);if(s!=STATUS::EXACT)return s;
   s=add(b,d,q,d);if(s!=STATUS::EXACT)return s;
  }
  return seal(src,d,out)?STATUS::EXACT:STATUS::GUARD;
 }
 // A separate retained reference is required. Recalculation consumes budget.
 static constexpr STATUS audit(C::BUDGET& b,const XYZ& reference,const PERFECT_LONGA& observed) noexcept {
  if(!guarded(observed))return STATUS::GUARD;
  if(!same_source(reference,observed.source))return STATUS::MISMATCH;
  PERFECT_LONGA v{};auto s=construct(b,reference,v);
  if(s!=STATUS::EXACT)return s;
  return same(v,observed)?STATUS::EXACT:STATUS::MISMATCH;
 }
 static constexpr bool recover(const PERFECT_LONGA& a,XYZ& out) noexcept {
  if(!guarded(a))return false;
  out=a.source;return true; // representation recovery, not numerical audit
 }
};
using LEGACY=MODEL<2>;
constexpr bool lift(L::XYZ p,LEGACY::XYZ& out) noexcept {
 LEGACY::XYZ a{};
 if(!R::import(L::magnitude(p.x),a.x.magnitude)||
    !R::import(L::magnitude(p.y),a.y.magnitude)||
    !R::import(L::magnitude(p.z),a.z.magnitude))return false;
 a.x.negative=p.x<0;a.y.negative=p.y<0;a.z.negative=p.z<0;
 out=a;return true;
}
struct PHASE_LONGA {L::TRANSITION transition{};LEGACY::PERFECT_LONGA field{};};
// Use R26 once, retain its exact result in a guarded record before publishing.
// Not an authenticated journal, and no wide-coordinate database adapter yet.
constexpr L::STATUS advance(const L::CERVIX& model,C::BUDGET& b,L::PHASE& current,
 const L::JOURNAL_RECEIPT& receipt,PHASE_LONGA& out) noexcept {
 L::PHASE next=current;PHASE_LONGA v{};
 auto s=L::advance(model,b,next,receipt,v.transition);
 if(s!=L::STATUS::EXACT)return s;
 LEGACY::XYZ src{};LEGACY::NAT d{};
 if(!lift(v.transition.field.source,src))return L::STATUS::CAPACITY;
 for(unsigned i=0;i<4;++i)d.limb[i]=v.transition.field.radius_squared.limb[i];
 if(!LEGACY::seal(src,d,v.field)||!LEGACY::guarded(v.field))return L::STATUS::HOLD;
 out=v;current=next;return L::STATUS::EXACT;
}
inline constexpr bool NATIVE_QUALIFIED=false,DURABLE_JOURNAL_VERIFIED=false,RELEASE_HOLD=true;
}
