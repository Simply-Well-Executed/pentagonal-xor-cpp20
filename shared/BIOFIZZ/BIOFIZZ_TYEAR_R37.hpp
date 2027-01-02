// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_TYEAR_R36.hpp"
#include "../BIOMIZZ_JEWELS_LONGAS_TINGZ.hpp"
#include "../GLONASS/GLONASS_JEWELAJEWLA.hpp"
#include "../../labs/MILLETSTONED/ZED.hpp"
namespace GLONASS::BIOFIZZ::TYEAR_R37 {
namespace T=TYEAR;namespace J=::GLONASS::BIOMIZZ_JEWELS_LONGAS_TINGZ;
namespace R=J::R;namespace B=J::B;namespace G=::GLONASS::QUARTZE::JEWELAJEWLA;
using T::I;using T::U;using T::Ratio;using T::Status;using T::Op;
inline constexpr unsigned terms=16;
struct Cleared {I coefficient[terms]{};unsigned count{};U scale{};};
// Coefficients in ascending degree order. Positive LCM is a reversible witness.
constexpr Status clear(const Ratio* a,unsigned n,Cleared& out) noexcept {
 if(!a||!n||n>terms)return Status::REJECTED;
 Ratio v[terms]{};Cleared c{};c.count=n;c.scale=1;
 for(unsigned i=0;i<n;++i){
  auto s=T::admit(a[i].n,a[i].d,v[i]);if(s!=Status::PASS)return s;
  I next{};if(!T::mul(static_cast<I>(c.scale/T::gcd(c.scale,v[i].d)),static_cast<I>(v[i].d),next))return Status::HOLD;
  c.scale=static_cast<U>(next);
 }
 for(unsigned i=0;i<n;++i)if(!T::mul(v[i].n,static_cast<I>(c.scale/v[i].d),c.coefficient[i]))return Status::HOLD;
 out=c;return Status::PASS;
}
constexpr Status eval(const Cleared& c,Ratio x,Ratio& out) noexcept {
 if(!c.count||c.count>terms||!c.scale||c.scale>static_cast<U>(T::limit))return Status::REJECTED;
 Ratio v{},y{};auto s=T::admit(x.n,x.d,x);if(s!=Status::PASS)return s;
 for(unsigned i=c.count;i>0;--i){
  Ratio k{};s=T::admit(c.coefficient[i-1],1,k);if(s!=Status::PASS)return s;
  s=T::arithmetic(Op::MUL,v,x,y);if(s!=Status::PASS)return s;
  s=T::arithmetic(Op::ADD,y,k,v);if(s!=Status::PASS)return s;
 }
 return T::arithmetic(Op::DIV,v,{static_cast<I>(c.scale),1},out);
}
enum class Route:unsigned { FAST_EXACT,WIDE_EXACT };
template<unsigned N> constexpr Status narrow(const R::RATIONAL<N>& x,Ratio& out) noexcept {
 static_assert(N>=1&&N<=64);
 if(!R::accounting(x))return Status::REJECTED;
 R::RATIONAL<N> a=x;auto s=R::normalize(a);if(s!=R::STATE::EXACT)return Status::HOLD;
 R::RATIONAL<2> q{};if(R::resize(a,q)!=R::STATE::EXACT)return Status::HOLD;
 const U n=U(q.numerator.limb[0])|(U(q.numerator.limb[1])<<32);
 const U d=U(q.denominator.limb[0])|(U(q.denominator.limb[1])<<32);
 if(n>static_cast<U>(T::limit)||d>static_cast<U>(T::limit))return Status::HOLD;
 return T::admit(q.negative?-static_cast<I>(n):static_cast<I>(n),d,out);
}
// Exact fast path; retain existing arbitrary-width bounded rational arithmetic on HOLD.
// Widen before operations and narrow only the normalized result.
template<unsigned N> constexpr Status eval(Op op,const R::RATIONAL<N>& a,const R::RATIONAL<N>& b,
 R::RATIONAL<N>& out,Route& route) noexcept {
 static_assert(N>=1&&N<=64);
 if(!R::accounting(a)||!R::accounting(b)||(op!=Op::ADD&&op!=Op::SUB&&op!=Op::MUL&&op!=Op::DIV))return Status::REJECTED;
 if(op==Op::DIV&&R::zero(b.numerator))return Status::REJECTED;
 Ratio x{},y{},z{};R::RATIONAL<N> result{};
 if(narrow(a,x)==Status::PASS&&narrow(b,y)==Status::PASS&&T::arithmetic(op,x,y,z)==Status::PASS&&
 R::make(z.n<0,T::mag(z.n),z.d,result)==R::STATE::EXACT){
  out=result;route=Route::FAST_EXACT;return Status::PASS;
 }
 R::RATIONAL<2*N+1> u{},v{},w{};
 if(R::resize(a,u)!=R::STATE::EXACT||R::resize(b,v)!=R::STATE::EXACT)return Status::HOLD;
 auto s=op==Op::ADD?R::sum(u,v,w):op==Op::SUB?R::difference(u,v,w):op==Op::MUL?R::product(u,v,w):R::quotient(u,v,w);
 if(s!=R::STATE::EXACT)return s==R::STATE::UNDEFINED?Status::REJECTED:Status::HOLD;
 if(R::resize(w,result)!=R::STATE::EXACT)return Status::HOLD;
 out=result;route=Route::WIDE_EXACT;return Status::PASS;
}
// Same custody, unit, ordering and budget guard as the historical JEWEL/LONGA append.
template<unsigned N> constexpr R::STATE append(const J::LONGA<N>& a,const J::JEWEL<N>& j,const J::TINGZ& t,
 J::LONGA<N>& out,J::TINGZ& clock,J::RECEIPT<N>& evidence,Route& route) noexcept {
 if(!a.unit||a.unit!=j.unit||!j.record||!j.source||j.record<=a.last_record||
 !R::accounting(a.value)||!R::accounting(j.value)||a.count==~U(0))return R::STATE::UNDEFINED;
 J::LONGA<N> v=a;J::TINGZ next=t;Route chosen{};
 auto s=eval(Op::ADD,a.value,j.value,v.value,chosen);
 if(s!=Status::PASS)return s==Status::REJECTED?R::STATE::UNDEFINED:R::STATE::HOLD;
 auto cost=B::charge(t.budget,t.time,B::EVENT::CALCULATION,next.budget,next.time);
 if(cost!=B::STATUS::EXACT)return cost==B::STATUS::UNDEFINED?R::STATE::UNDEFINED:R::STATE::HOLD;
 v.last_record=j.record;++v.count;J::RECEIPT<N> r{j,a,v};
 out=v;clock=next;evidence=r;route=chosen;return R::STATE::EXACT;
}
struct Coordinates {Ratio axis[3]{};};
constexpr Status admit(G::POINT p,Coordinates& out) noexcept {
 if(!G::VALID(p))return Status::REJECTED;
 Coordinates c{};const U v[]={p.x,p.y,p.z};
 for(unsigned i=0;i<3;++i){auto s=T::admit_unsigned(v[i],c.axis[i]);if(s!=Status::PASS)return s;}
 out=c;return Status::PASS;
}
constexpr Status zed_displacement(milletstoned::Point origin,milletstoned::Point target,milletstoned::Point& out) noexcept {
 if(!milletstoned::valid(origin)||!milletstoned::valid(target))return Status::REJECTED;
 Ratio x{},y{};auto s=T::arithmetic(Op::SUB,{target.x,1},{origin.x,1},x);if(s!=Status::PASS)return s;
 s=T::arithmetic(Op::SUB,{target.y,1},{origin.y,1},y);if(s!=Status::PASS)return s;
 out={x.n,y.n};return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
