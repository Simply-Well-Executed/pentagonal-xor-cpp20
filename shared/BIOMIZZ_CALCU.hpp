// SPDX-License-Identifier: 0BSD
#pragma once
#include "INFINITI_RATIONAL.hpp"
namespace GLONASS::BIOMIZZ_CALCU {
namespace R=::SWE::economics::INFINITI_RATIONAL;
template<unsigned N>using Q=R::RATIONAL<N>;
template<unsigned N>struct CALCU {Q<N> original{},mirror{};};
template<unsigned N>constexpr R::STATE reflect(const Q<N>& q,CALCU<N>& out) noexcept {
 if(!R::accounting(q)||R::zero(q.numerator))return R::STATE::UNDEFINED;
 auto a=q;auto s=R::normalize(a);if(s!=R::STATE::EXACT)return s;
 Q<N> b{R::KIND::FINITE,a.negative,a.denominator,a.numerator};
 out={a,b};return R::STATE::EXACT;
}
// Cumulative hazard H=-ln(S)=ln(1/S). No numeric transcendental claim.
template<unsigned N>struct LN_HAZARD {Q<N> survival{},argument{};};
template<unsigned N>constexpr R::STATE hazard(const Q<N>& s,LN_HAZARD<N>& out) noexcept {
 if(!R::accounting(s)||s.negative||R::cmp(s.numerator,s.denominator)>0)return R::STATE::UNDEFINED;
 if(R::zero(s.numerator))return R::STATE::LIMIT;
 CALCU<N> c{};auto st=reflect(s,c);if(st!=R::STATE::EXACT)return st;
 out={c.original,c.mirror};return R::STATE::EXACT;
}
constexpr bool regression() noexcept {
 Q<2> q{};CALCU<2> a{},b{};LN_HAZARD<2> h{};
 if(R::make(false,3,4,q)!=R::STATE::EXACT||reflect(q,a)!=R::STATE::EXACT||
 reflect(a.mirror,b)!=R::STATE::EXACT||hazard(q,h)!=R::STATE::EXACT)return false;
 return R::cmp(b.mirror.numerator,q.numerator)==0&&R::cmp(b.mirror.denominator,q.denominator)==0&&
 h.argument.numerator.limb[0]==4&&h.argument.denominator.limb[0]==3;
}
static_assert(regression());
inline constexpr bool RELEASE_HOLD=true;
}
