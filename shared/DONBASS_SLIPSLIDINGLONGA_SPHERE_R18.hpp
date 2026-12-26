/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "DONBASS_SLIPLIDINGLONGA_R15.hpp"
namespace SWE::DONBASS::BUF33::SPHERE_R18 {
namespace C=::SWE::DONBASS::BUF33::CENTRIX_R15;
namespace R=C::R;
enum class STATUS { EXACT,LIMIT,INVALID,CAPACITY,GUARD };
// One-based BASE partner map; independent of values and geometry.
inline constexpr unsigned PARTNER[10]={7,8,3,10,6,5,1,2,9,4};
constexpr unsigned partner(unsigned base) noexcept {
 return base>=1&&base<=10?PARTNER[base-1]:0;
}
constexpr bool involution() noexcept {
 for(unsigned i=1;i<=10;++i)if(partner(partner(i))!=i)return false;
 return true;
}
static_assert(involution()&&partner(3)==3&&partner(9)==9);
template<unsigned N> constexpr bool digit_append(R::NAT<N>& a,unsigned digit) noexcept {
 R::NAT<N> ten{},d{},v{};
 if(digit>9||!R::import(10,ten)||!R::import(digit,d)||
 !R::mul(a,ten,v)||!R::add(v,d,v))return false;
 a=v;return true;
}
// Caller supplies a readable span; no unbounded C-string scan.
// Grammar: optional sign, ASCII digits, optional /positive digits, or infinity.
template<unsigned N> constexpr STATUS parse(const char* s,unsigned len,R::RATIONAL<N>& out) noexcept {
 if(!s||!len)return STATUS::INVALID;
 unsigned i=0;bool neg=false;
 if(s[i]=='-'||s[i]=='+'){neg=s[i]=='-';++i;}
 if(i==len)return STATUS::INVALID;
 if(len-i==8&&s[i]=='i'&&s[i+1]=='n'&&s[i+2]=='f'&&s[i+3]=='i'&&
 s[i+4]=='n'&&s[i+5]=='i'&&s[i+6]=='t'&&s[i+7]=='y'){
  out=R::infinity<N>(neg);return STATUS::LIMIT;
 }
 unsigned sep=len;
 for(unsigned k=i;k<len;++k){
  if(s[k]=='/'){
   if(sep!=len||k==i||k==len-1)return STATUS::INVALID;
   sep=k;
  }else if(s[k]<'0'||s[k]>'9')return STATUS::INVALID;
 }
 R::RATIONAL<N> v{};
 for(unsigned k=i;k<sep;++k)
  if(!digit_append(v.numerator,unsigned(s[k]-'0')))return STATUS::CAPACITY;
 if(sep!=len){
  v.denominator={};
  for(unsigned k=sep+1;k<len;++k)
   if(!digit_append(v.denominator,unsigned(s[k]-'0')))return STATUS::CAPACITY;
 }
 if(R::zero(v.denominator))return STATUS::INVALID;
 v.negative=neg&&!R::zero(v.numerator);
 out=v;return STATUS::EXACT;
}
template<unsigned N> struct MODEL {
 // Source capacity selected explicitly; transport R15 PACK permits M<=321.
 static_assert(N>=1&&N<=160);
 static constexpr unsigned M=2*N+1;
 using SOURCE=R::RATIONAL<N>;using NAT=R::NAT<M>;using Q=R::RATIONAL<M>;
 struct JEWLA { Q exact{}; C::PACK<M> numerator{},denominator{}; };
 struct SLIPSLIDINGLONGA {
  SOURCE signed_radius{};int clip_percent{};
  STATUS status{STATUS::INVALID};
  JEWLA signed_guard{},radius{},whole_pi{},upper_pi{},lower_pi{},arc_radius_squared{};
 };
 static constexpr bool seal(const NAT& n,const NAT& d,bool neg,unsigned id,JEWLA& out) noexcept {
  JEWLA v{};v.exact.numerator=n;v.exact.denominator=d;
  v.exact.negative=neg&&!R::zero(n);
  if(!R::accounting(v.exact)||!C::pack(n,id*4+(v.exact.negative?1u:0u),v.numerator)||
     !C::pack(d,id*4+2,v.denominator))return false;
  out=v;return true;
 }
 static constexpr bool scale(const NAT& a,unsigned factor,NAT& out) noexcept {
  NAT k{};return R::import(factor,k)&&R::mul(a,k,out);
 }
 static constexpr bool same(const JEWLA& a,const JEWLA& b) noexcept {
  return R::accounting(a.exact)&&R::accounting(b.exact)&&
   a.exact.negative==b.exact.negative&&R::cmp(a.exact.numerator,b.exact.numerator)==0&&
   R::cmp(a.exact.denominator,b.exact.denominator)==0&&
   C::same(a.numerator,b.numerator)&&C::same(a.denominator,b.denominator);
 }
 // c=r*p/100. Largest factors <=10000; all products <2^(64N+14).
 // 2N+1 limbs suffice; exact unreduced fractions, no rounding.
 static constexpr STATUS construct(const SOURCE& src,int p,SLIPSLIDINGLONGA& out) noexcept {
  if(!R::valid(src)||p<-100||p>100)return STATUS::INVALID;
  SLIPSLIDINGLONGA v{};v.signed_radius=src;v.clip_percent=p;
  if(src.kind!=R::KIND::FINITE){
   v.status=STATUS::LIMIT;v.signed_guard.exact=R::infinity<M>(src.kind==R::KIND::NEGATIVE_INFINITY);
   v.radius.exact=R::infinity<M>(false);v.whole_pi.exact=R::infinity<M>(false);
   // No finite ARC or cap is defined at an infinite limit.
   out=v;return STATUS::LIMIT;
  }
  NAT n{},d{},n2{},d2{},whole{},upper{},lower{},capden{},arc{},arcden{},sum{},check{};
  for(unsigned i=0;i<N;++i){n.limb[i]=src.numerator.limb[i];d.limb[i]=src.denominator.limb[i];}
  if(!R::mul(n,n,n2)||!R::mul(d,d,d2)||!scale(n2,4,whole)||
     !scale(n2,unsigned(2*(100-p)),upper)||!scale(n2,unsigned(2*(100+p)),lower)||
     !scale(d2,100,capden)||!scale(n2,unsigned(10000-p*p),arc)||
     !scale(d2,10000,arcden)||!R::add(upper,lower,sum)||!scale(whole,100,check))
     return STATUS::CAPACITY;
  if(R::cmp(sum,check)!=0)return STATUS::GUARD;
  if(!seal(n,d,src.negative,1,v.signed_guard)||!seal(n,d,false,2,v.radius)||
     !seal(whole,d2,false,3,v.whole_pi)||!seal(upper,capden,false,4,v.upper_pi)||
     !seal(lower,capden,false,5,v.lower_pi)||!seal(arc,arcden,false,6,v.arc_radius_squared))
     return STATUS::GUARD;
  v.status=STATUS::EXACT;out=v;return STATUS::EXACT;
 }
 // Recompute from separately retained source; not authentication.
 static constexpr bool audit(const SOURCE& src,int p,const SLIPSLIDINGLONGA& observed) noexcept {
  SLIPSLIDINGLONGA v{};
  if(construct(src,p,v)!=STATUS::EXACT||observed.status!=STATUS::EXACT||
     observed.clip_percent!=p||src.kind!=observed.signed_radius.kind||
     src.negative!=observed.signed_radius.negative||
     R::cmp(src.numerator,observed.signed_radius.numerator)||
     R::cmp(src.denominator,observed.signed_radius.denominator))return false;
  return same(v.signed_guard,observed.signed_guard)&&same(v.radius,observed.radius)&&
   same(v.whole_pi,observed.whole_pi)&&same(v.upper_pi,observed.upper_pi)&&
   same(v.lower_pi,observed.lower_pi)&&same(v.arc_radius_squared,observed.arc_radius_squared);
 }
};
inline constexpr bool FASTPI_DEFINED=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
