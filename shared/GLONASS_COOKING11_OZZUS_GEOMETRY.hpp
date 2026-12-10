/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_COOKING11_OZZUS.hpp"
#include "GLONASS_COOKING11_LONGAS.hpp"
#include "GLONASS_JEWELAJEWLA.hpp"
namespace GLONASS::COOKING11::OZZUS::GEOMETRY {
namespace O=::GLONASS::COOKING11::OZZUS;
namespace Q=::GLONASS::QUARTZE::JEWELAJEWLA;
namespace L=::GLONASS::COOKING11::LONGAS;
using U=O::K::U;
using I=long long;
inline constexpr Q::POINT vertices[5]={{0,0,0},{2,0,0},{2,2,0},{0,2,0},{1,1,2}};
struct FACE {unsigned count;unsigned v[4];};
inline constexpr FACE faces[5]={{4,{0,3,2,1}},{3,{0,1,4,0}},{3,{1,2,4,0}},{3,{2,3,4,0}},{3,{3,0,4,0}}};
constexpr I DET(Q::POINT a,Q::POINT b,Q::POINT c) noexcept {
 return I(a.x)*(I(b.y)*I(c.z)-I(b.z)*I(c.y))
 -I(a.y)*(I(b.x)*I(c.z)-I(b.z)*I(c.x))
 +I(a.z)*(I(b.x)*I(c.y)-I(b.y)*I(c.x));
}
constexpr bool TOPOLOGY() noexcept {
 unsigned edge[5][5]{};I volume6=0;
 for(const auto& f:faces){
  if(f.count<3||f.count>4)return false;
  for(unsigned i=0;i<f.count;++i){
   const auto a=f.v[i],b=f.v[(i+1)%f.count];
   if(a>=5||b>=5||a==b||++edge[a][b]!=1)return false;
  }
  for(unsigned i=1;i+1<f.count;++i)volume6+=DET(vertices[f.v[0]],vertices[f.v[i]],vertices[f.v[i+1]]);
 }
 unsigned count=0;
 for(unsigned i=0;i<5;++i)for(unsigned j=i+1;j<5;++j){
  if(edge[i][j]!=edge[j][i])return false;
  count+=edge[i][j];
 }
 return count==8&&volume6==16;
}
static_assert(TOPOLOGY());
struct POINT5 {Q::POINT xyz{};O::G::CLOCK time{};unsigned seam{};};
struct VIEW {L::RATIO u{},v{};U depth{},index{};O::G::CLOCK time{};unsigned seam{};bool valid{};};
constexpr bool SAME(L::RATIO a,L::RATIO b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr VIEW PROJECT(POINT5 p) noexcept {
 VIEW v{};
 if(p.seam>O::N||p.time.tock>=100||!Q::INDEX(p.xyz,v.index))return {};
 const L::RATIO scale{O::N,O::N+p.seam};
 const auto a=L::TRANSFER({2*p.xyz.x+p.xyz.z,1},scale);
 const auto b=L::TRANSFER({2*p.xyz.y+p.xyz.z,1},scale);
 if(a.status!=O::K::STATUS::PASS||b.status!=O::K::STATUS::PASS)return {};
 return {a.value,b.value,p.xyz.z,v.index,p.time,p.seam,true};
}
// Recover by exact inverse of the bounded rational projection.
// The index is redundant and checked, never used to hide a failed inverse.
constexpr bool AXIS(L::RATIO r,unsigned seam,U z,U& out) noexcept {
 if(!r.d||r.n>3*Q::EDGE*O::N||r.d>2*O::N||z>=Q::EDGE)return false;
 const U n=r.n*(O::N+seam),d=r.d*O::N;
 if(n%d)return false;
 const U a=n/d;if(a<z||(a-z)%2)return false;
 out=(a-z)/2;return out<Q::EDGE;
}
constexpr bool UNPROJECT(const VIEW& v,POINT5& out) noexcept {
 if(!v.valid||v.seam>O::N||v.time.tock>=100)return false;
 POINT5 p{{0,0,v.depth},v.time,v.seam};
 if(!AXIS(v.u,v.seam,v.depth,p.xyz.x)||!AXIS(v.v,v.seam,v.depth,p.xyz.y))return false;
 U index{};if(!Q::INDEX(p.xyz,index)||index!=v.index)return false;
 const auto canonical=PROJECT(p);
 if(!canonical.valid||!SAME(canonical.u,v.u)||!SAME(canonical.v,v.v))return false;
 out=p;return true;
}
constexpr bool BIND(const VIEW& v,const O::STATE& s,const O::J::RECORD& expected,O::K::BINDING b) noexcept {
 POINT5 p{};return O::VERIFY(s,expected,b)&&UNPROJECT(v,p)&&p.seam==s.seam&&O::SAME_CLOCK(p.time,s.clock);
}
constexpr bool FIXTURES() noexcept {
 for(unsigned seam=0;seam<=O::N;++seam)for(auto xyz:vertices){
  POINT5 p{xyz,{3,36,true},seam},q{};const auto v=PROJECT(p);
  if(!UNPROJECT(v,q)||q.xyz.x!=xyz.x||q.xyz.y!=xyz.y||q.xyz.z!=xyz.z||
   q.seam!=seam||!O::SAME_CLOCK(q.time,p.time))return false;
 }
 const auto apex=PROJECT({vertices[4],{3,36,true},56});
 if(!SAME(apex.u,{452,169})||!SAME(apex.v,{452,169}))return false;
 auto bad=apex;bad.index++;POINT5 q{};if(UNPROJECT(bad,q))return false;
 bad=apex;bad.u={904,338};if(UNPROJECT(bad,q))return false;
 return !PROJECT({{Q::EDGE,0,0},{},0}).valid;
}
static_assert(FIXTURES());
inline constexpr bool RELEASE_HOLD=true;
}
