// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_AVIATOR.hpp"
#include "../OPTIMAL_TIMELINE.hpp"
namespace GLONASS::PIPELINE::ZIPPER23D {
namespace A=GLONASS::AVIATOR;
namespace R=GLONASS::RETURN_07;
namespace T=DAVINCI::OPTIMAL::TIMELINE;
using I=A::I;using U=A::U;
using VECTOR64=R::JEWEL;
using VECTOR464=A::VECTOR464;
enum class MODE:unsigned { TOPDOWN=1,ISOMETRIC_STYLE,SIDE };
struct CAMERA { MODE mode=MODE::ISOMETRIC_STYLE;unsigned quarter_turn{};bool preserve_world=true; };
constexpr bool VALID(CAMERA c) noexcept {
 return c.preserve_world&&c.quarter_turn<4&&
 (c.mode==MODE::TOPDOWN||c.mode==MODE::ISOMETRIC_STYLE||c.mode==MODE::SIDE);
}
struct WORLD { VECTOR464 point{};U identity{},revision{};bool valid=false; };
constexpr WORLD LIFT(VECTOR64 xyz,I w,U identity,U revision) noexcept {
 VECTOR464 p{{xyz.axis[0],xyz.axis[1],xyz.axis[2],w}};
 if(!identity||!R::bounded(xyz)||!A::VALID(p))return {};
 return {p,identity,revision,true};
}
struct VIEW { I u{},v{},depth{},w{};CAMERA camera{};U identity{},revision{};bool valid=false; };
constexpr VIEW PROJECT(const WORLD& world,CAMERA c) noexcept {
 if(!world.valid||!world.identity||!A::VALID(world.point)||!VALID(c))return {};
 auto p=world.point;
 for(unsigned i=0;i<c.quarter_turn;++i)if(!A::TURN(p,A::MANEUVER::YAW))return {};
 I x=p.axis[0],y=p.axis[1],z=p.axis[2];
 VIEW v{0,0,0,p.axis[3],c,world.identity,world.revision,true};
 switch(c.mode){
 case MODE::TOPDOWN:v.u=x;v.v=y;v.depth=z;break;
 case MODE::ISOMETRIC_STYLE:v.u=2*(x-y);v.v=x+y-2*z;v.depth=x+y+2*z;break;
 case MODE::SIDE:v.u=x;v.v=z;v.depth=y;break;
 }
 return v;
}
// Inverse requires depth and W sidecars; 2D screen coordinates alone lose information.
constexpr WORLD UNFOLD(VIEW v) noexcept {
 if(!v.valid||!v.identity||!VALID(v.camera)||v.u<-4000000||v.u>4000000||
 v.v<-4000000||v.v>4000000||v.depth<-4000000||v.depth>4000000||
 v.w<-A::LIMIT||v.w>A::LIMIT)return {};
 I x=0,y=0,z=0;
 switch(v.camera.mode){
 case MODE::TOPDOWN:x=v.u;y=v.v;z=v.depth;break;
 case MODE::SIDE:x=v.u;y=v.depth;z=v.v;break;
 case MODE::ISOMETRIC_STYLE:
  if((v.u+v.v+v.depth)%4||(v.v+v.depth-v.u)%4||(v.depth-v.v)%4)return {};
  x=(v.u+v.v+v.depth)/4;y=(v.v+v.depth-v.u)/4;z=(v.depth-v.v)/4;break;
 }
 VECTOR464 p{{x,y,z,v.w}};
 if(!A::VALID(p))return {};
 for(unsigned i=0;i<(4-v.camera.quarter_turn)%4;++i)if(!A::TURN(p,A::MANEUVER::YAW))return {};
 return {p,v.identity,v.revision,true};
}
constexpr bool SAME(const WORLD& a,const WORLD& b) noexcept {
 if(!a.valid||!b.valid||!a.identity||a.identity!=b.identity||a.revision!=b.revision||
 !A::VALID(a.point)||!A::VALID(b.point))return false;
 for(unsigned i=0;i<4;++i)if(a.point.axis[i]!=b.point.axis[i])return false;
 return true;
}
constexpr bool COREAO(const WORLD& source,CAMERA c) noexcept {
 return SAME(source,UNFOLD(PROJECT(source,c)));
}
constexpr bool ALONZ(CAMERA& c) noexcept {
 if(!VALID(c))return false;
 c.quarter_turn=(c.quarter_turn+1)%4;return true;
}
constexpr bool OPEN(CAMERA& c) noexcept {
 if(!VALID(c)||c.mode==MODE::SIDE)return false;
 c.mode=c.mode==MODE::TOPDOWN?MODE::ISOMETRIC_STYLE:MODE::SIDE;return true;
}
constexpr bool FOLD(CAMERA& c) noexcept {
 if(!VALID(c)||c.mode==MODE::TOPDOWN)return false;
 c.mode=c.mode==MODE::SIDE?MODE::ISOMETRIC_STYLE:MODE::TOPDOWN;return true;
}
// Read-only adapter: existing OPTIMAL actor owns XYZ; caller supplies independent W.
constexpr WORLD READ(const T::SNAPSHOT& snap,I w,U identity) noexcept {
 if(!DAVINCI::DATUMODELNOFUN::VALID(snap.world)||!T::VALID(snap.clock))return {};
 return LIFT(snap.world.world.local.scene.player.POSITION,w,identity,snap.revision);
}
static_assert(COREAO(LIFT({{10,20,5}},7,1,0),{}));
}
