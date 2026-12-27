/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ARRI_RATIONAL_D_R30.hpp"
// R31: reasonable ALPINE i-space and explicit 0..8 character catalog.
// Display projection is not a source mutation or a physical flight law.
namespace SWE::ARRI_REASONABLE_R31 {
namespace R=ARRI_RATIONAL_D_R30;namespace T=R::T;namespace B=T::B;namespace D=T::D;
using I=R::I;using U=R::U;using Ratio=R::Rational;using Result=R::Result;
struct Digits {unsigned x{},y{},z{};};
struct Character {
 Digits digit{};unsigned index{},horizontal2{},vertical2{},norm2{};
 bool flight_designated{},direction_defined{};
 Ratio range_factor2{}; // ideal level-ground, fixed-speed range / max range, squared
};
constexpr Result character(Digits v,Character& out) noexcept {
 if(v.x>8||v.y>8||v.z>8)return Result::REJECTED;
 Character r{};r.digit=v;r.index=81*v.x+9*v.y+v.z;
 r.horizontal2=v.x*v.x+v.y*v.y;r.vertical2=v.z*v.z;
 r.norm2=r.horizontal2+r.vertical2;
 r.flight_designated=v.x==7&&v.y==8&&v.z==8;
 r.direction_defined=r.norm2!=0;
 if(r.direction_defined)r.range_factor2=R::ratio(
 static_cast<I>(4*r.horizontal2*r.vertical2),static_cast<U>(r.norm2)*r.norm2);
 out=r;return Result::PASS;
}
struct Island {
 T::Family family{};unsigned domain{};
 Ratio reference_radius2{},supine_radius2{},alpine_radius2{};
 unsigned inside{},outside{};
};
struct Mark {
 U source{};unsigned id{};bool inside[3]{};
};
struct Report {
 T::Active active{};Character selected{};Island island[3]{};
 Mark mark[63]{};unsigned count{};
 bool publish_authorized{},native_accepted{};
};
// i is a nonnegative radial length: i^2=A3 (normalized radius squared).
// SUPINE=2i and ALPINE=i/2; squared radii 4A3 and A3/4 respectively.
// Use the unrounded A3 witness, not the quantized code.
constexpr Result island(T::Family f,I twice_area,Island& out) noexcept {
 if(static_cast<unsigned>(f)>2||twice_area<=0||twice_area>4096)return Result::REJECTED;
 Island r{};r.family=f;r.domain=3;
 r.reference_radius2=R::ratio(twice_area,2);
 r.supine_radius2=R::ratio(2*twice_area,1);
 r.alpine_radius2=R::ratio(twice_area,8);
 out=r;return Result::PASS;
}
constexpr bool inside_alpine(I x,I y,I twice_area) noexcept {
 if(!R::bounded(x)||!R::bounded(y)||twice_area<=0||twice_area>4096)return false;
 return 8*(x*x+y*y)<=twice_area*1048576LL;
}
constexpr Result build(const B::Map& m,const D::Snapshot& s,const T::Request& req,
 Digits v,Report& out) noexcept {
 Report r{};const auto c=character(v,r.selected);if(c!=Result::PASS)return c;
 const auto t=T::build(m,s,req,r.active);if(t!=Result::PASS)return t;
 for(unsigned k=0;k<3;++k)
  if(island(static_cast<T::Family>(k),r.active.checks.axis[k].area.domain[2].twice_area,r.island[k])!=Result::PASS)return Result::HOLD;
 for(unsigned i=0;i<r.active.count;++i){
  const auto& n=r.active.node[i];const auto p=n.point;
  auto& w=r.mark[i];w.source=n.source;w.id=n.id;
  const I x[3]={p.x,p.y,p.z},y[3]={p.y,p.z,p.x};
  for(unsigned k=0;k<3;++k){
   w.inside[k]=inside_alpine(x[k],y[k],r.active.checks.axis[k].area.domain[2].twice_area);
   if(w.inside[k])++r.island[k].inside;else ++r.island[k].outside;
  }
  ++r.count;
 }
 if(r.count!=63)return Result::HOLD;
 for(const auto& k:r.island)if(k.inside+k.outside!=r.count)return Result::HOLD;
 out=r;return Result::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
