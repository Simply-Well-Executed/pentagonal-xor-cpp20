// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::LAW_POWER {
using U=unsigned long long;
inline constexpr bool RELEASE_HOLD=true;
enum class STATUS { EXACT, HOLD, REJECTED };
enum class GROUP { RIGHT, LEFT };
struct TRIGGER { U base, middle, top; GROUP grouping; };
struct LN_FORM { U base, coefficient; };
// Positive integer bases and nonnegative exponents only; 0^0 excluded.
// Symbolic source remains authoritative when materialization exceeds U64.
constexpr STATUS power(U base,U exp,U& out) noexcept {
 if(!base)return STATUS::REJECTED;
 U r=1;
 while(exp){
  if(exp&1){if(r>~U(0)/base)return STATUS::HOLD;r*=base;}
  exp>>=1;
  if(exp){if(base>~U(0)/base)return STATUS::HOLD;base*=base;}
 }
 out=r;return STATUS::EXACT;
}
constexpr STATUS logarithm(TRIGGER t,LN_FORM& out) noexcept {
 if(!t.base||(t.grouping!=GROUP::RIGHT&&t.grouping!=GROUP::LEFT))return STATUS::REJECTED;
 U k=0;
 if(t.grouping==GROUP::RIGHT){
  if(!t.middle && !t.top)return STATUS::REJECTED;
  if(t.middle){auto s=power(t.middle,t.top,k);if(s!=STATUS::EXACT)return s;}
 }else{
  if(t.middle&&t.top>~U(0)/t.middle)return STATUS::HOLD;
  k=t.middle*t.top;
 }
 out={t.base,k};return STATUS::EXACT;
}
constexpr STATUS evaluate(TRIGGER t,U& out) noexcept {
 LN_FORM f{};auto s=logarithm(t,f);if(s!=STATUS::EXACT)return s;
 return power(f.base,f.coefficient,out);
}
constexpr bool regression() noexcept {
 U n=0;LN_FORM f{};
 if(evaluate({3,3,3,GROUP::RIGHT},n)!=STATUS::EXACT||n!=7625597484987ULL)return false;
 if(evaluate({3,3,3,GROUP::LEFT},n)!=STATUS::EXACT||n!=19683)return false;
 if(logarithm({3,3,3,GROUP::RIGHT},f)!=STATUS::EXACT||f.base!=3||f.coefficient!=27)return false;
 if(evaluate({2,64,1,GROUP::RIGHT},n)!=STATUS::HOLD||n!=19683)return false;
 if(evaluate({3,0,0,GROUP::RIGHT},n)!=STATUS::REJECTED)return false;
 return true;
}
static_assert(regression());
}
