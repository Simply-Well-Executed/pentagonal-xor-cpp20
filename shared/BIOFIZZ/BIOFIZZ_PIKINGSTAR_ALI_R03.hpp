// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_PIKINGSTAR_R03.hpp"
namespace GLONASS::BIOFIZZ::PIKINGSTAR_ALI_R03 {
namespace Q=PIKINGSTAR_R03;namespace D=Q::D;namespace T=Q::T;namespace W=Q::W;
namespace X=ARRI_XX_R40;namespace Y=X::X;namespace A=Y::A;namespace M=Y::M;namespace R=Y::R;namespace P=Y::P;
using X::Result;using T::Ratio;using T::I;using T::U;using T::Status;
// Independently reconstruct the five finite rational integral values from
// half-angle endpoints. |n|<d<=64 bounds all signed products below 2^62.
constexpr Status integral_reference(A::Ratio a,A::Ratio b,Ratio (&out)[5]) noexcept {
 if(!A::angle(a)||!A::angle(b))return Status::REJECTED;
 const I an=a.n,ad=static_cast<I>(a.d),bn=b.n,bd=static_cast<I>(b.d);
 const I as=2*an*ad,ac=ad*ad-an*an,ah=ad*ad+an*an;
 const I bs=2*bn*bd,bc=bd*bd-bn*bn,bh=bd*bd+bn*bn;
 const I n[]={bs*ah-as*bh,ac*bh-bc*ah,bh*bh*ac*ac-ah*ah*bc*bc,as*bh-bs*ah,bc*ah-ac*bh};
 const U d[]={static_cast<U>(ah*bh),static_cast<U>(ah*bh),static_cast<U>(ac*ac*bc*bc),
 static_cast<U>(ah*bh),static_cast<U>(ah*bh)};
 Ratio q[5]{};
 for(unsigned i=0;i<5;++i){const auto s=T::admit(n[i],d[i],q[i]);if(s!=Status::PASS)return s;}
 for(unsigned i=0;i<5;++i)out[i]=q[i];return Status::PASS;
}
struct Evidence {Q::QuickdrawEvidence quickdraw{};Q::NodeEvidence integral[5]{};
 Ratio endpoint_reference[5]{};unsigned checked{};Result baseline=Result::HOLD,decision=Result::HOLD;
 bool published{};};
constexpr Result preview(const M::B::Map& m,const M::D::Snapshot& s,const M::T::Request& q,M::Digits v,R::Frame f,
 bool reverse,bool exit_requested,const P::Settings& settings,P::Scope scope,const Y::X::X::Request& base,
 Y::X::Z::Clock historical,unsigned historical_step,const X::Request& req,X::Preview& out,Evidence& evidence) noexcept {
 Evidence e{};
 if(req.route.source!=scope.source||req.route.generation!=req.prior.arena.generation||
 req.route.kind!=D::Kind::QUICKDRAW||!W::span(req.route,14)){
  e.decision=Result::REJECTED;evidence=e;return e.decision;
 }
 X::Preview z{};auto st=Q::quickdraw(req.route,req.quickdraw_ratio,z.quickdraw,e.quickdraw);
 if(st!=Status::PASS){e.decision=X::status(st);evidence=e;return e.decision;}
 e.baseline=Y::preview(m,s,q,v,f,reverse,exit_requested,settings,scope,base,historical,historical_step,req.prior,z.baseline);
 if(e.baseline!=Result::PASS){e.decision=e.baseline;evidence=e;return e.decision;}
 st=integral_reference(req.prior.from,req.prior.to,e.endpoint_reference);
 if(st!=Status::PASS){e.decision=X::status(st);evidence=e;return e.decision;}
 const auto& a=z.baseline.integral;
 const A::Ratio in[]={a.cosine,a.sine,a.tan_second,a.cos_second,a.sin_second};
 for(unsigned i=0;i<5;++i){
  auto c=W::stage(req.route,9+i);c.kind=D::Kind::INTEGRAL;
  st=Q::binary(c,T::Op::ADD,{in[i].n,in[i].d},{0,1},z.integral[i],e.integral[i]);
  if(st!=Status::PASS||!Q::A::same(z.integral[i],e.endpoint_reference[i])){
   e.decision=st==Status::PASS?Result::HOLD:X::status(st);evidence=e;return e.decision;
  }
  W::count(e.integral[i].route,z.integral_routes);++e.checked;
 }
 // Log interval, power enclosure and old state remain in the baseline.
 // Neither numerical preview nor comparison authorizes release.
 e.decision=Result::PASS;e.published=true;out=z;evidence=e;return e.decision;
}
}
