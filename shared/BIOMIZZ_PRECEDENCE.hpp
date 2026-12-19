// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOMIZZ_PARITY.hpp"
namespace GLONASS::BIOMIZZ_PRECEDENCE {
namespace R=::SWE::economics::INFINITI_RATIONAL;
template<unsigned N>using Q=R::RATIONAL<N>;
enum class OP { ADD,SUB,MUL,DIV,POWER };
enum class MODE { BODMAS,PEMDAS };
enum class STATUS { EXACT,HOLD,UNDEFINED };
constexpr unsigned rank(OP op,MODE mode) noexcept {
 if(mode!=MODE::BODMAS&&mode!=MODE::PEMDAS)return 0;
 switch(op){case OP::ADD:case OP::SUB:return 1;
 case OP::MUL:case OP::DIV:return 2;
 case OP::POWER:return 3;}return 0;
}
// Binary infix operators only. Parentheses supplied as explicit group depth.
// Equal precedence is left associative except POWER, which is right
// associative by this model's contract (not C++ ^, which means XOR).
struct TING {OP op;unsigned depth;};
constexpr bool before(TING a,TING b,MODE mode) noexcept {
 if(!rank(a.op,mode)||!rank(b.op,mode))return false;
 if(a.depth!=b.depth)return a.depth>b.depth;
 auto x=rank(a.op,mode),y=rank(b.op,mode);
 return x>y||(x==y&&a.op!=OP::POWER);
}
template<unsigned N>struct DIVISION {Q<N> exact{};R::NAT<N> quotient{},remainder{},divisor{};bool negative{};};
// Quotient and remainder are magnitudes of the normalized rational result.
// The sign is separate; no truncation of the exact result.
template<unsigned N>constexpr STATUS divide(const Q<N>& a,const Q<N>& b,DIVISION<N>& out) noexcept {
 if(!R::accounting(a)||!R::accounting(b)||R::zero(b.numerator))return STATUS::UNDEFINED;
 DIVISION<N> d{};
 if(R::quotient(a,b,d.exact)!=R::STATE::EXACT)return STATUS::HOLD;
 if(!R::divmod(d.exact.numerator,d.exact.denominator,d.quotient,d.remainder))return STATUS::HOLD;
 d.divisor=d.exact.denominator;d.negative=d.exact.negative;out=d;return STATUS::EXACT;
}
template<unsigned N>constexpr STATUS binary(OP op,const Q<N>& a,const Q<N>& b,Q<N>& out) noexcept {
 if(!R::accounting(a)||!R::accounting(b))return STATUS::UNDEFINED;
 Q<N> v{};R::STATE s=R::STATE::UNDEFINED;
 switch(op){
 case OP::ADD:s=R::sum(a,b,v);break;
 case OP::SUB:s=R::difference(a,b,v);break;
 case OP::MUL:s=R::product(a,b,v);break;
 case OP::DIV:{DIVISION<N> d{};auto st=divide(a,b,d);if(st!=STATUS::EXACT)return st;v=d.exact;s=R::STATE::EXACT;break;}
 case OP::POWER:{
  // Integer exponents only; explicit reciprocal for negative exponents.
  auto e=b;if(R::normalize(e)!=R::STATE::EXACT)return STATUS::HOLD;
  if(R::cmp(e.denominator,R::one<N>())!=0)return STATUS::UNDEFINED;
  if(R::zero(a.numerator)&&(e.negative||R::zero(e.numerator)))return STATUS::UNDEFINED;
  Q<N> base=a,one{};
  if(R::make(false,1,1,one)!=R::STATE::EXACT)return STATUS::HOLD;
  if(e.negative&&R::quotient(one,base,base)!=R::STATE::EXACT)return STATUS::HOLD;
  v=one;auto bits=e.numerator;
  while(!R::zero(bits)){
   if((bits.limb[0]&1U)&&R::product(v,base,v)!=R::STATE::EXACT)return STATUS::HOLD;
   bits=R::shr(bits);
   if(!R::zero(bits)&&R::product(base,base,base)!=R::STATE::EXACT)return STATUS::HOLD;
  }s=R::STATE::EXACT;break;}
 }
 if(s!=R::STATE::EXACT)return s==R::STATE::UNDEFINED?STATUS::UNDEFINED:STATUS::HOLD;
 out=v;return STATUS::EXACT;
}
// Input is an already tokenized binary expression: operands and operators
// alternate, and group depths encode caller-validated parentheses.
// No text parser, unary operator inference, or hidden rounding.
template<unsigned N,unsigned C>constexpr STATUS evaluate(const Q<N>(&values)[C],const TING* ops,unsigned count,MODE mode,Q<N>& out) noexcept {
 static_assert(C>0&&C<=4096);
 if(count!=C-1||(!ops&&count)|| (mode!=MODE::BODMAS&&mode!=MODE::PEMDAS))return STATUS::UNDEFINED;
 Q<N> v[C]{};TING stack[C]{};unsigned nv=0,nt=0;
 for(unsigned i=0;i<C;++i){
  if(!R::accounting(values[i]))return STATUS::UNDEFINED;
  v[nv++]=values[i];
  if(i<count){if(!rank(ops[i].op,mode))return STATUS::UNDEFINED;}
  while(nt&&(i==count||before(stack[nt-1],ops[i],mode))){
   Q<N> result{};auto s=binary(stack[--nt].op,v[nv-2],v[nv-1],result);
   if(s!=STATUS::EXACT)return s;v[nv-2]=result;--nv;
  }
  if(i<count)stack[nt++]=ops[i];
 }
 if(nv!=1)return STATUS::UNDEFINED;out=v[0];return STATUS::EXACT;
}
constexpr bool regression() noexcept {
 bool ok=true;Q<2> v[3]{},a{},b{};
 ok=ok&&R::make(false,24,1,v[0])==R::STATE::EXACT;
 ok=ok&&R::make(false,6,1,v[1])==R::STATE::EXACT;
 ok=ok&&R::make(false,2,1,v[2])==R::STATE::EXACT;
 TING t[]={{OP::DIV,0},{OP::MUL,0}};
 ok=ok&&evaluate(v,t,2,MODE::BODMAS,a)==STATUS::EXACT&&a.numerator.limb[0]==8;
 ok=ok&&evaluate(v,t,2,MODE::PEMDAS,b)==STATUS::EXACT&&R::cmp(a.numerator,b.numerator)==0;
 t[1].depth=1;
 ok=ok&&evaluate(v,t,2,MODE::BODMAS,a)==STATUS::EXACT&&a.numerator.limb[0]==2&&a.denominator.limb[0]==1;
 DIVISION<2> d{};ok=ok&&divide(v[1],v[0],d)==STATUS::EXACT&&d.remainder.limb[0]==1&&d.divisor.limb[0]==4;
 Q<2> p[3]{};
 ok=ok&&R::make(false,2,1,p[0])==R::STATE::EXACT&&R::make(false,3,1,p[1])==R::STATE::EXACT&&R::make(false,2,1,p[2])==R::STATE::EXACT;
 TING powers[]={{OP::POWER,0},{OP::POWER,0}};
 ok=ok&&evaluate(p,powers,2,MODE::PEMDAS,a)==STATUS::EXACT&&a.numerator.limb[0]==512;
 powers[0].depth=1;
 ok=ok&&evaluate(p,powers,2,MODE::BODMAS,a)==STATUS::EXACT&&a.numerator.limb[0]==64;
 return ok;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
