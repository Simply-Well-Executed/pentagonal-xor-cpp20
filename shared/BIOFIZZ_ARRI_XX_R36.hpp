// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_ARRI_XX_R35.hpp"
#include "BIOFIZZ_TYEAR_R36.hpp"
namespace GLONASS::BIOFIZZ::ARRI_XX_R36 {
namespace X=ARRI_XX_R35;namespace T=TYEAR;namespace C=X::C;namespace A=X::A;namespace M=X::M;namespace R=X::R;namespace P=X::P;
using Result=X::Result;
struct Request {X::Request prior{};T::Ratio quickdraw_ratio{};};
struct Preview {X::Preview baseline{};T::Witness quickdraw{};T::Ratio integral[5]{};bool native_accepted{},publish_authorized{};};
constexpr Result status(T::Status s) noexcept {return s==T::Status::PASS?Result::PASS:s==T::Status::HOLD?Result::HOLD:Result::REJECTED;}
constexpr Result preview(const M::B::Map& m,const M::D::Snapshot& s,const M::T::Request& q,M::Digits v,R::Frame f,
 bool reverse,bool exit_requested,const P::Settings& settings,P::Scope scope,const X::X::X::Request& base,
 X::X::Z::Clock historical,unsigned historical_step,const Request& req,Preview& out) noexcept {
 Preview t{};auto st=T::QUICKDRAW(req.quickdraw_ratio,t.quickdraw);if(st!=T::Status::PASS)return status(st);
 const auto old=X::preview(m,s,q,v,f,reverse,exit_requested,settings,scope,base,historical,historical_step,req.prior,t.baseline);
 if(old!=Result::PASS)return old;
 const auto& a=t.baseline.integral;
 const C::Ratio in[]={a.cosine,a.sine,a.tan_second,a.cos_second,a.sin_second};
 for(unsigned i=0;i<5;++i){
  T::Program p{};p.count=1;p.node[0]={T::Op::LITERAL,0,0,{in[i].n,in[i].d}};
  T::Receipt r{};st=T::eval(p,nullptr,0,t.integral[i],r);if(st!=T::Status::PASS)return status(st);
 }
 out=t;return Result::PASS;
}
}
