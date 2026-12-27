/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ARRI_E_JIG_SNR_SEQUENCE_R25.hpp"
// R26: derived shadow identity and independent exact shear witness.
namespace SWE::ARRI_SHADOW_R26 {
namespace J=ARRI_E_JIG_SNR_SEQUENCE_R25;
namespace Z=J::Z;namespace B=J::B;namespace D=J::D;
using I=J::I;using U=J::U;using Result=J::Result;
enum class Kind:unsigned {SOURCE,SHADOW};
struct Identity {U source{};Kind kind{};unsigned local{};};
struct Fraction {unsigned n{},d{};};
struct RationalPoint {I x{},y{};unsigned d{};};
struct Cast {Identity recipient{},origin{};Fraction portion{};};
struct Report {
 J::Report prior{};
 Identity shadow{},parent{};
 RationalPoint position{};
 Fraction shard{};
 unsigned source_count{},derived_count{},tree_count{},tree_edges{},visible{},hidden{},cast_count{};
 Cast cast[62]{};
};
constexpr bool proper(Fraction f) noexcept {return f.n&&f.n<f.d&&f.d<=1024;}
constexpr Result run(const B::Map& m,const D::Snapshot& s,Fraction f,Report& out) noexcept {
 if(!B::valid(m)||!proper(f))return Result::REJECTED;
 // R26 full-capacity rule: do not invent missing source identities.
 if(m.count!=64)return Result::HOLD;
 Report r{};
 const auto status=J::run(m,s,r.prior);
 if(status!=Result::PASS)return status;
 if(r.prior.expanded.count!=63||r.prior.compact.projection.identities!=63)return Result::HOLD;
 const U ns=m.record[0].source;
 r.shadow={ns,Kind::SHADOW,64};r.parent={ns,Kind::SOURCE,1};
 // R25 mirrored root, then take a proper fraction relative to prism origin.
 const auto p=r.prior.mirror.mark[0].point;
 if(r.prior.mirror.mark[0].id!=1||!Z::contained(p))return Result::HOLD;
 r.position={p.x*static_cast<I>(f.n),p.y*static_cast<I>(f.n),f.d};
 r.shard=f;
 r.source_count=63;r.derived_count=1;r.tree_count=64;r.tree_edges=63;
 r.visible=r.prior.compact.projection.visible+1;
 r.hidden=r.prior.compact.projection.hidden;
 // Cast references are metadata, not additional graph edges or measurements.
 // Divide the selected fraction equally across the 62 source descendants.
 for(unsigned i=2;i<64;++i)
  r.cast[r.cast_count++]={{ns,Kind::SOURCE,i},r.shadow,{f.n,f.d*62u}};
 if(r.visible+r.hidden!=64||r.cast_count!=62)return Result::HOLD;
 out=r;return Result::PASS;
}
struct Square {Z::Point p[4]{};};
inline constexpr Square canonical[3]={
 {{{-64,-64},{64,-64},{64,64},{-64,64}}},
 {{{0,-128},{128,0},{0,128},{-128,0}}},
 {{{-128,-128},{128,-128},{128,128},{-128,128}}}
};
struct Formation {unsigned denominator{};I shear{};Square parallelogram[3]{},restored[3]{};};
constexpr I area2(const Square& s) noexcept {
 I a=0;for(unsigned i=0;i<4;++i){const auto x=s.p[i],y=s.p[(i+1)%4];a+=x.x*y.y-x.y*y.x;}return a;
}
// Independently supplied projected terms on a common exact lattice.
// This is an illustrative sum, NOT a validated Euler-JIG trig coupling.
constexpr Result formation(I fast,I slow,I standard,unsigned d,Formation& out) noexcept {
 if(!d||d>1024)return Result::REJECTED;
 const I q=static_cast<I>(d);
 if(fast<-q||fast>q||slow<-q||slow>q||standard<-q||standard>q)return Result::REJECTED;
 const I k=fast+slow+standard;
 if(k<-q||k>q)return Result::HOLD;
 Formation r{};r.denominator=d;r.shear=k;
 for(unsigned j=0;j<3;++j){
  for(unsigned i=0;i<4;++i){
   const auto p=canonical[j].p[i];
   const Z::Point v{q*p.x+k*p.y,q*p.y};
   // All sheared centers inside the inset disk, in exact scaled units.
   const I radius=(Z::radius-Z::extent)*q;
   if(v.x*v.x+v.y*v.y>radius*radius)return Result::HOLD;
   r.parallelogram[j].p[i]=v;
   if(v.y%q)return Result::HOLD;
   const I y=v.y/q;
   if((v.x-k*y)%q)return Result::HOLD;
   const Z::Point w{(v.x-k*y)/q,y};
   if(!Z::same(w,p))return Result::HOLD;
   r.restored[j].p[i]=w;
  }
  if(area2(r.parallelogram[j])!=q*q*area2(canonical[j]))return Result::HOLD;
 }
 if(area2(r.restored[1])!=2*area2(r.restored[0])||
  area2(r.restored[2])!=4*area2(r.restored[0]))return Result::HOLD;
 out=r;return Result::PASS;
}
inline constexpr bool JIG_TRIG_CALIBRATED=false,ACCEPTED=false,RELEASE_HOLD=true;
}
