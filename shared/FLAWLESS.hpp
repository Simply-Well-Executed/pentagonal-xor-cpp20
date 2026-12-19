// SPDX-License-Identifier: 0BSD
#pragma once
#include "INFINITI_RATIONAL.hpp"
namespace GLONASS::FLAWLESS {
namespace R=::SWE::economics::INFINITI_RATIONAL;
template<unsigned N>using Q=R::RATIONAL<N>;
template<unsigned N>struct ZED {Q<N> lower{},upper{},first_omitted{},width{};unsigned jewels{};};
// Euler-accelerated arctangent. J0=2; J(k+1)=J(k)*(k+1)/(2k+3).
// From pi=4*integral_0^1 dt/(1+t*t), expand in (1-t*t)/2.
// All terms positive; successive ratios <1/2, so tail <2*J(count).
// EXACT means rational interval arithmetic, not an exact rational value of pi.
template<unsigned N>constexpr R::STATE PI(unsigned count,ZED<N>& out) noexcept {
 if(!count||count>4096)return R::STATE::UNDEFINED;
 Q<N> j{},s{},ratio{},two{},tail{},upper{};
 if(R::make(false,2,1,two)!=R::STATE::EXACT)return R::STATE::HOLD;
 j=two;
 for(unsigned k=0;k<count;++k){
  if(R::sum(s,j,s)!=R::STATE::EXACT||
     R::make(false,k+1,2*k+3,ratio)!=R::STATE::EXACT||
     R::product(j,ratio,j)!=R::STATE::EXACT)return R::STATE::HOLD;
 }
 if(R::product(two,j,tail)!=R::STATE::EXACT||
    R::sum(s,tail,upper)!=R::STATE::EXACT)return R::STATE::HOLD;
 out={s,upper,j,tail,count};return R::STATE::EXACT;
}
template<unsigned N>constexpr bool equal(const Q<N>& q,R::U n,R::U d) noexcept {
 Q<N> x{};return R::make(false,n,d,x)==R::STATE::EXACT&&
 q.kind==R::KIND::FINITE&&!q.negative&&R::cmp(q.numerator,x.numerator)==0&&R::cmp(q.denominator,x.denominator)==0;
}
constexpr bool regression() noexcept {
 ZED<2> z{};
 if(PI(1,z)!=R::STATE::EXACT||!equal(z.lower,2,1)||!equal(z.upper,10,3))return false;
 if(PI(6,z)!=R::STATE::EXACT||!equal(z.lower,10816,3465)||
 !equal(z.first_omitted,32,3003)||!equal(z.width,64,3003))return false;
 if(PI(0,z)!=R::STATE::UNDEFINED||z.jewels!=6)return false;
 return PI(4097,z)==R::STATE::UNDEFINED&&z.jewels==6;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
