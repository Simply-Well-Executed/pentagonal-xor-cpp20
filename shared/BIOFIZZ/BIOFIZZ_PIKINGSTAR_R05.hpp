// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_PIKINGSTAR_R04.hpp"
#include "../../labs/MILLETSTONED/Q62_ARITHMETIC_R04.hpp"
namespace GLONASS::BIOFIZZ::PIKINGSTAR_R05 {
namespace P=PIKINGSTAR_R04;namespace D=P::D;namespace T=P::T;namespace R=P::R;
namespace J=D::J;namespace W=TYEAR_R40;namespace Q=PIKINGSTAR_R02;
namespace F=::milletstoned::lot15;
using T::I;using T::U;using T::Ratio;using T::Op;using T::Status;
// Reference expands the original operands in a separate capacity, then
// normalizes and narrows once. Shares INFINITI_RATIONAL; not independent PENCE.
template<unsigned N> constexpr Status reference(Op op,const J::Q<N>& a,const J::Q<N>& b,J::Q<N>& out) noexcept {
 static_assert(N>=1&&N<=64);
 if(!D::operation(op)||!R::accounting(a)||!R::accounting(b)||(op==Op::DIV&&R::zero(b.numerator)))return Status::REJECTED;
 J::Q<2*N+2> x{},y{},z{};
 if(R::resize(a,x)!=R::STATE::EXACT||R::resize(b,y)!=R::STATE::EXACT)return Status::HOLD;
 const auto s=op==Op::ADD?R::sum(x,y,z):op==Op::SUB?R::difference(x,y,z):
 op==Op::MUL?R::product(x,y,z):R::quotient(x,y,z);
 if(s!=R::STATE::EXACT)return Q::status(s);
 return Q::status(R::resize(z,out));
}
template<unsigned N> struct Node {
 D::Context context{};T::Node instruction{};J::Q<N> lhs{},rhs{},candidate{},reference_value{};
 D::Receipt route{};Status execution=Status::HOLD,oracle=Status::HOLD,decision=Status::HOLD;
 bool attempted{};
};
template<unsigned N> struct Tape {
 D::Context context{};T::Program program{};J::Q<N> inputs[T::input_capacity]{};
 Node<N> node[T::capacity]{};unsigned supplied{},attempted{},passed{},held{},rejected{},dagger{},jie{};
 Status decision=Status::HOLD;bool topology_admitted{},inputs_admitted{},published{};
};
template<unsigned N> constexpr Status eval(D::Context c,const T::Program& p,const J::Q<N>* input,
 unsigned n,J::Q<N>& out,Tape<N>& evidence) noexcept {
 static_assert(N>=1&&N<=64);
 Tape<N> e{};e.context=c;e.program=p;e.supplied=n;
 if(input&&n<=T::input_capacity)for(unsigned i=0;i<n;++i)e.inputs[i]=input[i];
 if(!W::valid(p)||!W::span(c,p.count)||n!=p.inputs||(n&&!input)){
  e.decision=Status::REJECTED;evidence=e;return e.decision;
 }
 e.topology_admitted=true;
 J::Q<N> in[T::input_capacity]{},v[T::capacity]{};
 for(unsigned i=0;i<n;++i){
  if(!R::accounting(input[i])){e.decision=Status::REJECTED;evidence=e;return e.decision;}
  in[i]=input[i];const auto s=R::normalize(in[i]);
  if(s!=R::STATE::EXACT){e.decision=Q::status(s);evidence=e;return e.decision;}
 }
 e.inputs_admitted=true;
 for(unsigned i=0;i<p.count;++i){
  auto& r=e.node[i];const auto q=p.node[i];r.context=W::stage(c,i);r.instruction=q;r.attempted=true;
  if(q.op==Op::LITERAL){
   r.execution=Q::status(R::make(q.literal.n<0,T::mag(q.literal.n),q.literal.d,r.candidate));
   J::Q<N+2> wide{};
   auto s=R::make(q.literal.n<0,T::mag(q.literal.n),q.literal.d,wide);
   if(s==R::STATE::EXACT)s=R::resize(wide,r.reference_value);
   r.oracle=Q::status(s);
  }else if(q.op==Op::INPUT){
   r.lhs=input[q.a];r.candidate=in[q.a];r.execution=Status::PASS;
   r.oracle=reference(Op::ADD,r.lhs,J::Q<N>{},r.reference_value);
  }else{
   r.lhs=v[q.a];r.rhs=v[q.b];
   r.execution=D::eval(r.context,q.op,r.lhs,r.rhs,r.candidate,r.route);
   r.oracle=reference(q.op,r.lhs,r.rhs,r.reference_value);
   if(r.execution==Status::PASS){
    if(r.route.route==D::Route::DAGGER)++e.dagger;
    else if(r.route.route==D::Route::JIE_WIDE)++e.jie;
   }
  }
  r.decision=Q::decide(r.execution,r.oracle,Q::same(r.candidate,r.reference_value));
  if(D::operation(q.op)&&r.execution==Status::PASS){
   P::A::Entry check{};check.context=r.context;check.execution=r.execution;check.route=r.route;
   if(!P::A::route_ok(check))r.decision=Status::HOLD;
  }
  ++e.attempted;
  if(r.decision!=Status::PASS){
   e.decision=r.decision;if(r.decision==Status::HOLD)++e.held;else ++e.rejected;
   evidence=e;return e.decision;
  }
  v[i]=r.candidate;++e.passed;
 }
 e.decision=Status::PASS;e.published=true;out=v[p.count-1];evidence=e;return e.decision;
}
// Exact finite decimal: coefficient / 10^places. Not a floating conversion.
struct Decimal {I coefficient{};unsigned places{};};
struct DecimalEvidence {Decimal input{};U denominator{};Ratio value{};Status decision=Status::HOLD;};
constexpr Status decimal(Decimal d,Ratio& out,DecimalEvidence& evidence) noexcept {
 DecimalEvidence e{};e.input=d;
 if(d.places>18){e.decision=Status::REJECTED;evidence=e;return e.decision;}
 e.denominator=1;for(unsigned i=0;i<d.places;++i)e.denominator*=10;
 e.decision=T::admit(d.coefficient,e.denominator,e.value);
 if(e.decision==Status::PASS)out=e.value;
 evidence=e;return e.decision;
}
// Fixed point is not TYEAR's signed magnitude limit. Q62 raw scale is 2^62,
// symmetric signed 63-bit magnitude. Reference computes exact rational raw
// value, then rounds once to nearest with ties to odd.
inline constexpr U scale=1ULL<<62,raw_limit=0x7fffffffffffffffULL;
constexpr Status round_raw(const J::Q<5>& x,I& out) noexcept {
 if(!R::accounting(x))return Status::REJECTED;
 R::NAT<5> q{},rem{},other{};
 if(!R::divmod(x.numerator,x.denominator,q,rem)||!R::sub(x.denominator,rem,other))return Status::HOLD;
 for(unsigned i=2;i<5;++i)if(q.limb[i])return Status::HOLD;
 U raw=U(q.limb[0])|(U(q.limb[1])<<32);
 if(raw>raw_limit)return Status::HOLD;
 const int cmp=R::cmp(rem,other);
 if(cmp>0||(cmp==0&&!(raw&1))){
  if(raw==raw_limit)return Status::HOLD;
  ++raw;
 }
 out=x.negative?-static_cast<I>(raw):static_cast<I>(raw);return Status::PASS;
}
constexpr Status qreference(Op op,I a,I b,I& out) noexcept {
 if(!D::operation(op)||!F::raw_valid(a)||!F::raw_valid(b)||(op==Op::DIV&&!b))return Status::REJECTED;
 J::Q<5> x{},y{},z{},s{},raw{};
 if(R::make(a<0,T::mag(a),scale,x)!=R::STATE::EXACT||
 R::make(b<0,T::mag(b),scale,y)!=R::STATE::EXACT||
 R::make(false,scale,1,s)!=R::STATE::EXACT)return Status::HOLD;
 const auto r=op==Op::ADD?R::sum(x,y,z):op==Op::SUB?R::difference(x,y,z):
 op==Op::MUL?R::product(x,y,z):R::quotient(x,y,z);
 if(r!=R::STATE::EXACT)return Q::status(r);
 if(R::product(z,s,raw)!=R::STATE::EXACT)return Status::HOLD;
 return round_raw(raw,out);
}
struct Q62Evidence {Op op{};I lhs{},rhs{},candidate{},reference_value{};
 Status execution=Status::HOLD,oracle=Status::HOLD,decision=Status::HOLD;bool published{};};
constexpr Status q62(Op op,I a,I b,I& out,Q62Evidence& evidence) noexcept {
 Q62Evidence e{};e.op=op;e.lhs=a;e.rhs=b;
 if(!D::operation(op)||!F::raw_valid(a)||!F::raw_valid(b)||(op==Op::DIV&&!b))e.execution=Status::REJECTED;
 else {
  const bool ok=op==Op::ADD?F::qadd(a,b,e.candidate):op==Op::SUB?F::qsub(a,b,e.candidate):
  op==Op::MUL?F::qmul(a,b,e.candidate):F::qdiv(a,b,e.candidate);
  e.execution=ok?Status::PASS:Status::HOLD;
 }
 e.oracle=qreference(op,a,b,e.reference_value);
 e.decision=Q::decide(e.execution,e.oracle,e.candidate==e.reference_value);e.published=e.decision==Status::PASS;
 if(e.published)out=e.candidate;
 evidence=e;return e.decision;
}
// Separate interval type; endpoints represent multiples of 1/scale.
// This profile supports add/sub only; never silently collapse a range.
struct Interval {I lo{},hi{};U denominator{};};
struct IntervalEvidence {Op op{};Interval lhs{},rhs{},candidate{};Status decision=Status::HOLD;};
constexpr Status interval(Op op,Interval a,Interval b,Interval& out,IntervalEvidence& evidence) noexcept {
 IntervalEvidence e{};e.op=op;e.lhs=a;e.rhs=b;
 if(!a.denominator||a.denominator!=b.denominator||a.lo>a.hi||b.lo>b.hi||
 (op!=Op::ADD&&op!=Op::SUB)){e.decision=Status::REJECTED;evidence=e;return e.decision;}
 I lo{},hi{};
 const bool bounded=T::mag(a.lo)<=U(T::limit)&&T::mag(a.hi)<=U(T::limit)&&
 T::mag(b.lo)<=U(T::limit)&&T::mag(b.hi)<=U(T::limit);
 if(!bounded){evidence=e;return e.decision;}
 if(!T::add(a.lo,op==Op::ADD?b.lo:-b.hi,lo)||!T::add(a.hi,op==Op::ADD?b.hi:-b.lo,hi)){
  evidence=e;return e.decision;
 }
 e.candidate={lo,hi,a.denominator};e.decision=Status::PASS;out=e.candidate;evidence=e;return e.decision;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
