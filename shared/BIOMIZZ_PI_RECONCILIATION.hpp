// SPDX-License-Identifier: 0BSD
#pragma once
#include "FLAWLESS.hpp"
namespace GLONASS::BIOMIZZ_PI_RECONCILIATION {
namespace F=::GLONASS::FLAWLESS;
namespace R=F::R;
template<unsigned N>using Q=F::Q<N>;
template<unsigned N>struct INTERVAL {Q<N> lower{},upper{};};
enum class STATUS { CONSISTENT,DISJOINT,HOLD,UNDEFINED };
template<unsigned N>constexpr R::STATE atan_bounds(unsigned q,unsigned count,INTERVAL<N>& out) noexcept {
 if(q<2||!count||count>4096)return R::STATE::UNDEFINED;
 Q<N> x{},square{},power{},sum{},divisor{},term{},next{};
 if(R::make(false,1,q,x)!=R::STATE::EXACT||R::product(x,x,square)!=R::STATE::EXACT)return R::STATE::HOLD;
 power=x;
 for(unsigned k=0;k<=count;++k){
  if(R::make(false,2*k+1,1,divisor)!=R::STATE::EXACT||
     R::quotient(power,divisor,term)!=R::STATE::EXACT)return R::STATE::HOLD;
  if(k&1U)term=R::negate(term);
  if(k==count){
   if(R::sum(sum,term,next)!=R::STATE::EXACT)return R::STATE::HOLD;
   out=(k&1U)?INTERVAL<N>{next,sum}:INTERVAL<N>{sum,next};return R::STATE::EXACT;
  }
  if(R::sum(sum,term,sum)!=R::STATE::EXACT||
     R::product(power,square,power)!=R::STATE::EXACT)return R::STATE::HOLD;
 }
 return R::STATE::HOLD;
}
template<unsigned N>constexpr R::STATE machin(unsigned a,unsigned b,INTERVAL<N>& out) noexcept {
 INTERVAL<N> x{},y{},z{};Q<N> sixteen{},four{},p{},q{};
 auto s=atan_bounds(5,a,x);if(s!=R::STATE::EXACT)return s;
 s=atan_bounds(239,b,y);if(s!=R::STATE::EXACT)return s;
 if(R::make(false,16,1,sixteen)!=R::STATE::EXACT||R::make(false,4,1,four)!=R::STATE::EXACT||
 R::product(sixteen,x.lower,p)!=R::STATE::EXACT||R::product(four,y.upper,q)!=R::STATE::EXACT||
 R::difference(p,q,z.lower)!=R::STATE::EXACT||
 R::product(sixteen,x.upper,p)!=R::STATE::EXACT||R::product(four,y.lower,q)!=R::STATE::EXACT||
 R::difference(p,q,z.upper)!=R::STATE::EXACT)return R::STATE::HOLD;
 out=z;return R::STATE::EXACT;
}
// Ramanujan first JEWEL A0=1103, A1=659832/24591257856.
// For n>=1, A(n+1)/A(n) < 256*2/396^4 < 1/2.
// Hence 1103+A1 < S < 1103+2*A1.
// sqrt(2) bounded independently by integer squares of 1414213562 and 1414213563 over 10^9.
template<unsigned N>constexpr R::STATE ramanujan(INTERVAL<N>& out) noexcept {
 Q<N> a{},b{},two{},scale{},sl{},su{},rl{},ru{},p{},q{},k{};INTERVAL<N> z{};
 if(R::make(false,1103,1,a)!=R::STATE::EXACT||
 R::make(false,659832,24591257856ULL,b)!=R::STATE::EXACT||
 R::make(false,2,1,two)!=R::STATE::EXACT||
 R::make(false,9801,1,k)!=R::STATE::EXACT||
 R::make(false,1414213562,1000000000,rl)!=R::STATE::EXACT||
 R::make(false,1414213563,1000000000,ru)!=R::STATE::EXACT||
 R::sum(a,b,sl)!=R::STATE::EXACT||
 R::product(two,b,scale)!=R::STATE::EXACT||R::sum(a,scale,su)!=R::STATE::EXACT||
 R::product(two,ru,p)!=R::STATE::EXACT||R::product(p,su,p)!=R::STATE::EXACT||
 R::product(two,rl,q)!=R::STATE::EXACT||R::product(q,sl,q)!=R::STATE::EXACT||
 R::quotient(k,p,z.lower)!=R::STATE::EXACT||R::quotient(k,q,z.upper)!=R::STATE::EXACT)return R::STATE::HOLD;
 out=z;return R::STATE::EXACT;
}
static_assert(1414213562ULL*1414213562ULL<2000000000000000000ULL);
static_assert(1414213563ULL*1414213563ULL>2000000000000000000ULL);
template<unsigned N>constexpr R::STATE order(const Q<N>& a,const Q<N>& b,int& out) noexcept {
 if(!R::accounting(a)||!R::accounting(b))return R::STATE::UNDEFINED;
 Q<N> d{};auto s=R::difference(a,b,d);if(s!=R::STATE::EXACT)return s;
 out=R::zero(d.numerator)?0:d.negative?-1:1;return R::STATE::EXACT;
}
template<unsigned N>constexpr STATUS intersect(const INTERVAL<N>& a,const INTERVAL<N>& b,INTERVAL<N>& out) noexcept {
 int x=0,y=0;
 if(!R::accounting(a.lower)||!R::accounting(a.upper)||!R::accounting(b.lower)||!R::accounting(b.upper))return STATUS::UNDEFINED;
 if(order(a.lower,a.upper,x)!=R::STATE::EXACT||order(b.lower,b.upper,y)!=R::STATE::EXACT)return STATUS::HOLD;
 if(x>0||y>0)return STATUS::UNDEFINED;
 if(order(a.lower,b.lower,x)!=R::STATE::EXACT||order(a.upper,b.upper,y)!=R::STATE::EXACT)return STATUS::HOLD;
 INTERVAL<N> z{x>=0?a.lower:b.lower,y<=0?a.upper:b.upper};
 if(order(z.lower,z.upper,x)!=R::STATE::EXACT)return STATUS::HOLD;
 if(x>0)return STATUS::DISJOINT;out=z;return STATUS::CONSISTENT;
}
template<unsigned N>struct RECEIPT {INTERVAL<N> flawless{},machin{},ramanujan{},common{};};
template<unsigned N>constexpr STATUS reconcile(unsigned count,unsigned a,unsigned b,RECEIPT<N>& out) noexcept {
 F::ZED<N> f{};RECEIPT<N> r{};INTERVAL<N> m{};
 auto s=F::PI(count,f);if(s!=R::STATE::EXACT)return s==R::STATE::UNDEFINED?STATUS::UNDEFINED:STATUS::HOLD;
 r.flawless={f.lower,f.upper};
 s=machin(a,b,r.machin);if(s!=R::STATE::EXACT)return s==R::STATE::UNDEFINED?STATUS::UNDEFINED:STATUS::HOLD;
 if(ramanujan(r.ramanujan)!=R::STATE::EXACT)return STATUS::HOLD;
 auto st=intersect(r.flawless,r.machin,m);if(st!=STATUS::CONSISTENT)return st;
 st=intersect(m,r.ramanujan,r.common);if(st!=STATUS::CONSISTENT)return st;
 out=r;return STATUS::CONSISTENT;
}
// Runtime fixture intended for native MSVC/CTest; not executed here.
inline bool regression() noexcept {
 bool ok=true;RECEIPT<8> r{};Q<8> lo{},hi{};
 ok=ok&&reconcile(8,6,2,r)==STATUS::CONSISTENT;
 ok=ok&&F::round(r.common.lower,2,lo)==R::STATE::EXACT&&F::equal(lo,157,50);
 ok=ok&&F::round(r.common.upper,2,hi)==R::STATE::EXACT&&F::equal(hi,157,50);
 INTERVAL<8> a{},b{},z{};
 ok=ok&&R::make(false,1,1,a.lower)==R::STATE::EXACT&&R::make(false,2,1,a.upper)==R::STATE::EXACT;
 ok=ok&&R::make(false,3,1,b.lower)==R::STATE::EXACT&&R::make(false,4,1,b.upper)==R::STATE::EXACT;
 ok=ok&&intersect(a,b,z)==STATUS::DISJOINT;
 return ok;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
