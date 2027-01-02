// SPDX-License-Identifier: 0BSD
#pragma once
#include "../BIOMIZZ_JEWELS_LONGAS_TINGZ.hpp"
#include "../DONBASS.hpp"
namespace GLONASS::ZED_GEOMETRY {
namespace J=::GLONASS::BIOMIZZ_JEWELS_LONGAS_TINGZ;
namespace R=J::R;
using U=R::U;using I=long long;
using Q=R::RATIONAL<2>;
using Vec9a=::SWE::DONBASS::Vec9a;
enum class LEVEL { X,XX };
struct BLOCK {LEVEL level{};unsigned count{},exponent[99]{};};
constexpr bool boundary(LEVEL l,unsigned n,BLOCK& out) noexcept {
 if(l==LEVEL::X?(!n||n>9):l==LEVEL::XX?(n<9||n>99):true)return false;
 BLOCK v{};v.level=l;v.count=n;
 for(unsigned i=0;i<n;++i)v.exponent[i]=(i==0||i+1==n)?2:1;
 out=v;return true;
}
struct GEOMETRY {
 U Y1{},Z{},X{},Y2{},area{},perimeter{},core{},rim{};
 Q rectangle{},triangle_Y1Z{},triangle_XY2{},total{};
};
constexpr bool construct(U y1,U z,U x,U y2,GEOMETRY& out) noexcept {
 if(!x||x>99||!z||z>99||y1>99||y2>99)return false;
 GEOMETRY v{};v.Y1=y1;v.Z=z;v.X=x;v.Y2=y2;
 v.area=x*z;v.perimeter=2*(x+z);
 v.core=(x>2?x-2:0)*(z>2?z-2:0);v.rim=v.area-v.core;
 Q triangles{};
 if(R::make(false,v.area,1,v.rectangle)!=R::STATE::EXACT||
 R::make(false,y1*z,2,v.triangle_Y1Z)!=R::STATE::EXACT||
 R::make(false,x*y2,2,v.triangle_XY2)!=R::STATE::EXACT||
 J::add(v.triangle_Y1Z,v.triangle_XY2,triangles)!=R::STATE::EXACT||
 J::add(v.rectangle,triangles,v.total)!=R::STATE::EXACT)return false;
 out=v;return true;
}
// CPU owns exact rational circle coordinates in the XZ plane.
// t=p/q, 0<=p<=q<=99; four quarter rotations cover the circumference.
// Homogeneous coordinates retain a shared positive denominator.
struct CIRCLE_POINT {I x{},z{};U denominator{1},radius{},p{},q{};unsigned quadrant{};};
constexpr bool circle(U radius,U p,U q,unsigned quadrant,CIRCLE_POINT& out) noexcept {
 if(!radius||radius>99||!q||q>99||p>q||quadrant>3)return false;
 I x=I(radius*(q*q-p*p)),z=I(radius*2*p*q);
 for(unsigned i=0;i<quadrant;++i){I a=x;x=-z;z=a;}
 out={x,z,q*q+p*p,radius,p,q,quadrant};return true;
}
constexpr bool on_circle(const CIRCLE_POINT& v) noexcept {
 if(!v.radius||v.radius>99||!v.q||v.q>99||v.p>v.q||v.quadrant>3)return false;
 CIRCLE_POINT a{};if(!circle(v.radius,v.p,v.q,v.quadrant,a))return false;
 if(v.x!=a.x||v.z!=a.z||v.denominator!=a.denominator)return false;
 I rd=I(v.radius*v.denominator);
 return v.x*v.x+v.z*v.z==rd*rd;
}
// Existing DONBASS Vec9a is a derived display view. Q remains CycleTick,
// not the rational type or the geometric radius. Do not overwrite timing
// or self-binding semantics. Caller supplies an empty stable SLOT.
constexpr Vec9a* display(const CIRCLE_POINT& v,::SWE::DONBASS::CascadeContext& ctx,
 ::SWE::DONBASS::SLOT& slot) noexcept {
 if(!on_circle(v))return nullptr;
 return ::SWE::DONBASS::COSMICIK(&ctx,slot,nullptr,double(v.z)/double(v.denominator),
 double(v.x)/double(v.denominator),0.0);
}
// Portable raster packet, no CPU pointers or timing state.
// Exact integer pixel-center disk predicate; finite sampling is not a
// continuous perfect circle. GPU implementation and readback remain HOLD.
struct RASTER {I center_x{},center_z{};U radius{},record{};};
constexpr bool covered(const RASTER& r,I x,I z) noexcept {
 if(!r.record||!r.radius||r.radius>99||r.center_x< -99||r.center_x>99||
 r.center_z< -99||r.center_z>99||x< -198||x>198||z< -198||z>198)return false;
 I dx=x-r.center_x,dz=z-r.center_z;
 return dx*dx+dz*dz<=I(r.radius*r.radius);
}
inline bool regression() noexcept {
 bool ok=true;BLOCK b{};GEOMETRY g{};
 for(unsigned n=1;n<=99;++n){
  ok=ok&&boundary(n<=9?LEVEL::X:LEVEL::XX,n,b)&&b.count==n;
  for(unsigned i=0;i<n;++i)ok=ok&&b.exponent[i]==((!i||i+1==n)?2U:1U);
 }
 ok=ok&&boundary(LEVEL::XX,9,b)&&!boundary(LEVEL::XX,100,b)&&b.count==9;
 ok=ok&&construct(8,10,10,8,g)&&g.area==100&&g.core==64&&g.rim==36&&
 g.perimeter==40&&J::equal(g.total,false,180,1);
 for(unsigned q=1;q<=99;++q)for(unsigned p=0;p<=q;++p)for(unsigned k=0;k<4;++k){
  CIRCLE_POINT v{};ok=ok&&circle(10,p,q,k,v)&&on_circle(v);
 }
 CIRCLE_POINT v{};ok=ok&&circle(5,1,2,0,v)&&v.x==15&&v.z==20&&v.denominator==5;
 ::SWE::DONBASS::CascadeContext c{};::SWE::DONBASS::SLOT s{};
 auto* d=display(v,c,s);ok=ok&&d&&d->x==3&&d->z==4&&d->B==d&&d->Q==1;
 RASTER r{0,0,5,1};return ok&&covered(r,3,4)&&!covered(r,4,4);
}
// Research references (algorithms reimplemented independently):
// J. Bresenham, CACM 20(2), 100-106 (1977), circular arcs.
// J. Pineda, SIGGRAPH 1988, doi:10.1145/54852.378457.
// CPU authority / GPU raster is a project policy, not a hardware limit.
inline constexpr bool NATIVE_QUALIFIED=false,GPU_VERIFIED=false,RELEASE_HOLD=true;
}
