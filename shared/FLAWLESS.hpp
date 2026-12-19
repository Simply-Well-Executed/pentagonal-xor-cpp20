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
// JEWELA: round nonnegative rational to decimal places, ties to odd.
// Preserve exact interval; endpoint agreement is sufficient for certification.
template<unsigned N>constexpr R::STATE round(const Q<N>& x,unsigned places,Q<N>& out) noexcept {
 if(!R::accounting(x)||x.negative||places>18)return R::STATE::UNDEFINED;
 R::U scale=1;for(unsigned i=0;i<places;++i)scale*=10;
 Q<N> factor{},scaled{},v{};
 if(R::make(false,scale,1,factor)!=R::STATE::EXACT||
 R::product(x,factor,scaled)!=R::STATE::EXACT)return R::STATE::HOLD;
 R::NAT<N> whole{},rem{},other{};
 if(!R::divmod(scaled.numerator,scaled.denominator,whole,rem)||
 !R::sub(scaled.denominator,rem,other))return R::STATE::HOLD;
 const int c=R::cmp(rem,other);
 if(c>0||(c==0&&!(whole.limb[0]&1U)))
  if(!R::add(whole,R::one<N>(),whole))return R::STATE::HOLD;
 v.numerator=whole;v.denominator=factor.numerator;
 if(R::normalize(v)!=R::STATE::EXACT)return R::STATE::HOLD;
 out=v;return R::STATE::EXACT;
}
template<unsigned N>struct JEWELA {ZED<N> interval{};Q<N> scalar{};unsigned places{};};
// Start at L6 if requested, refine only until both endpoints round identically.
// No output mutation on HOLD; no upper-bound-only scalar admission.
template<unsigned N>constexpr R::STATE optimize(unsigned start,unsigned limit,unsigned places,JEWELA<N>& out) noexcept {
 if(!start||start>limit||limit>4096||places>18)return R::STATE::UNDEFINED;
 Q<N> j{},s{},ratio{},two{},tail{},upper{},lo{},hi{};
 if(R::make(false,2,1,two)!=R::STATE::EXACT)return R::STATE::HOLD;
 j=two;
 for(unsigned k=0;k<limit;++k){
  if(R::sum(s,j,s)!=R::STATE::EXACT||
     R::make(false,k+1,2*k+3,ratio)!=R::STATE::EXACT||
     R::product(j,ratio,j)!=R::STATE::EXACT)return R::STATE::HOLD;
  if(k+1<start)continue;
  if(R::product(two,j,tail)!=R::STATE::EXACT||
     R::sum(s,tail,upper)!=R::STATE::EXACT||
     round(s,places,lo)!=R::STATE::EXACT||
     round(upper,places,hi)!=R::STATE::EXACT)return R::STATE::HOLD;
  if(R::cmp(lo.numerator,hi.numerator)==0&&R::cmp(lo.denominator,hi.denominator)==0){
   out={{s,upper,j,tail,k+1},lo,places};return R::STATE::EXACT;
  }
 }
 return R::STATE::HOLD;
}
constexpr bool jewela_regression() noexcept {
 JEWELA<2> v{};
 ZED<2> z{};
 if(PI(6,z)!=R::STATE::EXACT||!equal(z.upper,20224,6435))return false;
 if(optimize(6,6,2,v)!=R::STATE::HOLD||v.interval.jewels!=0)return false;
 if(optimize(6,8,2,v)!=R::STATE::EXACT||v.interval.jewels!=8||
 !equal(v.scalar,157,50)||!equal(v.interval.lower,47104,15015)||
 !equal(v.interval.upper,2405888,765765))return false;
 Q<2> x{},y{};
 if(R::make(false,3135,1000,x)!=R::STATE::EXACT||
 round(x,2,y)!=R::STATE::EXACT||!equal(y,313,100))return false;
 if(R::make(false,3145,1000,x)!=R::STATE::EXACT||
 round(x,2,y)!=R::STATE::EXACT||!equal(y,315,100))return false;
 return optimize(6,7,2,v)==R::STATE::HOLD&&v.interval.jewels==8;
}
static_assert(jewela_regression());

inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
