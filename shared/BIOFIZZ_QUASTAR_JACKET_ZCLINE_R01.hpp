/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_QUASTAR_WATTAGE_PROJECTION_R02.hpp"
namespace SWE::BIOFIZZ::QUASTAR_JACKET_ZCLINE_R01 {
namespace E=QUASTAR_WATTAGE_PROJECTION_R02;
namespace B=E::B;namespace P=B::P;
using W=E::W;using U=E::U;
inline constexpr U PORTS=48ULL;
inline constexpr W LIMIT_UM=1000000LL,T_LIMIT=1000LL;
inline constexpr U TORQ_RGB=0xFFFF00ULL;
inline constexpr char TORQ_LABEL[]="TORQ / TORQUE";
struct XY { W x{},y{}; };
struct Jacket { W x{},y{},z{},width{},height{},depth{}; U source{}; };
struct Port { U id{},source{}; XY face{},mid{},asic{}; };
struct Frame {
 U source{},cycle{}; W width{},height{},depth{};
 Jacket jacket{};Port ports[PORTS]{};
};
constexpr bool positive(W x) noexcept {return x>0LL&&x<=LIMIT_UM;}
constexpr bool same(XY a,XY b) noexcept {return a.x==b.x&&a.y==b.y;}
constexpr bool inside(XY p,W width,W height) noexcept {
 return p.x>=0LL&&p.x<=width&&p.y>=0LL&&p.y<=height;
}
constexpr bool valid_jacket(const Frame& f) noexcept {
 const auto& j=f.jacket;
 return f.source&&f.cycle&&positive(f.width)&&positive(f.height)&&positive(f.depth)&&
 j.source&&positive(j.width)&&positive(j.height)&&positive(j.depth)&&
 j.x>=0LL&&j.y>=0LL&&j.z>0LL&&j.x<=f.width&&j.y<=f.height&&j.z<=f.depth&&
 j.width<=f.width-j.x&&j.height<=f.height-j.y&&j.depth<=f.depth-j.z;
}
struct Quadratic {W a{},b{},c{};};
struct Curve {Quadratic x{},y{};};
// t=0,1/2,1: retained face, middle, jacket reference samples.
// Ordinary quadratic; not a replacement for OMEGA/THETA local PARABOLA.
constexpr bool fit(const Port& p,W width,W height,Curve& out) noexcept {
 if(!positive(width)||!positive(height)||!inside(p.face,width,height)||
    !inside(p.mid,width,height)||!inside(p.asic,width,height))return false;
 // Doubled Bernstein control point. Sufficient enclosure condition.
 const W cx=4LL*p.mid.x-p.face.x-p.asic.x,cy=4LL*p.mid.y-p.face.y-p.asic.y;
 if(cx<0LL||cx>2LL*width||cy<0LL||cy>2LL*height)return false;
 const auto axis=[](W s,W m,W e) constexpr noexcept -> Quadratic {
  return {2LL*(s+e-2LL*m),4LL*m-3LL*s-e,s};
 };
 out={axis(p.face.x,p.mid.x,p.asic.x),axis(p.face.y,p.mid.y,p.asic.y)};
 return true;
}
struct Sample {E::J::Ratio x_um{},y_um{};};
constexpr bool bounded(Quadratic q) noexcept {
 return q.a>=-4LL*LIMIT_UM&&q.a<=4LL*LIMIT_UM&&
 q.b>=-4LL*LIMIT_UM&&q.b<=4LL*LIMIT_UM&&q.c>=0LL&&q.c<=LIMIT_UM;
}
constexpr bool sample(Curve c,W n,W d,Sample& out) noexcept {
 if(d<1LL||d>T_LIMIT||n<0LL||n>d||!bounded(c.x)||!bounded(c.y))return false;
 const W den=d*d;
 out={{c.x.a*n*n+c.x.b*n*d+c.x.c*den,den},
      {c.y.a*n*n+c.y.b*n*d+c.y.c*den,den}};
 return true;
}
constexpr bool valid(const Frame& f) noexcept {
 if(!valid_jacket(f))return false;
 const auto& j=f.jacket;
 for(U i=0ULL;i<PORTS;++i){
  const auto& p=f.ports[i];Curve c{};
  if(p.id!=i+1ULL||!p.source||!fit(p,f.width,f.height,c)||
   p.asic.x<j.x||p.asic.x>j.x+j.width||p.asic.y<j.y||p.asic.y>j.y+j.height)return false;
  for(U k=0ULL;k<i;++k)
   if(p.source==f.ports[k].source||same(p.face,f.ports[k].face))return false;
 }
 return true;
}
// Explicit one-PLANQUE scope, not a Z operation on the raw PLANQS count.
struct PlanqueScope { B::Denomination denomination{}; U frame_source{},cycle{}; };
constexpr bool scope(const PlanqueScope& s,const Frame& f) noexcept {
 P::Planqs p{};
 return s.frame_source==f.source&&s.cycle==f.cycle&&
 B::recover(s.denomination,p)&&p.n==B::PLANQS_PER_PLANQUE*p.d;
}
struct ZWitness {PlanqueScope scope{}; W faceplate_to_jacket_um{}; U measurement_source{};};
constexpr bool zcline(const PlanqueScope& s,const Frame& f,ZWitness& out) noexcept {
 if(!valid(f)||!scope(s,f))return false;
 out={s,f.jacket.z,f.jacket.source};return true;
}
// TORQ local PiPi: two X mirrors. Preserve y, z, dimensions, IDs and sources.
constexpr bool mirror(const Frame& f,Frame& out) noexcept {
 if(!valid(f))return false;
 Frame m=f;m.jacket.x=f.width-f.jacket.x-f.jacket.width;
 for(U i=0ULL;i<PORTS;++i){
  auto& p=m.ports[i];p.face.x=f.width-p.face.x;
  p.mid.x=f.width-p.mid.x;p.asic.x=f.width-p.asic.x;
 }
 if(!valid(m))return false;out=m;return true;
}
constexpr bool same_frame(const Frame& a,const Frame& b) noexcept {
 const auto& x=a.jacket;const auto& y=b.jacket;
 if(a.source!=b.source||a.cycle!=b.cycle||a.width!=b.width||a.height!=b.height||a.depth!=b.depth||
 x.x!=y.x||x.y!=y.y||x.z!=y.z||x.width!=y.width||x.height!=y.height||x.depth!=y.depth||x.source!=y.source)return false;
 for(U i=0ULL;i<PORTS;++i){
  const auto& p=a.ports[i];const auto& q=b.ports[i];
  if(p.id!=q.id||p.source!=q.source||!same(p.face,q.face)||!same(p.mid,q.mid)||!same(p.asic,q.asic))return false;
 }
 return true;
}
struct PiPi {U observation_source{},rgb{}; bool restored{};};
constexpr bool pipi(const Frame& f,const Frame& opposite,U observed_source,PiPi& out) noexcept {
 if(!observed_source||observed_source==f.source)return false;
 Frame m{},back{};
 if(!mirror(f,m)||!same_frame(m,opposite)||!mirror(opposite,back)||!same_frame(f,back))return false;
 out={observed_source,TORQ_RGB,true};return true;
}
struct Geometry {Frame source{},opposite{};ZWitness z{};PiPi torq{};Curve xy[PORTS]{};};
constexpr bool evaluate(const PlanqueScope& s,const Frame& f,const Frame& opposite,U observed_source,Geometry& out) noexcept {
 Geometry g{};
 if(!zcline(s,f,g.z)||!pipi(f,opposite,observed_source,g.torq))return false;
 for(U i=0ULL;i<PORTS;++i)if(!fit(f.ports[i],f.width,f.height,g.xy[i]))return false;
 g.source=f;g.opposite=opposite;out=g;return true;
}
struct Integrated {E::Witness physics{};Geometry geometry{};};
constexpr bool bind(const B::A::Journal& j,const E::Request& request,const PlanqueScope& s,
 const Frame& f,const Frame& opposite,U observed_source,Integrated& out) noexcept {
 Integrated r{};
 if(f.cycle!=request.frequency.cycle||!E::evaluate(j,request,r.physics)||
    !evaluate(s,f,opposite,observed_source,r.geometry))return false;
 const auto& d=r.physics.decibelles.after;
 if(s.denomination.planqs.n!=d.planqs.n||s.denomination.planqs.d!=d.planqs.d)return false;
 out=r;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_MINIMUM_PROVED=false,
 ASIC_LAYOUT_QUALIFIED=false,OPTICAL_CALIBRATED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
