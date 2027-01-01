/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_UZUMAKI_R34.hpp"
#include "BIOFIZZ_ARRI_XX_R33.hpp"
namespace GLONASS::BIOFIZZ::ARRI_XX_R34 {
namespace X=ARRI_XX_R33;namespace P=X::P;namespace M=X::M;namespace R=X::R;namespace C=X::C;
namespace S=::SWE::BOOLEANSTAR_STATIC_R34;namespace Z=UZUMAKI_R34;
using Result=X::Result;
struct Island {Z::ContextPair context{};P::Rational alpine2{},supine2{};unsigned inside[2]{},outside[2]{};};
struct Mark {M::U source{};unsigned id{};bool inside[3][2]{};};
struct Preview {
 X::Preview baseline{};Z::Clock clock{};Z::Triad forward{},anti{};
 Island island[3]{};Mark mark[63]{};unsigned count{},trig_evaluations{};
 bool native_accepted{},publish_authorized{};
};
inline constexpr P::Feature family[3]={P::Feature::I_SPACE_A3,P::Feature::I_SPACE_B3,P::Feature::I_SPACE_C3};
constexpr Result preview(const M::B::Map& m,const M::D::Snapshot& s,const M::T::Request& q,M::Digits v,R::Frame f,
 bool reverse,bool exit_requested,const P::Settings& settings,P::Scope scope,const X::Request& req,
 Z::Clock clock,unsigned step,Preview& out) noexcept {
 if(!Z::valid(clock)||step>clock.end)return Result::REJECTED;
 Preview z{};auto& b=z.baseline;
 const auto a=X::X::preview(m,s,q,v,f,reverse,exit_requested,settings,scope,b.baseline);
 if(a!=Result::PASS)return a;
 auto st=S::pi(req.pi,req.pi_order,req.reciprocal_mask,b.pi);if(st!=C::Status::PASS)return X::status(st);
 st=S::jig(req.jig_index,b.jig);if(st!=C::Status::PASS)return X::status(st);
 if(b.baseline.count!=63||b.baseline.baseline.lifecycle.custody!=64)return Result::HOLD;
 S::Members cache{};st=S::members(scope.source,req.half_angle,cache);if(st!=C::Status::PASS)return X::status(st);
 for(unsigned i=0;i<64;++i){
  if(i<63&&(b.baseline.mark[i].source!=scope.source||b.baseline.mark[i].id!=i+1))return Result::HOLD;
  b.member[i]=cache.member[i];
 }
 b.request=req;b.active=63;b.retired=1;b.custody=64;z.trig_evaluations=cache.evaluated;
 const auto& active=b.baseline.baseline.reasonable.active;
 for(unsigned k=0;k<3;++k){
  auto& w=z.island[k];const auto t=active.checks.axis[k].area.domain[2].twice_area;
  if(!Z::pair(settings,scope,family[k],static_cast<P::Axis>(k),w.context)||
   !P::radius2(false,t,w.alpine2)||!P::radius2(true,t,w.supine2))return Result::HOLD;
 }
 for(unsigned i=0;i<active.count;++i){
  const auto& n=active.node[i];const auto p=n.point;auto& w=z.mark[i];
  w.source=n.source;w.id=n.id;
  const M::I x[3]={p.x,p.y,p.z},y[3]={p.y,p.z,p.x};
  for(unsigned k=0;k<3;++k)for(unsigned j=0;j<2;++j){
   auto& island=z.island[k];
   w.inside[k][j]=P::inside(j!=0,x[k],y[k],active.checks.axis[k].area.domain[2].twice_area);
   if(w.inside[k][j])++island.inside[j];else ++island.outside[j];
  }
  ++z.count;
 }
 if(z.count!=63)return Result::HOLD;
 for(const auto& w:z.island)for(unsigned j=0;j<2;++j)
  if(w.inside[j]+w.outside[j]!=z.count)return Result::HOLD;
 if(!Z::triad(clock,step,false,z.forward)||!Z::triad(clock,step,true,z.anti))return Result::HOLD;
 z.clock=clock;out=z;return Result::PASS;
}
}
