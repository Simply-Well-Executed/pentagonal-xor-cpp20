/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_PROFILE_R32.hpp"
#include "BIOFIZZ_ARRI_XX_R31.hpp"
namespace GLONASS::BIOFIZZ::ARRI_XX_R32 {
namespace P=PROFILE_R32;namespace X=ARRI_XX_R31;namespace M=X::M;namespace R=M::R;
using Result=X::Result;
struct Island {
 P::Context context{};P::Rational radius2{};unsigned inside{},outside{};
};
struct Mark {M::U source{};unsigned id{};bool inside[3]{};};
struct Preview {
 X::Preview baseline{};P::Settings settings{};P::Scope scope{};
 Island island[3]{};Mark mark[63]{};unsigned count{};
 bool native_accepted{},publish_authorized{};
};
constexpr Result preview(const M::B::Map& m,const M::D::Snapshot& s,
 const M::T::Request& q,M::Digits v,R::Frame f,bool reverse,bool exit_requested,
 const P::Settings& settings,P::Scope scope,Preview& out) noexcept {
 if(!P::valid(scope)||scope.source!=f.source)return Result::REJECTED;
 Preview z{};const auto st=X::preview(m,s,q,v,f,reverse,exit_requested,z.baseline);
 if(st!=Result::PASS)return st;
 const auto& a=z.baseline.reasonable.active;
 constexpr P::Feature family[3]={P::Feature::I_SPACE_A3,P::Feature::I_SPACE_B3,P::Feature::I_SPACE_C3};
 for(unsigned k=0;k<3;++k){
  auto& island=z.island[k];
  if(!P::bind(settings,scope,family[k],static_cast<P::Axis>(k),island.context)||
   !P::radius2(island.context.supine,a.checks.axis[k].area.domain[2].twice_area,island.radius2))return Result::HOLD;
 }
 for(unsigned j=0;j<a.count;++j){
  const auto& n=a.node[j];const auto p=n.point;
  auto& mark=z.mark[j];mark.source=n.source;mark.id=n.id;
  const M::I x[3]={p.x,p.y,p.z},y[3]={p.y,p.z,p.x};
  for(unsigned k=0;k<3;++k){
   auto& island=z.island[k];
   mark.inside[k]=P::inside(island.context.supine,x[k],y[k],a.checks.axis[k].area.domain[2].twice_area);
   if(mark.inside[k])++island.inside;else ++island.outside;
  }
  ++z.count;
 }
 if(z.count!=63)return Result::HOLD;
 for(const auto& island:z.island)if(island.inside+island.outside!=z.count)return Result::HOLD;
 z.settings=settings;z.scope=scope;out=z;return Result::PASS;
}
}
