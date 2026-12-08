// SPDX-License-Identifier: 0BSD
#pragma once
namespace REFACTOR {
using I=long long;
template<I CX=3,I CY=4> struct E {
 I EX,EY; bool valid;
 static constexpr I X_COEFFICIENT=CX,Y_COEFFICIENT=CY;
};
struct TERM {I coefficient,exponent;};
struct EXPRESSION {TERM X_TERM,Y_TERM;bool valid;};
constexpr bool bounded(I n) noexcept {return n>=-1000000LL&&n<=1000000LL;}
template<I CX,I CY> constexpr EXPRESSION POP(E<CX,CY> e,I m) noexcept {
 if(!e.valid||!bounded(CX)||!bounded(CY)||!bounded(m))
  return {{0,e.EX},{0,e.EY},false};
 return {{CX*(m+2),e.EX},{CY*2,e.EY},true};
}
static_assert(POP(E<>{0,0,true},1).X_TERM.coefficient==9);
static_assert(POP(E<-3,4>{3,-2,true},1).X_TERM.coefficient==-9);
static_assert(!POP(E<>{0,0,true},1000001).valid);
}
