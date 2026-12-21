// SPDX-License-Identifier: 0BSD
#pragma once
#include "INFINITI_RATIONAL.hpp"
#include "BIOMIZZ_BUDGETING.hpp"
namespace GLONASS::BIOMIZZ_JEWELS_LONGAS_TINGZ {
namespace R=::SWE::economics::INFINITI_RATIONAL;
namespace B=::GLONASS::BIOMIZZ_BUDGETING;
using U=R::U;
template<unsigned N>using Q=R::RATIONAL<N>;
template<unsigned N>struct JEWEL {U record{},source{},unit{};Q<N> value{};};
template<unsigned N>struct LONGA {U unit{},last_record{},count{};Q<N> value{};};
struct TINGZ {B::LEDGER budget{};B::LOGICAL_TIME time{};};
// Two N-limb products and their sum fit in 2*N+1 limbs.
// Normalize before narrowing, avoiding false overflow from unreduced sums.
// Capacity is intentionally bounded for this adapter, not the base engine.
template<unsigned N>constexpr R::STATE add(const Q<N>& a,const Q<N>& b,Q<N>& out) noexcept {
 static_assert(N>=1&&N<=64);
 if(!R::accounting(a)||!R::accounting(b))return R::STATE::UNDEFINED;
 Q<2*N+1> x{},y{},z{};
 if(R::resize(a,x)!=R::STATE::EXACT||R::resize(b,y)!=R::STATE::EXACT||
 R::sum(x,y,z)!=R::STATE::EXACT)return R::STATE::HOLD;
 return R::resize(z,out);
}
// Cross-cancel in widened storage, normalize, then narrow transactionally.
template<unsigned N>constexpr R::STATE multiply(const Q<N>& a,const Q<N>& b,Q<N>& out) noexcept {
 static_assert(N>=1&&N<=64);
 if(!R::accounting(a)||!R::accounting(b))return R::STATE::UNDEFINED;
 Q<2*N+1> x{},y{},z{};
 if(R::resize(a,x)!=R::STATE::EXACT||R::resize(b,y)!=R::STATE::EXACT||
 R::product(x,y,z)!=R::STATE::EXACT)return R::STATE::HOLD;
 return R::resize(z,out);
}
// Fused exact weighted term plus accumulator; do not narrow the term first.
// Width covers a three-factor numerator or denominator and carry.
template<unsigned N>constexpr R::STATE multiply_add(const Q<N>& acc,const Q<N>& a,const Q<N>& b,Q<N>& out) noexcept {
 static_assert(N>=1&&N<=64);
 if(!R::accounting(acc)||!R::accounting(a)||!R::accounting(b))return R::STATE::UNDEFINED;
 Q<3*N+1> s{},x{},y{},term{},z{};
 if(R::resize(acc,s)!=R::STATE::EXACT||R::resize(a,x)!=R::STATE::EXACT||
 R::resize(b,y)!=R::STATE::EXACT||R::product(x,y,term)!=R::STATE::EXACT||
 R::sum(s,term,z)!=R::STATE::EXACT)return R::STATE::HOLD;
 return R::resize(z,out);
}
template<unsigned N>struct RECEIPT {JEWEL<N> input{};LONGA<N> before{},after{};};
// One logical calculation event per admitted fold; not a CPU timing claim.
// Source record retained in receipt. Unit IDs and provenance are caller supplied.
// Budget and arithmetic commit atomically; failed attempts are not metered here.
template<unsigned N>constexpr R::STATE append(const LONGA<N>& a,const JEWEL<N>& j,const TINGZ& t,
 LONGA<N>& out,TINGZ& clock,RECEIPT<N>& evidence) noexcept {
 if(!a.unit||a.unit!=j.unit||!j.record||!j.source||j.record<=a.last_record||
 !R::accounting(a.value)||!R::accounting(j.value)||a.count==~U(0))return R::STATE::UNDEFINED;
 LONGA<N> v=a;TINGZ next=t;
 auto s=add(a.value,j.value,v.value);if(s!=R::STATE::EXACT)return s;
 auto cost=B::charge(t.budget,t.time,B::EVENT::CALCULATION,next.budget,next.time);
 if(cost!=B::STATUS::EXACT)return cost==B::STATUS::UNDEFINED?R::STATE::UNDEFINED:R::STATE::HOLD;
 v.last_record=j.record;++v.count;
 RECEIPT<N> r{j,a,v};out=v;clock=next;evidence=r;return R::STATE::EXACT;
}
template<unsigned N>constexpr bool equal(Q<N> a,bool neg,U n,U d) noexcept {
 Q<N> b{};return R::make(neg,n,d,b)==R::STATE::EXACT&&R::normalize(a)==R::STATE::EXACT&&
 a.negative==b.negative&&R::cmp(a.numerator,b.numerator)==0&&R::cmp(a.denominator,b.denominator)==0;
}
inline bool regression() noexcept {
 bool ok=true;Q<2> a{},b{},c{};
 ok=ok&&R::make(false,4,5,a)==R::STATE::EXACT&&R::make(false,1,5,b)==R::STATE::EXACT&&
 add(a,b,c)==R::STATE::EXACT&&equal(c,false,1,1);
 ok=ok&&R::make(false,1,6,a)==R::STATE::EXACT&&R::make(false,1,15,b)==R::STATE::EXACT&&
 add(a,b,c)==R::STATE::EXACT&&equal(c,false,7,30);
 ok=ok&&add(c,R::negate(c),c)==R::STATE::EXACT&&equal(c,false,0,1);
 // Narrow limbs: unreduced numerator exceeds 32 bits, final result fits.
 Q<1> x{},y{},z{};
 ok=ok&&R::make(false,4294967294ULL,3,x)==R::STATE::EXACT&&
 R::make(false,4294967293ULL,3,y)==R::STATE::EXACT&&add(x,y,z)==R::STATE::EXACT&&equal(z,false,2863311529ULL,1);
 LONGA<2> l{};l.unit=7;TINGZ t{};t.budget={B::UNIT::LOGICAL_TING,2,0,2,0};
 JEWEL<2> j{1,1,7,a};RECEIPT<2> r{};
 ok=ok&&append(l,j,t,l,t,r)==R::STATE::EXACT;
 j.record=2;j.value=b;
 ok=ok&&append(l,j,t,l,t,r)==R::STATE::EXACT&&equal(l.value,false,7,30)&&t.time.femtoseconds==20;
 j.record=3;
 ok=ok&&append(l,j,t,l,t,r)==R::STATE::HOLD&&l.count==2&&r.input.record==2;
 return ok;
}
inline bool product_regression() noexcept {
 bool ok=true;Q<1> a{},b{},s{},z{};
 ok=ok&&R::make(false,4294967295ULL,1,a)==R::STATE::EXACT&&
 R::make(false,1,4294967295ULL,b)==R::STATE::EXACT&&
 multiply(a,b,z)==R::STATE::EXACT&&equal(z,false,1,1);
 ok=ok&&R::make(false,2,1,b)==R::STATE::EXACT&&
 R::make(true,4294967295ULL,1,s)==R::STATE::EXACT;
 ok=ok&&multiply(a,b,z)==R::STATE::HOLD&&equal(z,false,1,1);
 ok=ok&&multiply_add(s,a,b,z)==R::STATE::EXACT&&equal(z,false,4294967295ULL,1);
 Q<2> x{},y{},v{};
 ok=ok&&R::make(true,3,4,x)==R::STATE::EXACT&&R::make(false,2,3,y)==R::STATE::EXACT&&
 multiply(x,y,v)==R::STATE::EXACT&&equal(v,true,1,2);
 return ok;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
