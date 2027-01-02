// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_TYEAR_R37.hpp"
#include "BIOFIZZ_CROWN_R03.hpp"
#include "../VECTORLONGA_R11.hpp"
namespace GLONASS::BIOFIZZ::TYEAR_R39 {
namespace A=TYEAR_R37;namespace T=TYEAR;namespace R=A::R;namespace J=A::J;
namespace B=A::B;namespace G=A::G;namespace C=CROWN_R03;namespace V=::SWE::VECTORLONGA_R11;
using T::I;using T::U;using T::Ratio;using T::Op;using T::Status;
enum class Kind:unsigned { SCALAR=1, JEWLA,LONGA,ZED,VECTORLONGA,POINT,INTEGRAL,QUICKDRAW };
enum class Route:unsigned { DAGGER=1, JIE_WIDE };
enum class Reason:unsigned { WIDTH=1, INTERMEDIATE, DESTINATION, INDUCED };
enum class Policy:unsigned { AUTO=0, INDUCE_JIE };
struct Context {U source{},generation{},ticket{};Kind kind=Kind::SCALAR;Policy policy=Policy::AUTO;};
struct Receipt {Context context{};Route route{};Reason reason{};unsigned label{};};
inline constexpr unsigned wide_label=0x03901,version=1;
constexpr bool valid(Context c) noexcept {
 return c.source&&c.generation&&c.ticket&&static_cast<unsigned>(c.kind)>=1&&
 static_cast<unsigned>(c.kind)<=8&&static_cast<unsigned>(c.policy)<=1;
}
constexpr bool operation(Op op) noexcept {return op==Op::ADD||op==Op::SUB||op==Op::MUL||op==Op::DIV;}
constexpr bool reason_valid(Reason r) noexcept {return static_cast<unsigned>(r)>=1&&static_cast<unsigned>(r)<=4;}
// New local tag format only: LE64 source, generation, ticket, packed route word.
// Label is a local dispatch selector, not an MPLS wire label or GRE packet.
// Original typed operands remain caller-owned, alive and immutable for this call.
constexpr C::BASE tag(Context c,Op op,Reason why) noexcept {
 C::BASE b{};C::store(b.byte,8,c.source);C::store(b.byte+8,8,c.generation);
 C::store(b.byte+16,8,c.ticket);
 const U word=U(wide_label)|(U(version)<<20)|(U(static_cast<unsigned>(c.kind))<<24)|
 (U(static_cast<unsigned>(op))<<32)|(U(static_cast<unsigned>(why))<<40)|
 (U(static_cast<unsigned>(c.policy))<<48);
 C::store(b.byte+24,8,word);return b;
}
constexpr Status seal(Context c,Op op,Reason why,C::FRAME& out) noexcept {
 if(!valid(c)||!operation(op)||!reason_valid(why))return Status::REJECTED;
 out=C::encode(tag(c,op,why));return Status::PASS;
}
constexpr Status open(Context expected,Op op,Reason why,const C::FRAME& frame,U present) noexcept {
 if(!valid(expected)||!operation(op)||!reason_valid(why))return Status::REJECTED;
 C::BASE decoded{};const auto s=C::recover(frame,present,decoded);
 if(s==C::RESULT::HOLD)return Status::HOLD;
 if(s==C::RESULT::REJECTED||!C::same(decoded,tag(expected,op,why)))return Status::REJECTED;
 return Status::PASS;
}
// No C++ throw/unwind, queue, heap or payload copy for routing.
// CROWN protects exception metadata only. No authentication or data recovery claim.
constexpr Status jie(Context c,Op op,Reason why) noexcept {
 C::FRAME f{};const auto s=seal(c,op,why,f);
 return s==Status::PASS?open(c,op,why,f,31):s;
}
template<unsigned N> constexpr Status wide(Op op,const R::RATIONAL<N>& a,const R::RATIONAL<N>& b,
 R::RATIONAL<N>& out) noexcept {
 static_assert(N>=1&&N<=64);
 R::RATIONAL<2*N+1> x{},y{},z{};R::RATIONAL<N> v{};
 if(R::resize(a,x)!=R::STATE::EXACT||R::resize(b,y)!=R::STATE::EXACT)return Status::HOLD;
 const auto s=op==Op::ADD?R::sum(x,y,z):op==Op::SUB?R::difference(x,y,z):
 op==Op::MUL?R::product(x,y,z):R::quotient(x,y,z);
 if(s!=R::STATE::EXACT)return s==R::STATE::UNDEFINED?Status::REJECTED:Status::HOLD;
 if(R::resize(z,v)!=R::STATE::EXACT)return Status::HOLD;
 out=v;return Status::PASS;
}
// Route selection before any wide arithmetic. Direct hit does not construct
// a CROWN frame. Punt once to the exact wide kernel, no replay of fast eval.
template<unsigned N> constexpr Status eval(Context c,Op op,const R::RATIONAL<N>& a,
 const R::RATIONAL<N>& b,R::RATIONAL<N>& out,Receipt& receipt) noexcept {
 static_assert(N>=1&&N<=64);
 if(!valid(c)||!operation(op)||!R::accounting(a)||!R::accounting(b)||
 (op==Op::DIV&&R::zero(b.numerator)))return Status::REJECTED;
 Reason why=Reason::INDUCED;
 if(c.policy==Policy::AUTO){
  Ratio x{},y{},z{};why=Reason::WIDTH;
  if(A::narrow(a,x)==Status::PASS&&A::narrow(b,y)==Status::PASS){
   const auto s=T::arithmetic(op,x,y,z);
   if(s==Status::REJECTED)return s;
   why=Reason::INTERMEDIATE;
   if(s==Status::PASS){
    R::RATIONAL<N> result{};why=Reason::DESTINATION;
    if(R::make(z.n<0,T::mag(z.n),z.d,result)==R::STATE::EXACT){
     out=result;receipt={c,Route::DAGGER,{},0};return Status::PASS;
    }
   }
  }
 }
 auto s=jie(c,op,why);if(s!=Status::PASS)return s;
 R::RATIONAL<N> result{};s=wide(op,a,b,result);if(s!=Status::PASS)return s;
 out=result;receipt={c,Route::JIE_WIDE,why,wide_label};return Status::PASS;
}
// Direct scalar admission avoids a multi-limb conversion on a known fast hit.
constexpr Status eval(Context c,Op op,Ratio a,Ratio b,Ratio& out,Receipt& receipt) noexcept {
 if(!valid(c)||!operation(op)||!a.d||!b.d||(op==Op::DIV&&!b.n))return Status::REJECTED;
 if(c.policy==Policy::AUTO){
  Ratio x{},y{},z{};
  if(T::admit(a.n,a.d,x)==Status::PASS&&T::admit(b.n,b.d,y)==Status::PASS&&
     T::arithmetic(op,x,y,z)==Status::PASS){
   out=z;receipt={c,Route::DAGGER,{},0};return Status::PASS;
  }
 }
 const Reason why=c.policy==Policy::INDUCE_JIE?Reason::INDUCED:Reason::INTERMEDIATE;
 auto s=jie(c,op,why);if(s!=Status::PASS)return s;
 R::RATIONAL<2> x{},y{},z{};
 if(R::make(a.n<0,T::mag(a.n),a.d,x)!=R::STATE::EXACT||
 R::make(b.n<0,T::mag(b.n),b.d,y)!=R::STATE::EXACT)return Status::HOLD;
 s=wide(op,x,y,z);if(s!=Status::PASS)return s;
 Ratio v{};s=A::narrow(z,v);if(s!=Status::PASS)return s;
 out=v;receipt={c,Route::JIE_WIDE,why,wide_label};return Status::PASS;
}
template<unsigned N> constexpr R::STATE append(Context c,const J::LONGA<N>& a,const J::JEWEL<N>& j,
 const J::TINGZ& t,J::LONGA<N>& out,J::TINGZ& clock,J::RECEIPT<N>& evidence,Receipt& route) noexcept {
 if(!valid(c)||c.kind!=Kind::LONGA||c.source!=j.source||c.ticket!=j.record||
 !a.unit||a.unit!=j.unit||!j.record||!j.source||j.record<=a.last_record||
 !R::accounting(a.value)||!R::accounting(j.value)||a.count==~U(0))return R::STATE::UNDEFINED;
 J::LONGA<N> v=a;J::TINGZ next=t;Receipt chosen{};
 const auto s=eval(c,Op::ADD,a.value,j.value,v.value,chosen);
 if(s!=Status::PASS)return s==Status::REJECTED?R::STATE::UNDEFINED:R::STATE::HOLD;
 const auto cost=B::charge(t.budget,t.time,B::EVENT::CALCULATION,next.budget,next.time);
 if(cost!=B::STATUS::EXACT)return cost==B::STATUS::UNDEFINED?R::STATE::UNDEFINED:R::STATE::HOLD;
 v.last_record=j.record;++v.count;J::RECEIPT<N> r{j,a,v};
 out=v;clock=next;evidence=r;route=chosen;return R::STATE::EXACT;
}
// Pure JEWLA arithmetic: same unit required; output is a value, not a minted identity.
template<unsigned N> constexpr Status jewel_sum(Context c,const J::JEWEL<N>& a,const J::JEWEL<N>& b,
 J::Q<N>& out,Receipt& receipt) noexcept {
 if(c.kind!=Kind::JEWLA||c.source!=a.source||c.ticket!=a.record||!a.unit||a.unit!=b.unit||
 !a.record||!b.record||!a.source||!b.source)return Status::REJECTED;
 return eval(c,Op::ADD,a.value,b.value,out,receipt);
}
constexpr Status zed(Context c,milletstoned::Point origin,milletstoned::Point target,
 milletstoned::Point& out,Receipt (&receipt)[2]) noexcept {
 if(c.kind!=Kind::ZED||!milletstoned::valid(origin)||!milletstoned::valid(target))return Status::REJECTED;
 Ratio x{},y{};Receipt r[2]{};
 auto s=eval(c,Op::SUB,{target.x,1},{origin.x,1},x,r[0]);if(s!=Status::PASS)return s;
 s=eval(c,Op::SUB,{target.y,1},{origin.y,1},y,r[1]);if(s!=Status::PASS)return s;
 out={x.n,y.n};receipt[0]=r[0];receipt[1]=r[1];return Status::PASS;
}
constexpr Status point_index(Context c,G::POINT p,U& out) noexcept {
 if(c.kind!=Kind::POINT||!G::VALID(p))return Status::REJECTED;
 Ratio z{},y{},s{};Receipt r{};
 auto st=eval(c,Op::MUL,{static_cast<I>(p.z),1},{static_cast<I>(G::SQUARE),1},z,r);if(st!=Status::PASS)return st;
 st=eval(c,Op::MUL,{static_cast<I>(p.y),1},{static_cast<I>(G::EDGE),1},y,r);if(st!=Status::PASS)return st;
 st=eval(c,Op::ADD,z,y,s,r);if(st!=Status::PASS)return st;
 st=eval(c,Op::ADD,s,{static_cast<I>(p.x),1},s,r);if(st!=Status::PASS)return st;
 const U value=static_cast<U>(s.n);U original{};if(s.d!=1||s.n<0||!G::INDEX(p,original)||value!=original)return Status::HOLD;
 out=value;return Status::PASS;
}
// VECTORLONGA dot product. Source/frame/unit are preserved by the caller's
// typed operands; result has squared unit. No inferred lane mapping.
constexpr Status dot(Context c,const V::Operand& a,const V::Operand& b,Ratio& out) noexcept {
 if(c.kind!=Kind::VECTORLONGA||c.source!=a.source||!V::valid(a)||!V::valid(b)||a.frame!=b.frame||a.unit!=b.unit)
  return Status::REJECTED;
 Ratio sum{},term{};Receipt r{};
 for(unsigned i=0;i<3;++i){
  auto s=eval(c,Op::MUL,{a.value.n.x[i],a.value.d},{b.value.n.x[i],b.value.d},term,r);
  if(s!=Status::PASS)return s;
  s=eval(c,Op::ADD,sum,term,sum,r);if(s!=Status::PASS)return s;
 }
 out=sum;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
