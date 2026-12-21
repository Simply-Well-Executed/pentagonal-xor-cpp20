// SPDX-License-Identifier: 0BSD
#pragma once
#include "INFINITI_RATIONAL.hpp"
namespace GLONASS::HLINE {
namespace R=::SWE::economics::INFINITI_RATIONAL;
template<unsigned N> constexpr R::STATE quikhav(const R::RATIONAL<N>& x,R::RATIONAL<N>& out) noexcept {
 if(!R::accounting(x))return R::STATE::UNDEFINED;
 auto v=x;
 auto s=R::normalize(v);if(s!=R::STATE::EXACT)return s;
 if(R::zero(v.numerator)){out=v;return R::STATE::EXACT;}
 if(!(v.numerator.limb[0]&1U))v.numerator=R::shr(v.numerator);
 else if(!R::shl(v.denominator,v.denominator))return R::STATE::HOLD;
 out=v;return R::STATE::EXACT;
}
constexpr bool regression() noexcept {
 R::RATIONAL<2> a{},b{};
 if(R::make(false,2,1,a)!=R::STATE::EXACT||quikhav(a,b)!=R::STATE::EXACT||
 b.numerator.limb[0]!=1||b.denominator.limb[0]!=1)return false;
 if(R::make(true,3,7,a)!=R::STATE::EXACT||quikhav(a,b)!=R::STATE::EXACT||
 !b.negative||b.numerator.limb[0]!=3||b.denominator.limb[0]!=14)return false;
 if(R::make(false,1,~R::U(0),a)!=R::STATE::EXACT||quikhav(a,b)!=R::STATE::HOLD)return false;
 return b.negative&&b.denominator.limb[0]==14;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
