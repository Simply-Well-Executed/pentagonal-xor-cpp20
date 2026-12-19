// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOMIZZ_FACSIMILE.hpp"
namespace GLONASS::BIOMIZZ_QSTAR_FUSION {
namespace R=::SWE::economics::INFINITI_RATIONAL;
namespace F=::GLONASS::FLAWLESS;
template<unsigned N>using Q=R::RATIONAL<N>;
enum class STATUS { EXACT,HOLD,UNDEFINED };
template<unsigned N>struct RECEIPT {
 Q<N> capital{},numerator{},denominator{},ratio{},scaled{},rounded{},residual{};
 unsigned places{};
};
// Simulation scaling only; not a lending or regulatory capital rule.
// Preserve input and exact residual; no positive variance floor.
template<unsigned N>constexpr STATUS evaluate(const Q<N>& c,const Q<N>& x,const Q<N>& y,unsigned places,RECEIPT<N>& out) noexcept {
 if(!R::accounting(c)||!R::accounting(x)||!R::accounting(y)||c.negative||
 y.negative||R::zero(y.numerator)||places>18)return STATUS::UNDEFINED;
 RECEIPT<N> r{};r.capital=c;r.numerator=x;r.denominator=y;r.places=places;
 Q<N> square{};
 if(R::quotient(x,y,r.ratio)!=R::STATE::EXACT||
 R::product(r.ratio,r.ratio,square)!=R::STATE::EXACT||
 R::product(c,square,r.scaled)!=R::STATE::EXACT||
 F::round(r.scaled,places,r.rounded)!=R::STATE::EXACT||
 R::difference(r.scaled,r.rounded,r.residual)!=R::STATE::EXACT)return STATUS::HOLD;
 out=r;return STATUS::EXACT;
}
template<unsigned N>constexpr R::STATE coefficient(Q<N>& out) noexcept {
 return R::make(false,39,4,out); // 9 3/4, optional scenario coefficient
}
constexpr bool regression() noexcept {
 bool ok=true;Q<4> c{},x{},y{};RECEIPT<4> r{};
 ok=ok&&R::make(false,50000000,1,c)==R::STATE::EXACT;
 ok=ok&&R::make(false,20,1,x)==R::STATE::EXACT&&R::make(false,200,1,y)==R::STATE::EXACT;
 ok=ok&&evaluate(c,x,y,2,r)==STATUS::EXACT&&F::equal(r.scaled,500000,1);
 ok=ok&&coefficient(c)==R::STATE::EXACT&&R::make(false,1,1,x)==R::STATE::EXACT&&R::make(false,1000000,1,y)==R::STATE::EXACT;
 ok=ok&&evaluate(c,x,y,2,r)==STATUS::EXACT&&F::equal(r.scaled,39,4000000000000ULL)&&R::zero(r.rounded.numerator)&&F::equal(r.residual,39,4000000000000ULL);
 Q<4> zero{};
 ok=ok&&evaluate(c,zero,y,2,r)==STATUS::EXACT&&R::zero(r.scaled.numerator);
 ok=ok&&evaluate(c,x,zero,2,r)==STATUS::UNDEFINED&&R::zero(r.scaled.numerator);
 return ok;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
