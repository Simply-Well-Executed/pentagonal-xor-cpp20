// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_ARRI_XX_R35.hpp"
#include "BIOFIZZ_TYEAR_R40.hpp"
namespace GLONASS::BIOFIZZ::ARRI_XX_R40 {
namespace X=ARRI_XX_R35;namespace D=TYEAR_R39;namespace T=TYEAR_R40;namespace C=X::C;
namespace A=X::A;namespace M=X::M;namespace R=X::R;namespace P=X::P;
using Result=X::Result;
struct Request {X::Request prior{};D::Context route{};D::Ratio quickdraw_ratio{};};
struct Preview {X::Preview baseline{};T::Quickdraw quickdraw{};D::Ratio integral[5]{};
 T::Counts integral_routes{};bool native_accepted{},publish_authorized{};};
constexpr Result status(D::Status s) noexcept {return s==D::Status::PASS?Result::PASS:s==D::Status::HOLD?Result::HOLD:Result::REJECTED;}
constexpr Result preview(const M::B::Map& m,const M::D::Snapshot& s,const M::T::Request& q,M::Digits v,R::Frame f,
 bool reverse,bool exit_requested,const P::Settings& settings,P::Scope scope,const X::X::X::Request& base,
 X::X::Z::Clock historical,unsigned historical_step,const Request& req,Preview& out) noexcept {
 if(req.route.source!=scope.source||req.route.generation!=req.prior.arena.generation||
 req.route.kind!=D::Kind::QUICKDRAW||!T::span(req.route,14))return Result::REJECTED;
 Preview z{};auto st=T::quickdraw(req.route,req.quickdraw_ratio,z.quickdraw);if(st!=D::Status::PASS)return status(st);
 const auto old=X::preview(m,s,q,v,f,reverse,exit_requested,settings,scope,base,historical,historical_step,req.prior,z.baseline);
 if(old!=Result::PASS)return old;
 const auto& a=z.baseline.integral;
 const C::Ratio in[]={a.cosine,a.sine,a.tan_second,a.cos_second,a.sin_second};
 for(unsigned i=0;i<5;++i){
  auto ctx=T::stage(req.route,9+i);ctx.kind=D::Kind::INTEGRAL;D::Receipt r{};
  st=D::eval(ctx,D::Op::ADD,{in[i].n,in[i].d},{0,1},z.integral[i],r);
  if(st!=D::Status::PASS)return status(st);T::count(r,z.integral_routes);
 }
 // Tangent log interval and power enclosure remain separate original typed witnesses.
 out=z;return Result::PASS;
}
}
