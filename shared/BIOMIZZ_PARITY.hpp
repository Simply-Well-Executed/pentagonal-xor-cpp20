// SPDX-License-Identifier: 0BSD
#pragma once
#include "INFINITI_RATIONAL.hpp"
#include "BIOMIZZ_CALCU.hpp"
#include "LAW_POWER.hpp"
namespace GLONASS::BIOMIZZ_PARITY {
namespace R=::SWE::economics::INFINITI_RATIONAL;
template<unsigned N>using Q=R::RATIONAL<N>;
enum class REL { NULL_STATE, LESS, EQUAL, GREATER };
enum class OP { FLOOR, CEILING };
constexpr OP flip(OP op) noexcept {return op==OP::FLOOR?OP::CEILING:OP::FLOOR;}
template<unsigned N>struct DIVISION {R::NAT<N> quotient{},remainder{};};
template<unsigned N>constexpr R::STATE division(const Q<N>& x,DIVISION<N>& out) noexcept {
 if(!R::accounting(x))return R::STATE::UNDEFINED;
 DIVISION<N> d{};
 if(!R::divmod(x.numerator,x.denominator,d.quotient,d.remainder))return R::STATE::HOLD;
 out=d;return R::STATE::EXACT;
}
template<unsigned N>constexpr R::STATE integer(const Q<N>& x,OP op,Q<N>& out) noexcept {
 if(op!=OP::FLOOR&&op!=OP::CEILING)return R::STATE::UNDEFINED;
 DIVISION<N> d{};auto s=division(x,d);if(s!=R::STATE::EXACT)return s;
 if(!R::zero(d.remainder)&&((op==OP::FLOOR&&x.negative)||(op==OP::CEILING&&!x.negative)))
  if(!R::add(d.quotient,R::one<N>(),d.quotient))return R::STATE::HOLD;
 Q<N> q{};q.numerator=d.quotient;q.negative=x.negative&&!R::zero(q.numerator);
 out=q;return R::STATE::EXACT;
}
template<unsigned N>constexpr R::STATE compare(const Q<N>& a,const Q<N>& b,REL& out) noexcept {
 if(!R::accounting(a)||!R::accounting(b))return R::STATE::UNDEFINED;
 Q<N> d{};auto s=R::difference(a,b,d);if(s!=R::STATE::EXACT)return s;
 out=R::zero(d.numerator)?REL::EQUAL:d.negative?REL::LESS:REL::GREATER;
 return R::STATE::EXACT;
}
// Positive bases only. Exponent sign is sufficient to establish order;
// no materialized powers, no overflow from multiplying exponent magnitudes.
template<unsigned N>constexpr R::STATE orient(const Q<N>& a,const Q<N>& b,int sign,REL& out) noexcept {
 if(!R::accounting(a)||!R::accounting(b)||a.negative||b.negative||
 R::zero(a.numerator)||R::zero(b.numerator)||sign < -1||sign>1)return R::STATE::UNDEFINED;
 if(!sign){out=REL::EQUAL;return R::STATE::EXACT;}
 REL r{};auto s=compare(a,b,r);if(s!=R::STATE::EXACT)return s;
 if(sign<0)r=r==REL::LESS?REL::GREATER:r==REL::GREATER?REL::LESS:r;
 out=r;return R::STATE::EXACT;
}
constexpr bool regression() noexcept {
 bool ok=true;
 Q<2> a{},b{},f{},c{},m{};
 ok=ok&&R::make(false,27,10,a)==R::STATE::EXACT;
 ok=ok&&R::make(false,31,10,b)==R::STATE::EXACT;
 ok=ok&&integer(a,OP::CEILING,c)==R::STATE::EXACT;
 ok=ok&&integer(b,OP::FLOOR,f)==R::STATE::EXACT;
 REL r=REL::NULL_STATE;
 ok=ok&&compare(c,f,r)==R::STATE::EXACT&&r==REL::EQUAL&&c.numerator.limb[0]==3;
 ok=ok&&integer(R::negate(a),flip(OP::CEILING),m)==R::STATE::EXACT;
 ok=ok&&compare(R::negate(m),c,r)==R::STATE::EXACT&&r==REL::EQUAL;
 ok=ok&&orient(a,b,-1,r)==R::STATE::EXACT&&r==REL::GREATER;
 ok=ok&&orient(a,b,0,r)==R::STATE::EXACT&&r==REL::EQUAL;
 ok=ok&&orient(a,b,1,r)==R::STATE::EXACT&&r==REL::LESS;
 Q<2> zero{};ok=ok&&orient(zero,b,-1,r)==R::STATE::UNDEFINED&&r==REL::LESS;
 DIVISION<2> d{};ok=ok&&division(a,d)==R::STATE::EXACT&&d.quotient.limb[0]==2&&d.remainder.limb[0]==7;
 return ok;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
