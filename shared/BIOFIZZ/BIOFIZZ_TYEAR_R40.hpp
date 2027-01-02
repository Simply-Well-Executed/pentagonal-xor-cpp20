// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_TYEAR_R39.hpp"
namespace GLONASS::BIOFIZZ::TYEAR_R40 {
namespace D=TYEAR_R39;namespace T=D::T;namespace R=D::R;namespace J=D::J;namespace V=D::V;
using D::I;using D::U;using D::Ratio;using D::Op;using D::Status;
struct Counts {unsigned dagger{},jie{};};
constexpr void count(const D::Receipt& r,Counts& out) noexcept {
 if(r.route==D::Route::DAGGER)++out.dagger;else if(r.route==D::Route::JIE_WIDE)++out.jie;
}
constexpr bool span(D::Context c,unsigned n) noexcept {return D::valid(c)&&n&&c.ticket<=~0ULL-(n-1);}
constexpr D::Context stage(D::Context c,unsigned n) noexcept {c.ticket+=n;return c;}
// Same public instruction grammar as R36, but dispatch each binary node
// through DAGGER/JIE. Validate graph once before any operation. Working
// values are required by the DAG; there is no store-and-forward queue.
constexpr bool valid(const T::Program& p) noexcept {
 if(!p.count||p.count>T::capacity||p.inputs>T::input_capacity)return false;
 for(unsigned i=0;i<p.count;++i){
  const auto q=p.node[i];
  if(q.op==Op::LITERAL){if(!q.literal.d)return false;}
  else if(q.op==Op::INPUT){if(q.a>=p.inputs)return false;}
  else if(!D::operation(q.op)||q.a>=i||q.b>=i)return false;
 }
 return true;
}
constexpr Status eval(D::Context c,const T::Program& p,const Ratio* input,unsigned n,
 Ratio& out,Counts& counts) noexcept {
 if(!valid(p)||!span(c,p.count)||n!=p.inputs||(n&&!input))return Status::REJECTED;
 Ratio v[T::capacity]{},in[T::input_capacity]{};Counts k{};
 for(unsigned i=0;i<n;++i){const auto s=T::admit(input[i].n,input[i].d,in[i]);if(s!=Status::PASS)return s;}
 for(unsigned i=0;i<p.count;++i){
  const auto q=p.node[i];
  if(q.op==Op::LITERAL){auto s=T::admit(q.literal.n,q.literal.d,v[i]);if(s!=Status::PASS)return s;}
  else if(q.op==Op::INPUT)v[i]=in[q.a];
  else {D::Receipt r{};const auto s=D::eval(stage(c,i),q.op,v[q.a],v[q.b],v[i],r);
   if(s!=Status::PASS)return s;count(r,k);}
 }
 out=v[p.count-1];counts=k;return Status::PASS;
}
// Same topology accepts existing exact multi-limb inputs. Literal range is
// the original signed64/unsigned64 instruction format. No float coercion.
template<unsigned N> constexpr Status eval(D::Context c,const T::Program& p,const R::RATIONAL<N>* input,
 unsigned n,R::RATIONAL<N>& out,Counts& counts) noexcept {
 static_assert(N>=1&&N<=64);
 if(!valid(p)||!span(c,p.count)||n!=p.inputs||(n&&!input))return Status::REJECTED;
 for(unsigned i=0;i<n;++i)if(!R::accounting(input[i]))return Status::REJECTED;
 R::RATIONAL<N> v[T::capacity]{};Counts k{};
 for(unsigned i=0;i<p.count;++i){
  const auto q=p.node[i];
  if(q.op==Op::LITERAL){
   auto s=R::make(q.literal.n<0,T::mag(q.literal.n),q.literal.d,v[i]);
   if(s!=R::STATE::EXACT)return s==R::STATE::UNDEFINED?Status::REJECTED:Status::HOLD;
  }else if(q.op==Op::INPUT){
   v[i]=input[q.a];if(R::normalize(v[i])!=R::STATE::EXACT)return Status::HOLD;
  }else{
   D::Receipt r{};const auto s=D::eval(stage(c,i),q.op,v[q.a],v[q.b],v[i],r);
   if(s!=Status::PASS)return s;count(r,k);
  }
 }
 out=v[p.count-1];counts=k;return Status::PASS;
}
struct Quickdraw {Ratio scale{},polynomial{},value{};Counts routes{};};
constexpr Status quickdraw(D::Context c,Ratio x,Quickdraw& out) noexcept {
 if(c.kind!=D::Kind::QUICKDRAW||!span(c,9)||!x.n||!x.d)return Status::REJECTED;
 Quickdraw w{};auto s=T::admit(x.n,x.d,w.scale);if(s!=Status::PASS)return s;
 s=eval(c,T::quickdraw_program(),&w.scale,1,w.value,w.routes);if(s!=Status::PASS)return s;
 D::Receipt r{};s=D::eval(stage(c,8),Op::MUL,w.value,w.scale,w.polynomial,r);
 if(s!=Status::PASS)return s;count(r,w.routes);out=w;return Status::PASS;
}
// Six lanes retain their original order and selected axes; exact normalized
// views are separate from the historical unreduced shared-denominator record.
struct SixView {V::Selection original{};Ratio lane[6]{};Counts routes{};};
constexpr Status six(D::Context c,const V::Six& source,V::Mapping mapping,SixView& out) noexcept {
 if(c.kind!=D::Kind::VECTORLONGA||c.source!=source.source||!span(c,6))return Status::REJECTED;
 SixView w{};if(!V::select(source,mapping,w.original))return Status::REJECTED;
 for(unsigned i=0;i<6;++i){
  D::Receipt r{};const auto s=D::eval(stage(c,i),Op::ADD,{source.lane[i].n,source.lane[i].d},{0,1},w.lane[i],r);
  if(s!=Status::PASS)return s;count(r,w.routes);
 }
 out=w;return Status::PASS;
}
struct Cross {Ratio axis[3]{};Counts routes{};};
constexpr Status cross(D::Context c,const V::Operand& a,const V::Operand& b,Cross& out) noexcept {
 if(c.kind!=D::Kind::VECTORLONGA||c.source!=a.source||!span(c,9)||!V::valid(a)||!V::valid(b)||
 a.frame!=b.frame||a.unit!=b.unit)return Status::REJECTED;
 Cross w{};
 for(unsigned i=0;i<3;++i){
  const unsigned j=(i+1)%3,k=(i+2)%3;Ratio x{},y{};D::Receipt r{};
  auto s=D::eval(stage(c,i*3),Op::MUL,{a.value.n.x[j],a.value.d},{b.value.n.x[k],b.value.d},x,r);
  if(s!=Status::PASS)return s;count(r,w.routes);
  s=D::eval(stage(c,i*3+1),Op::MUL,{a.value.n.x[k],a.value.d},{b.value.n.x[j],b.value.d},y,r);
  if(s!=Status::PASS)return s;count(r,w.routes);
  s=D::eval(stage(c,i*3+2),Op::SUB,x,y,w.axis[i],r);
  if(s!=Status::PASS)return s;count(r,w.routes);
 }
 out=w;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
