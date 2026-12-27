/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ARRI_SHADOW_MITOSIS_R27.hpp"
#include "ARRI_AREA_R28.hpp"
namespace SWE::ARRI_HEDGEHOG_R28 {
namespace M=ARRI_SHADOW_MITOSIS_R27;namespace R=M::R;namespace B=M::B;
namespace D=M::D;namespace Z=M::Z;namespace A=ARRI_AREA_R28;
using I=M::I;using Point=M::Point;using Result=M::Result;
enum class Stage:unsigned {PEACOCK,HEDGEHOG,NORMALIZED};
struct Quad {R::Identity source{},shadow{};Point limb[4]{};Point normalized{};};
struct Report {
 M::Report peacock{};A::Report area{};
 Stage order[3]{};unsigned count{},covered{},edges{},limbs{},denominator{};
 Quad hedgehog[63]{};
};
constexpr Point add(Point a,Point b) noexcept {return {a.x+b.x,a.y+b.y};}
constexpr Point sub(Point a,Point b) noexcept {return {a.x-b.x,a.y-b.y};}
constexpr Point twice(Point a) noexcept {return {2*a.x,2*a.y};}
constexpr bool half(Point a,Point& out) noexcept {
 if(a.x%2||a.y%2)return false;out={a.x/2,a.y/2};return true;
}
// Area3 = normalized squared radius (area/pi), graph unit = 1024 ticks.
// Retain independent R24 inset limit; no rounded radius needed.
constexpr bool in_area(Point p,I den,I a3twice) noexcept {
 if(den<1||den>4096||a3twice<=0||a3twice>4096||!M::in_disk(p,den))return false;
 const I scale=1024*den;
 return 2*(p.x*p.x+p.y*p.y)<=a3twice*scale*scale;
}
constexpr Result run(const B::Map& m,const D::Snapshot& s,R::Fraction f,A::Request req,Report& out) noexcept {
 Report r{};
 const auto a=A::qalci(req,r.area);
 if(a==A::Status::REJECTED)return Result::REJECTED;
 if(a!=A::Status::PASS)return Result::HOLD;
 const auto status=M::run(m,s,f,r.peacock);if(status!=Result::PASS)return status;
 r.order[0]=Stage::PEACOCK;r.order[1]=Stage::HEDGEHOG;
 const I q=static_cast<I>(f.d),a3=r.area.domain[2].twice_area;
 const Point h=r.peacock.shadow_witness,h2=twice(h);
 if(!in_area(h,q,a3))return Result::HOLD;
 r.denominator=4*f.d;
 for(unsigned i=0;i<r.peacock.count;++i){
  const auto& b=r.peacock.bond[i];auto& z=r.hedgehog[i];
  z.source=b.source;z.shadow=b.shadow;
  z.limb[0]=add(b.sum,h2);z.limb[1]=sub(b.sum,h2);
  z.limb[2]=add(b.difference,h2);z.limb[3]=sub(b.difference,h2);
  for(const auto& v:z.limb)if(!in_area(v,4*q,a3))return Result::HOLD;
  // MEOSIS: reconstruct each first-generation witness and both shadow checks.
  Point plus{},minus{},hplus{},hminus{},p{},back{};
  if(!half(add(z.limb[0],z.limb[1]),plus)||
   !half(add(z.limb[2],z.limb[3]),minus)||
   !half(sub(z.limb[0],z.limb[1]),hplus)||
   !half(sub(z.limb[2],z.limb[3]),hminus)||
   !Z::same(plus,b.sum)||!Z::same(minus,b.difference)||
   !Z::same(hplus,h2)||!Z::same(hminus,h2)||
   !half(add(plus,minus),p)||!half(sub(plus,minus),back)||
   !Z::same(back,h)||!in_area(p,q,a3))return Result::HOLD;
  const auto original=r.peacock.history.prior.expanded.mark[i].point;
  if(p.x!=q*original.x||p.y!=q*original.y)return Result::HOLD;
  z.normalized=p;++r.count;r.limbs+=4;
 }
 if(r.count!=63||r.limbs!=252||r.peacock.covered!=64||r.peacock.edges!=63)return Result::HOLD;
 r.covered=64;r.edges=63;r.order[2]=Stage::NORMALIZED;
 out=r;return Result::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
