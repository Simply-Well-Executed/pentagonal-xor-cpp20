/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_SOUND_R01.hpp"
namespace SWE::BIOFIZZ::MATH_DYNAMIC_RAYCASINGS_R01 {
namespace D=MATH_SOUND_R01;using W=D::W;using U=D::U;
inline constexpr U MAX_PRINE=61ULL;
constexpr bool prine(U p) noexcept {
 if(p<2ULL||p>MAX_PRINE)return false;
 for(U d=2ULL;d<=p/d;++d)if(p%d==0ULL)return false;
 return true;
}
struct Pair {U direct{},shadow{};};
struct Pattern {U p{},stride{},start{},count{},unique_mask{},unique_count{};Pair pairs[MAX_PRINE]{};};
constexpr bool pattern(U p,U stride,U start,U count,Pattern& out) noexcept {
 if(!prine(p)||!stride||stride>=p||start>=p||!count||count>p)return false;
 Pattern w{};w.p=p;w.stride=stride;w.start=start;w.count=count;
 for(U i=0ULL;i<count;++i){
  const U r=(start+i*stride)%p,s=p-1ULL-r;
  w.pairs[i]={r,s};w.unique_mask|=(1ULL<<r)|(1ULL<<s);
 }
 for(U i=0ULL;i<p;++i)if(w.unique_mask&(1ULL<<i))++w.unique_count;
 out=w;return true;
}
struct Point {W x{},y{},z{};};
struct Box {Point low{},high{};};
constexpr bool coordinate(W v) noexcept{return v>=-4096LL&&v<=4096LL;}
constexpr bool valid(Point p) noexcept{return coordinate(p.x)&&coordinate(p.y)&&coordinate(p.z);}
constexpr bool valid(Box b) noexcept{return valid(b.low)&&valid(b.high)&&b.low.x<b.high.x&&b.low.y<b.high.y&&b.low.z<b.high.z;}
struct Ratio {W n{},d{1LL};};
constexpr bool less(Ratio a,Ratio b) noexcept{return a.n*b.d<b.n*a.d;}
struct Segment {Point from{},to{};};
struct Intersection {bool blocked{};Ratio enter{},exit{1LL,1LL};};
// Closed AABB proxy, inclusive tangency and segment endpoints. Exact rational
// slab comparison: differences <=8192, positive denominators <=8192.
constexpr bool intersect(Segment s,Box box,Intersection& out) noexcept {
 if(!valid(s.from)||!valid(s.to)||!valid(box)||
 (s.from.x==s.to.x&&s.from.y==s.to.y&&s.from.z==s.to.z))return false;
 const W a[3]={s.from.x,s.from.y,s.from.z},b[3]={s.to.x,s.to.y,s.to.z},
 lo[3]={box.low.x,box.low.y,box.low.z},hi[3]={box.high.x,box.high.y,box.high.z};
 Intersection w{};
 for(U i=0ULL;i<3ULL;++i){
  const W d=b[i]-a[i];
  if(!d){if(a[i]<lo[i]||a[i]>hi[i]){out=w;return true;}continue;}
  const Ratio l=d>0LL?Ratio{lo[i]-a[i],d}:Ratio{a[i]-hi[i],-d},
              h=d>0LL?Ratio{hi[i]-a[i],d}:Ratio{a[i]-lo[i],-d};
  if(less(w.enter,l))w.enter=l;
  if(less(h,w.exit))w.exit=h;
  if(less(w.exit,w.enter)){out=w;return true;}
 }
 w.blocked=true;out=w;return true;
}
// Signed DOBE reflection, exact magnitude-square comparison via original h,l.
struct Reflection {D::Vector direct{},shadow{};W magnitude{};};
constexpr bool reflect(W h,W l,Reflection& out) noexcept {
 Reflection w{};
 if(!D::spatial(h,l,w.direct))return false;
 if(!D::spatial(-h,l,w.shadow))return false;
 w.magnitude=h*h+l*l;out=w;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
