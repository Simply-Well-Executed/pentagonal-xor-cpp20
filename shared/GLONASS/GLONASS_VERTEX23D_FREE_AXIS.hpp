// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_VERTEX23D_YAGI.hpp"
namespace GLONASS::VERTEX23D::YAGI::TOURING {
// Rational unit-circle parameter t=p/q. Each plane supports full circle
// via quarter turns; no approximated trigonometric functions or rounding.
struct WAVE { I p=0,q=1; unsigned quadrant=0; };
struct PHASE { I c=1,s=0,d=1; bool valid=true; };
constexpr PHASE SINOSOIDAL(WAVE w) noexcept {
 if(w.p<-4||w.p>4||w.q<1||w.q>4||w.quadrant>3)return {0,0,1,false};
 I c=w.q*w.q-w.p*w.p,s=2*w.p*w.q,d=w.q*w.q+w.p*w.p;
 for(unsigned i=0;i<w.quadrant;++i){I a=c;c=-s;s=a;}
 return {c,s,d,true};
}
constexpr PHASE COUNTERSINOIDAL(PHASE a) noexcept {
 if(!a.valid||a.d<1||a.d>32||a.c< -32||a.c>32||a.s< -32||a.s>32||
 a.c*a.c+a.s*a.s!=a.d*a.d)return {0,0,1,false};
 return {a.c,-a.s,a.d,true};
}
struct FRAME { WAVE yaw{},pitch{},roll{}; };
struct BASIS { POINT right{1,0,0},up{0,0,1},forward{0,1,0}; I denominator=1; bool valid=true; };
constexpr POINT ROTATE(POINT v,PHASE p,unsigned plane) noexcept {
 if(plane==0)return {p.c*v.x+p.s*v.y,-p.s*v.x+p.c*v.y,p.d*v.z};
 if(plane==1)return {p.d*v.x,p.c*v.y-p.s*v.z,p.s*v.y+p.c*v.z};
 return {p.c*v.x-p.s*v.z,p.d*v.y,p.s*v.x+p.c*v.z};
}
// P = pitch, B = bank, I = inclination/heading (local project convention).
// Extrinsic fixed-axis sequence: bank XZ, pitch YZ, heading XY.
constexpr BASIS BUILD(FRAME f) noexcept {
 PHASE p[3]={SINOSOIDAL(f.roll),SINOSOIDAL(f.pitch),SINOSOIDAL(f.yaw)};
 BASIS b{};
 for(unsigned i=0;i<3;++i){
  if(!p[i].valid)return {{},{},{},1,false};
  b.right=ROTATE(b.right,p[i],2-i);
  b.up=ROTATE(b.up,p[i],2-i);
  b.forward=ROTATE(b.forward,p[i],2-i);
  b.denominator*=p[i].d;
 }
 return b;
}
constexpr bool RECONCILE(BASIS b) noexcept {
 if(!b.valid||b.denominator<1||b.denominator>32768)return false;
 auto bound=[&](POINT p){return p.x>=-b.denominator&&p.x<=b.denominator&&p.y>=-b.denominator&&p.y<=b.denominator&&p.z>=-b.denominator&&p.z<=b.denominator;};
 if(!bound(b.right)||!bound(b.up)||!bound(b.forward))return false;
 I d=b.denominator*b.denominator;
 return DOT(b.right,b.right)==d&&DOT(b.up,b.up)==d&&DOT(b.forward,b.forward)==d&&
 !DOT(b.right,b.up)&&!DOT(b.right,b.forward)&&!DOT(b.up,b.forward)&&
 b.right.x*b.forward.y*b.up.z+b.right.y*b.forward.z*b.up.x+b.right.z*b.forward.x*b.up.y
 -b.right.z*b.forward.y*b.up.x-b.right.y*b.forward.x*b.up.z-b.right.x*b.forward.z*b.up.y==d*b.denominator;
}
struct CAMERA4 { CAMERA camera{}; FRAME frame{}; };
struct VIEW4 { VISIBILITY status=VISIBILITY::INVALID; I right{},up{},depth{},denominator=1; };
constexpr VIEW4 CLASSIFY(const CAMERA4& c,POINT p) noexcept {
 if(!VALID(c.camera)||!VALID(p))return {};
 auto b=BUILD(c.frame);if(!RECONCILE(b))return {};
 POINT v{p.x-c.camera.origin.x,p.y-c.camera.origin.y,p.z-c.camera.origin.z};
 I r=DOT(v,b.right),u=DOT(v,b.up),d=DOT(v,b.forward);
 I ar=r<0?-r:r,au=u<0?-u:u;
 bool inside=d>=c.camera.near_plane*b.denominator&&d<=c.camera.far_plane*b.denominator;
 if(c.camera.projection==PROJECTION::PERSPECTIVE)
  inside=inside&&ar*SCALE<=d*c.camera.horizontal&&au*SCALE<=d*c.camera.vertical;
 else inside=inside&&ar<=c.camera.horizontal*b.denominator&&au<=c.camera.vertical*b.denominator;
 return {inside?VISIBILITY::INSIDE:VISIBILITY::OUTSIDE,r,u,d,b.denominator};
}
constexpr SCREEN PROJECT(const CAMERA4& c,POINT p) noexcept {
 auto v=CLASSIFY(c,p);if(v.status!=VISIBILITY::INSIDE)return {};
 if(c.camera.projection==PROJECTION::PERSPECTIVE)
 return {{v.right*SCALE,v.depth*c.camera.horizontal},{v.up*SCALE,v.depth*c.camera.vertical},false};
 return {{v.right,c.camera.horizontal*v.denominator},{v.up,c.camera.vertical*v.denominator},false};
}
// Fixed absolute keyframes avoid cumulative rounding. RX traverses the same frames.
struct PBI { FRAME keys[32]{}; unsigned count=0,index=0; };
constexpr bool STEP(PBI& t,bool reverse) noexcept {
 if(!t.count||t.count>32||t.index>=t.count)return false;
 unsigned next=reverse?(t.index?t.index-1:t.count-1):(t.index+1)%t.count;
 if(!RECONCILE(BUILD(t.keys[next])))return false;
 t.index=next;return true;
}
static_assert(RECONCILE(BUILD({})));
static_assert(RECONCILE(BUILD({{1,2,0},{1,3,0},{-1,4,0}})));
}
