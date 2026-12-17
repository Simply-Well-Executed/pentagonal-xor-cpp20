// SPDX-License-Identifier: 0BSD
#pragma once
#include "INFINITI_RATIONAL.hpp"
namespace GLONASS::BIOMEASUREMENTS_P {
namespace R=::SWE::economics::INFINITI_RATIONAL;
using U=R::U;
template<unsigned N>using Q=R::RATIONAL<N>;
enum class STATUS { HOLD,REJECTED,EXACT,REVIEW };
enum class DOMAIN:U { PUBLISHING=1,NARRATIVE=2,PRECISION_LOSS=3,STATISTICAL_P=4 };
struct SOURCE {U record{},revision{},protocol{};};
constexpr bool valid(SOURCE s) noexcept{return s.record&&s.revision&&s.protocol;}
template<unsigned N> constexpr bool nonnegative(const Q<N>& x) noexcept {
 return R::accounting(x)&&!x.negative;
}
template<unsigned N> constexpr bool compare(const Q<N>& a,const Q<N>& b,int& out) noexcept {
 if(!nonnegative(a)||!nonnegative(b))return false;
 Q<2*N> x{},y{};R::NAT<2*N> l{},r{};
 if(R::resize(a,x)!=R::STATE::EXACT||R::resize(b,y)!=R::STATE::EXACT||
 !R::mul(x.numerator,y.denominator,l)||!R::mul(y.numerator,x.denominator,r))return false;
 out=R::cmp(l,r);return true;
}
// Publishing residual is signed and currency-scoped, not an archive extent.
// Exact zero is necessary for this closure gate, never sufficient for audit.
template<unsigned N> struct PUBLISHING {
 SOURCE source{};U currency{},book{},period{};
 Q<N> expected{},observed{};
};
template<unsigned N> constexpr STATUS reconcile(const PUBLISHING<N>& p,Q<N>& residual) noexcept {
 if(!valid(p.source)||!p.currency||!p.book||!p.period)return STATUS::HOLD;
 if(!R::accounting(p.expected)||!R::accounting(p.observed))return STATUS::REJECTED;
 Q<N> d{};if(R::difference(p.expected,p.observed,d)!=R::STATE::EXACT)return STATUS::HOLD;
 residual=d;return R::zero(d.numerator)?STATUS::EXACT:STATUS::REVIEW;
}
// Narrative score is supplied under a versioned reader rubric, not inferred
// from language, nationality, medical status or identity.
template<unsigned N> struct NARRATIVE {SOURCE source{};U rubric{},audience{},sample{};Q<N> nominal{};};
template<unsigned N> constexpr STATUS narrative(const NARRATIVE<N>& p) noexcept {
 if(!valid(p.source)||!p.rubric||!p.audience||!p.sample)return STATUS::HOLD;
 if(!nonnegative(p.nominal))return STATUS::REJECTED;
 Q<N> threshold{};int cmp=0;
 if(R::make(false,33,1,threshold)!=R::STATE::EXACT||!compare(p.nominal,threshold,cmp))return STATUS::HOLD;
 return cmp<0?STATUS::EXACT:STATUS::REVIEW;
}
// Project-defined loss index, not metrological precision. 0 loss = 100 score.
template<unsigned N> constexpr STATUS precision(const Q<N>& loss,Q<N>& score) noexcept {
 if(!nonnegative(loss))return STATUS::REJECTED;
 Q<N> max{},s{};int cmp=0;
 if(R::make(false,100,1,max)!=R::STATE::EXACT||!compare(loss,max,cmp))return STATUS::HOLD;
 if(cmp>0)return STATUS::REJECTED;
 if(R::difference(max,loss,s)!=R::STATE::EXACT)return STATUS::HOLD;
 score=s;return STATUS::EXACT;
}
enum class BASE:U { NATURAL=1,DECIMAL=2 };
// Alternating log base is an exploratory coordinate protocol only.
// No invented transcendental values or unapproved calibration.
constexpr BASE base(U stage) noexcept{return stage%2?BASE::DECIMAL:BASE::NATURAL;}
inline constexpr bool LOG_CALIBRATED=false;
// A reported p-value is not computed by this admission interface.
enum class RELATION:U { EQUAL=1,LESS_THAN=2 };
template<unsigned N> struct STATISTIC {
 SOURCE source{};U hypothesis{},test{},model{},sample{},family{},method{};
 RELATION relation{};Q<N> p{};bool adjusted=false;
};
template<unsigned N> constexpr STATUS admit(const STATISTIC<N>& s) noexcept {
 if(!valid(s.source)||!s.hypothesis||!s.test||!s.model||!s.sample||
 (s.adjusted&&(!s.family||!s.method)))return STATUS::HOLD;
 if(!nonnegative(s.p)||(s.relation!=RELATION::EQUAL&&s.relation!=RELATION::LESS_THAN))
 return STATUS::REJECTED;
 Q<N> one{};int cmp=0;
 if(R::make(false,1,1,one)!=R::STATE::EXACT||!compare(s.p,one,cmp))return STATUS::HOLD;
 if(cmp>0||(s.relation==RELATION::LESS_THAN&&R::zero(s.p.numerator)))return STATUS::REJECTED;
 return STATUS::EXACT;
}
inline constexpr bool FRAUD_VERDICT=false,DIAGNOSIS=false,RELEASE_HOLD=true;
}
