/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ARRI_SHADOW_R26.hpp"
// R27: full source-to-SHADOW reversible MITOSIS, offline representation only.
namespace SWE::ARRI_SHADOW_MITOSIS_R27 {
namespace R=ARRI_SHADOW_R26;namespace B=R::B;namespace D=R::D;namespace Z=R::Z;
using I=R::I;using Result=R::Result;using Point=Z::Point;
struct Bond {
 R::Identity source{},shadow{};
 unsigned parent=B::none,compact_owner{};
 R::Fraction share{};
 Point sum{},difference{}; // numerators; denominator 2*q
};
struct Report {
 B::Map map{};
 R::Report history{}; // R26 casts are historical only
 unsigned denominator{},count{},covered{},edges{};
 Bond bond[63]{};
 Point shadow_witness{}; // denominator q; one distinct donor identity
};
constexpr bool in_disk(Point p,I q) noexcept {
 const I radius=(Z::radius-Z::extent)*q;
 return p.x>=-radius&&p.x<=radius&&p.y>=-radius&&p.y<=radius&&
 p.x*p.x+p.y*p.y<=radius*radius;
}
constexpr Result run(const B::Map& m,const D::Snapshot& s,R::Fraction f,Report& out) noexcept {
 Report z{};
 const auto status=R::run(m,s,f,z.history);
 if(status!=Result::PASS)return status;
 z.map=m;z.denominator=f.d;const I q=static_cast<I>(f.d);
 const Point shadow{z.history.position.x,z.history.position.y};
 if(!in_disk(shadow,q))return Result::HOLD;
 z.shadow_witness=shadow;
 bool seen[64]{};
 for(unsigned j=0;j<z.history.prior.expanded.count;++j){
  const auto& mark=z.history.prior.expanded.mark[j];const unsigned i=mark.id;
  if(!i||i>=64||seen[i]||mark.parent!=m.record[i].parent)return Result::HOLD;
  seen[i]=true;
  const unsigned owner=z.history.prior.compact.projection.node[i].owner;
  if(!owner||owner>=64)return Result::HOLD;
  const Point source{q*mark.point.x,q*mark.point.y};
  const Point sum{source.x+shadow.x,source.y+shadow.y};
  const Point diff{source.x-shadow.x,source.y-shadow.y};
  if(!in_disk(sum,2*q)||!in_disk(diff,2*q)||
   sum.x+diff.x!=2*source.x||sum.y+diff.y!=2*source.y||
   sum.x-diff.x!=2*shadow.x||sum.y-diff.y!=2*shadow.y)return Result::HOLD;
  z.bond[z.count++]={{m.record[0].source,R::Kind::SOURCE,i},z.history.shadow,
    mark.parent,owner,{f.n,f.d*63u},sum,diff};
 }
 for(unsigned i=1;i<64;++i)if(!seen[i])return Result::HOLD;
 if(z.count!=63||z.history.tree_count!=64||z.history.tree_edges!=63)return Result::HOLD;
 z.covered=z.count+1;z.edges=z.history.tree_edges;
 out=z;return Result::PASS;
}
// Project-specific alias; does not establish standard EE terminology or timing.
using Cadence=R::Formation;
constexpr Result cadence(I fast,I slow,I standard,unsigned d,Cadence& out) noexcept {
 return R::formation(fast,slow,standard,d,out);
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
