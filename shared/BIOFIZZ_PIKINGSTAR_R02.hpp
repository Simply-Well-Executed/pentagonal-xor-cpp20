// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_PIKINGSTAR_R01.hpp"
namespace GLONASS::BIOFIZZ::PIKINGSTAR_R02 {
namespace P=PIKINGSTAR_R01;namespace A=P::A;namespace D=P::D;namespace T=D::T;
namespace R=D::R;namespace J=D::J;namespace B=D::B;namespace V=D::V;namespace W=P::T;
using T::U;using T::I;using T::Ratio;using T::Op;using T::Status;
template<unsigned N> constexpr bool same(const J::Q<N>& a,const J::Q<N>& b) noexcept {
 return a.kind==b.kind&&a.negative==b.negative&&R::cmp(a.numerator,b.numerator)==0&&R::cmp(a.denominator,b.denominator)==0;
}
template<unsigned N> constexpr bool valid(const J::JEWEL<N>& j) noexcept {
 return j.record&&j.source&&j.unit&&R::accounting(j.value);
}
constexpr Status status(R::STATE s) noexcept {
 return s==R::STATE::EXACT?Status::PASS:s==R::STATE::UNDEFINED?Status::REJECTED:Status::HOLD;
}
constexpr Status decide(Status a,Status b,bool equal) noexcept {
 return a==Status::PASS&&b==Status::PASS&&equal?Status::PASS:
 a==Status::REJECTED&&b==Status::REJECTED?Status::REJECTED:Status::HOLD;
}
enum class Action:unsigned { SUM, APPEND, FUSED };
template<unsigned N> struct Evidence {
 D::Context context{};Action action{};J::JEWEL<N> lhs{},rhs{},weight{};
 J::LONGA<N> before{},after{};J::TINGZ clock_before{},clock_after{};
 U dimensionless_unit{};J::Q<N> candidate{},reference{};
 Status execution=Status::HOLD,oracle=Status::HOLD,decision=Status::HOLD;
 D::Receipt route{};bool published{};
};
// Each invocation returns a witness even on failure. Caller owns retention.
// Never mint JEWEL identity from a value. Unit IDs are caller-declared.
template<unsigned N> constexpr Status jewel_sum(D::Context c,const J::JEWEL<N>& a,const J::JEWEL<N>& b,
 J::Q<N>& out,Evidence<N>& evidence) noexcept {
 static_assert(N>=1&&N<=64);
 Evidence<N> e{};e.context=c;e.action=Action::SUM;e.lhs=a;e.rhs=b;
 if(!D::valid(c)||c.kind!=D::Kind::JEWLA||c.source!=a.source||c.ticket!=a.record||
 !valid(a)||!valid(b)||a.unit!=b.unit){
  e.execution=e.oracle=e.decision=Status::REJECTED;evidence=e;return e.decision;
 }
 e.execution=D::jewel_sum(c,a,b,e.candidate,e.route);
 e.oracle=status(J::add(a.value,b.value,e.reference));
 e.decision=decide(e.execution,e.oracle,same(e.candidate,e.reference));
 e.published=e.decision==Status::PASS;
 if(e.published)out=e.candidate;
 evidence=e;return e.decision;
}
constexpr bool same(const J::TINGZ& a,const J::TINGZ& b) noexcept {
 const auto x=a.budget,y=b.budget;const auto u=a.time,v=b.time;
 return x.unit==y.unit&&x.allocation==y.allocation&&x.expenditure==y.expenditure&&
 x.reservation==y.reservation&&x.available==y.available&&u.calculation==v.calculation&&
 u.tabulation==v.tabulation&&u.serialization==v.serialization&&u.femtoseconds==v.femtoseconds;
}
template<unsigned N> constexpr bool same(const J::LONGA<N>& a,const J::LONGA<N>& b) noexcept {
 return a.unit==b.unit&&a.last_record==b.last_record&&a.count==b.count&&same(a.value,b.value);
}
template<unsigned N> constexpr Status append(D::Context c,const J::LONGA<N>& a,const J::JEWEL<N>& j,
 const J::TINGZ& clock,J::LONGA<N>& out,J::TINGZ& next,Evidence<N>& evidence) noexcept {
 static_assert(N>=1&&N<=64);
 Evidence<N> e{};e.context=c;e.action=Action::APPEND;e.lhs=j;e.before=a;e.clock_before=clock;
 if(!D::valid(c)||c.kind!=D::Kind::LONGA||c.source!=j.source||c.ticket!=j.record){
  e.execution=e.oracle=e.decision=Status::REJECTED;evidence=e;return e.decision;
 }
 J::LONGA<N> actual{},reference{};J::TINGZ at{},rt{};J::RECEIPT<N> ar{},rr{};
 e.execution=status(D::append(c,a,j,clock,actual,at,ar,e.route));
 e.oracle=status(J::append(a,j,clock,reference,rt,rr));
 e.candidate=actual.value;e.reference=reference.value;
 e.after=actual;e.clock_after=at;
 e.decision=decide(e.execution,e.oracle,same(actual,reference)&&same(at,rt));
 e.published=e.decision==Status::PASS;
 if(e.published){out=actual;next=at;}
 evidence=e;return e.decision;
}
// Fused acc + term*weight. Explicit dimensionless unit declaration is a
// semantic contract, not a physical unit registry. Never narrow the term
// before the wide addition. The CROWN MUL tag identifies the fused entry
// by its distinct QUICKDRAW kind; it is not an ordinary binary MUL dispatch.
template<unsigned N> constexpr Status fused(D::Context c,const J::JEWEL<N>& acc,const J::JEWEL<N>& term,
 const J::JEWEL<N>& weight,U dimensionless,J::Q<N>& out,Evidence<N>& evidence) noexcept {
 static_assert(N>=1&&N<=64);
 Evidence<N> e{};e.context=c;e.action=Action::FUSED;e.lhs=acc;e.rhs=term;e.weight=weight;e.dimensionless_unit=dimensionless;
 if(!D::valid(c)||c.kind!=D::Kind::QUICKDRAW||c.source!=acc.source||c.ticket!=acc.record||
 !valid(acc)||!valid(term)||!valid(weight)||!dimensionless||acc.unit!=term.unit||weight.unit!=dimensionless){
  e.execution=e.oracle=e.decision=Status::REJECTED;evidence=e;return e.decision;
 }
 Ratio a{},b{},w{},p{},v{};
 if(c.policy==D::Policy::AUTO&&D::A::narrow(acc.value,a)==Status::PASS&&
 D::A::narrow(term.value,b)==Status::PASS&&D::A::narrow(weight.value,w)==Status::PASS&&
 T::arithmetic(Op::MUL,b,w,p)==Status::PASS&&T::arithmetic(Op::ADD,a,p,v)==Status::PASS&&
 R::make(v.n<0,T::mag(v.n),v.d,e.candidate)==R::STATE::EXACT){
  e.execution=Status::PASS;e.route={c,D::Route::DAGGER,{},0};
 }else{
  const auto why=c.policy==D::Policy::INDUCE_JIE?D::Reason::INDUCED:D::Reason::INTERMEDIATE;
  e.execution=D::jie(c,Op::MUL,why);
  if(e.execution==Status::PASS){
   J::Q<3*N+1> x{},y{},z{},product{},sum{};
   if(R::resize(acc.value,x)!=R::STATE::EXACT||R::resize(term.value,y)!=R::STATE::EXACT||
      R::resize(weight.value,z)!=R::STATE::EXACT)e.execution=Status::HOLD;
   else {
    auto s=R::product(y,z,product);
    if(s==R::STATE::EXACT)s=R::sum(product,x,sum);
    if(s==R::STATE::EXACT)s=R::resize(sum,e.candidate);
    e.execution=status(s);
   }
   if(e.execution==Status::PASS)e.route={c,D::Route::JIE_WIDE,why,D::wide_label};
  }
 }
 e.oracle=status(J::multiply_add(acc.value,term.value,weight.value,e.reference));
 e.decision=decide(e.execution,e.oracle,same(e.candidate,e.reference));
 e.published=e.decision==Status::PASS;
 if(e.published)out=e.candidate;
 evidence=e;return e.decision;
}
struct ZedEvidence {D::Context context{};milletstoned::Point origin{},target{},candidate{},reference{};
 D::Receipt route[2]{};Status execution=Status::HOLD,oracle=Status::HOLD,decision=Status::HOLD;};
constexpr Status zed(D::Context c,milletstoned::Point origin,milletstoned::Point target,
 milletstoned::Point& out,ZedEvidence& evidence) noexcept {
 ZedEvidence e{};e.context=c;e.origin=origin;e.target=target;
 if(!D::valid(c)||c.kind!=D::Kind::ZED||!milletstoned::valid(origin)||!milletstoned::valid(target)){
  e.execution=e.oracle=e.decision=Status::REJECTED;evidence=e;return e.decision;
 }
 e.execution=D::zed(c,origin,target,e.candidate,e.route);
 e.oracle=milletstoned::displacement(origin,target,e.reference)?Status::PASS:Status::REJECTED;
 e.decision=decide(e.execution,e.oracle,e.candidate.x==e.reference.x&&e.candidate.y==e.reference.y);
 if(e.decision==Status::PASS)out=e.candidate;
 evidence=e;return e.decision;
}
struct VectorEvidence {D::Context context{};V::Operand a{},b{};Ratio dot{},reference_dot{};
 W::Cross cross{};Ratio reference_cross[3]{};Status execution=Status::HOLD,oracle=Status::HOLD,decision=Status::HOLD;};
constexpr Status vector(D::Context c,const V::Operand& a,const V::Operand& b,
 Ratio& dot,W::Cross& cross,VectorEvidence& evidence) noexcept {
 VectorEvidence e{};e.context=c;e.a=a;e.b=b;
 if(!D::valid(c)||c.kind!=D::Kind::VECTORLONGA||c.source!=a.source||!W::span(c,9)||
 !V::valid(a)||!V::valid(b)||a.frame!=b.frame||a.unit!=b.unit){
  e.execution=e.oracle=e.decision=Status::REJECTED;evidence=e;return e.decision;
 }
 e.execution=D::dot(c,a,b,e.dot);
 if(e.execution==Status::PASS)e.execution=W::cross(c,a,b,e.cross);
 // Independent bounded expression from original Cartesian inputs.
 // V::valid bounds each coordinate and denominator by 1e6.
 const U d=a.value.d*b.value.d;I sum=0;
 for(unsigned i=0;i<3;++i)sum+=a.value.n.x[i]*b.value.n.x[i];
 e.oracle=T::admit(sum,d,e.reference_dot);
 for(unsigned i=0;i<3&&e.oracle==Status::PASS;++i){
  const unsigned j=(i+1)%3,k=(i+2)%3;
  e.oracle=T::admit(a.value.n.x[j]*b.value.n.x[k]-a.value.n.x[k]*b.value.n.x[j],d,e.reference_cross[i]);
 }
 bool equal=A::same(e.dot,e.reference_dot);
 for(unsigned i=0;i<3;++i)equal=equal&&A::same(e.cross.axis[i],e.reference_cross[i]);
 e.decision=decide(e.execution,e.oracle,equal);
 if(e.decision==Status::PASS){dot=e.dot;cross=e.cross;}
 evidence=e;return e.decision;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
