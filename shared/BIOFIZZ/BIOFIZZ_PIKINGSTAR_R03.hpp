// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_PIKINGSTAR_R02.hpp"
namespace GLONASS::BIOFIZZ::PIKINGSTAR_R03 {
namespace P=PIKINGSTAR_R02;namespace A=P::A;namespace D=P::D;namespace T=P::T;namespace W=P::W;
namespace R=P::R;using T::U;using T::I;using T::Op;using T::Ratio;using T::Status;
struct NodeEvidence {
 D::Context context{};T::Node instruction{};Ratio lhs{},rhs{},candidate{},reference{};
 D::Receipt route{};Status execution=Status::HOLD,oracle=Status::HOLD,decision=Status::HOLD;
 bool attempted{},agreed{};
};
constexpr Status binary(D::Context c,Op op,Ratio a,Ratio b,Ratio& out,NodeEvidence& evidence) noexcept {
 NodeEvidence e{};e.context=c;e.instruction.op=op;e.lhs=a;e.rhs=b;e.attempted=true;
 if(!D::valid(c)||!D::operation(op)){
  e.execution=e.oracle=e.decision=Status::REJECTED;evidence=e;return e.decision;
 }
 A::Entry r{};r.context=c;r.op=op;r.lhs=a;r.rhs=b;
 r.execution=D::eval(c,op,a,b,r.candidate,r.route);
 r.oracle=A::reference(op,a,b,r.reference_value);A::reconcile(r);
 e.candidate=r.candidate;e.reference=r.reference_value;e.route=r.route;
 e.execution=r.execution;e.oracle=r.oracle;e.decision=r.decision;
 e.agreed=r.finding==A::Finding::MATCH;
 if(e.decision==Status::PASS)out=e.candidate;
 evidence=e;return e.decision;
}
struct TapeEvidence {
 D::Context context{};T::Program program{};Ratio input[T::input_capacity]{};
 unsigned supplied{},attempted{},passed{},dagger{},jie{},held{},rejected{};
 NodeEvidence node[T::capacity]{};Status decision=Status::HOLD;
 bool topology_admitted{},inputs_admitted{},published{};
};
constexpr Status eval(D::Context c,const T::Program& program,const Ratio* input,unsigned n,
 Ratio& out,TapeEvidence& evidence) noexcept {
 TapeEvidence e{};e.context=c;e.program=program;e.supplied=n;
 if(n<=T::input_capacity&&input)for(unsigned i=0;i<n;++i)e.input[i]=input[i];
 if(!W::valid(program)||!W::span(c,program.count)||n!=program.inputs||(n&&!input)){
  e.decision=Status::REJECTED;evidence=e;return e.decision;
 }
 e.topology_admitted=true;
 // Match R40: all input admissions precede evaluation, even unused inputs.
 Ratio in[T::input_capacity]{},v[T::capacity]{};
 for(unsigned i=0;i<n;++i){
  const auto s=T::admit(input[i].n,input[i].d,in[i]);
  if(s!=Status::PASS){e.decision=s;evidence=e;return s;}
 }
 e.inputs_admitted=true;
 for(unsigned i=0;i<program.count;++i){
  const auto q=program.node[i];auto& r=e.node[i];const auto ctx=W::stage(c,i);
  if(q.op==Op::LITERAL||q.op==Op::INPUT){
   r.context=ctx;r.instruction=q;r.attempted=true;
   const auto raw=q.op==Op::LITERAL?q.literal:in[q.a];r.lhs=raw;
   r.execution=T::admit(raw.n,raw.d,r.candidate);
   // Normalize via the widened reference plus zero, not the bounded kernel.
   r.oracle=A::reference(Op::ADD,raw,{0,1},r.reference);
   r.decision=P::decide(r.execution,r.oracle,A::same(r.candidate,r.reference));
   r.agreed=r.decision==Status::PASS||r.decision==Status::REJECTED;
   if(r.decision==Status::PASS)v[i]=r.candidate;
  }else{
   binary(ctx,q.op,v[q.a],v[q.b],v[i],r);r.instruction=q;
   if(r.execution==Status::PASS){
    if(r.route.route==D::Route::DAGGER)++e.dagger;
    else if(r.route.route==D::Route::JIE_WIDE)++e.jie;
   }
  }
  ++e.attempted;
  if(r.decision!=Status::PASS){
   e.decision=r.decision;if(r.decision==Status::HOLD)++e.held;else ++e.rejected;
   evidence=e;return e.decision;
  }
  ++e.passed;
 }
 e.decision=Status::PASS;e.published=true;out=v[program.count-1];evidence=e;return e.decision;
}
struct QuickdrawEvidence {Ratio original{},scale{},value{},polynomial{};
 TapeEvidence tape{};NodeEvidence restore{};Status decision=Status::HOLD;bool published{};};
constexpr Status quickdraw(D::Context c,Ratio input,W::Quickdraw& out,QuickdrawEvidence& evidence) noexcept {
 QuickdrawEvidence e{};e.original=input;
 if(c.kind!=D::Kind::QUICKDRAW||!W::span(c,9)||!input.n||!input.d){
  e.decision=Status::REJECTED;evidence=e;return e.decision;
 }
 auto s=T::admit(input.n,input.d,e.scale);
 if(s==Status::PASS)s=eval(c,T::quickdraw_program(),&e.scale,1,e.value,e.tape);
 if(s==Status::PASS)s=binary(W::stage(c,8),Op::MUL,e.value,e.scale,e.polynomial,e.restore);
 e.decision=s;
 if(s==Status::PASS){
  W::Quickdraw v{};v.scale=e.scale;v.value=e.value;v.polynomial=e.polynomial;
  v.routes={e.tape.dagger,e.tape.jie};W::count(e.restore.route,v.routes);
  out=v;e.published=true;
 }
 evidence=e;return s;
}
// Replay is an internal consistency check; not an external execution receipt.
// Explicit field comparison avoids padding and raw object representation.
constexpr bool same_node(const T::Node& a,const T::Node& b) noexcept {
 return a.op==b.op&&a.a==b.a&&a.b==b.b&&A::same(a.literal,b.literal);
}
constexpr bool same_route(const D::Receipt& a,const D::Receipt& b) noexcept {
 return A::same(a.context,b.context)&&a.route==b.route&&a.reason==b.reason&&a.label==b.label;
}
constexpr bool same(const NodeEvidence& a,const NodeEvidence& b) noexcept {
 return A::same(a.context,b.context)&&same_node(a.instruction,b.instruction)&&
 A::same(a.lhs,b.lhs)&&A::same(a.rhs,b.rhs)&&A::same(a.candidate,b.candidate)&&
 A::same(a.reference,b.reference)&&same_route(a.route,b.route)&&a.execution==b.execution&&
 a.oracle==b.oracle&&a.decision==b.decision&&a.attempted==b.attempted&&a.agreed==b.agreed;
}
// Only admitted tapes with a complete captured input span are replayable.
constexpr bool audit(const TapeEvidence& e) noexcept {
 if(!e.topology_admitted||e.supplied>T::input_capacity)return false;
 TapeEvidence ref{};Ratio out{};
 eval(e.context,e.program,e.input,e.supplied,out,ref);
 if(e.decision!=ref.decision||e.inputs_admitted!=ref.inputs_admitted||
 e.attempted!=ref.attempted||e.passed!=ref.passed||e.held!=ref.held||e.rejected!=ref.rejected||
 e.dagger!=ref.dagger||e.jie!=ref.jie||e.published!=ref.published||
 e.attempted!=e.passed+e.held+e.rejected)return false;
 for(unsigned i=0;i<T::capacity;++i)if(!same(e.node[i],ref.node[i]))return false;
 return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
