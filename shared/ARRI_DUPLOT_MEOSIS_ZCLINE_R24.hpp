/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ARRI_DEDUPLEX_SNR_R23.hpp"
// Reversible mathematical display only; a drawing is not an access boundary.
namespace SWE::ARRI_DUPLOT_MEOSIS_ZCLINE_R24 {
namespace D=ARRI_DEDUPLEX_SNR_R23;
namespace B=D::B;
using I=D::I;using Result=D::Result;
inline constexpr I radius=1024,extent=20;
struct Point {I x{},y{};};
constexpr bool same(Point a,Point b) noexcept {return a.x==b.x&&a.y==b.y;}
constexpr bool contained(Point p) noexcept {
 constexpr I r=radius-extent;
 return p.x>=-r&&p.x<=r&&p.y>=-r&&p.y<=r&&p.x*p.x+p.y*p.y<=r*r;
}
constexpr bool duplot(Point p,Point& out) noexcept {
 if(!contained(p))return false;
 out={-p.x,p.y};return true;
}
// Bond two representations of the same canonical identity. Inverse
// reflection reconciles coordinates; no source records are merged.
struct Mark {unsigned id{},parent=B::none;Point point{};};
constexpr bool meosis(const Mark& a,const Mark& b,Mark& out) noexcept {
 Point back{};
 if(!a.id||a.id>=B::capacity||a.id!=b.id||a.parent!=b.parent||
 !contained(a.point)||!duplot(b.point,back)||!same(a.point,back))return false;
 out=a;return true;
}
constexpr bool zcline(unsigned depth,unsigned address,unsigned cap,Point& out) noexcept {
 if(cap>B::max_depth||depth>cap)return false;
 const unsigned width=1u<<depth;
 if(address>=width)return false;
 Point z{(2*static_cast<I>(address)+1-static_cast<I>(width))*768/static_cast<I>(width),
 cap? -512+static_cast<I>(depth)*1024/static_cast<I>(cap):0};
 if(!contained(z))return false;
 out=z;return true;
}
struct Report {D::Report projection{};unsigned count{};Mark mark[63]{};};
constexpr Result project(const B::Map& m,const D::Snapshot& s,unsigned cap,Report& out) noexcept {
 Report z{};
 const auto status=D::project(m,s,cap,z.projection);
 if(status!=Result::PASS)return status;
 bool emitted[64]{};
 unsigned covered=0;
 for(unsigned i=1;i<m.count;++i){
  const auto owner=z.projection.node[i].owner;
  if(!owner||owner>=m.count)return Result::HOLD;
  if(owner!=i){if(!emitted[owner])return Result::HOLD;continue;}
  const auto& r=m.record[i];
  Mark a{i,r.parent,{}},b=a,bond{};
  if(i==1){if(r.parent!=B::none)return Result::HOLD;}
  else if(r.parent>=i||!emitted[r.parent])return Result::HOLD;
  if(!zcline(r.depth,r.address,cap,a.point)||!duplot(a.point,b.point))return Result::HOLD;
  // The full reflected glyph fits as well as the original.
  if(!meosis(a,b,bond))return Result::HOLD;
  z.mark[z.count++]=bond;emitted[i]=true;
  covered+=z.projection.stub[i].identities;
 }
 if(z.count!=z.projection.visible||covered!=z.projection.identities)return Result::HOLD;
 out=z;return Result::PASS;
}
// Straight links between contained marks fit in the inset disk by convexity.
// Glyph radius and link half-width <=extent are the renderer contract.
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
