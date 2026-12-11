// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MODEL_SET_SCENE.hpp"
namespace SWE::PHYSICS_LAB::GEOMTRY::SUPERPLEX {
namespace S=::GLONASS::MODEL_SET_SCENE;
using I=S::I;using U=S::U;
using MESH=NEVERSTARGON;
inline constexpr unsigned FACES=5,VERTICES=5,TRIANGLES=6,LAYERS=2,STAGES=5;
inline constexpr I PITCH_RADIANS=-33,YAW_DEGREES=3,D=1000000;
// Frozen approximate trig samples, nearest millionth. Not exact trigonometry.
inline constexpr I CP=-13277,SP=-999912,CY=998630,SY=52336;
enum class STAGE { OUTER,INNER,COMPOSE,PITCH,YAW };
inline constexpr STAGE ORDER[STAGES]={STAGE::OUTER,STAGE::INNER,STAGE::COMPOSE,STAGE::PITCH,STAGE::YAW};
struct POINT { I x{},y{},z{}; };
struct LAYER { U id{}; POINT source[VERTICES]{},world[VERTICES]{}; };
struct FUSION { S::PAIR first[VERTICES][3]{},second[VERTICES][3]{}; bool valid=false; };
struct MODEL { LAYER outer{},inner{}; FUSION fungal_fusion_squared{}; bool valid=false; };
// Source units: scale outer=4 and inner=2 about a shared interior point.
// Canonical z=0 base, apex z=1; common pivot z=1/4 in canonical units.
constexpr POINT SOURCE(unsigned i,I scale) noexcept {
 auto p=MESH::VERTICES[i];return {4*scale*p.x,4*scale*p.y,scale*(4*p.z-1)};
}
// Pitch about X, then yaw about Z; local south is -Y. Yaw is a +3 degree
// right-handed offset from the supplied reference, not geographic navigation.
// Keep common denominator D^2; no division/truncation of output coordinates.
constexpr POINT ROTATE(POINT p) noexcept {
 I v=CP*p.y-SP*p.z,w=SP*p.y+CP*p.z;
 return {CY*p.x*D-SY*v,SY*p.x*D+CY*v,w*D};
}
constexpr I AXIS(POINT p,unsigned j) noexcept {return j==0?p.x:j==1?p.y:p.z;}
constexpr MODEL BUILD() noexcept {
 MODEL m{};m.outer.id=1;m.inner.id=2;
 for(unsigned i=0;i<VERTICES;++i){
  auto a=SOURCE(i,4),b=SOURCE(i,2);
  m.outer.source[i]=a;m.inner.source[i]=b;
  m.outer.world[i]=ROTATE(a);m.inner.world[i]=ROTATE(b);
  for(unsigned j=0;j<3;++j){
   auto p=S::FUSION(AXIS(a,j),AXIS(b,j));
   auto q=S::FUSION(p.midpoint,p.residual);
   if(!p.valid||!q.valid)return {};
   m.fungal_fusion_squared.first[i][j]=p;
   m.fungal_fusion_squared.second[i][j]=q;
  }
 }
 m.fungal_fusion_squared.valid=true;m.valid=MESH::VALID();return m;
}
constexpr bool VERIFY(const MODEL& m) noexcept {
 if(!m.valid||!m.fungal_fusion_squared.valid||m.outer.id!=1||m.inner.id!=2)return false;
 for(unsigned i=0;i<VERTICES;++i)for(unsigned j=0;j<3;++j){
  auto a=SOURCE(i,4),b=SOURCE(i,2);
  auto p=m.fungal_fusion_squared.first[i][j],q=m.fungal_fusion_squared.second[i][j];
  auto recovered=S::UNFOLD(q),original=S::UNFOLD(p);
  if(!recovered.valid||!original.valid||recovered.left!=p.midpoint||recovered.right!=p.residual||
    original.left!=AXIS(a,j)||original.right!=AXIS(b,j)||
    AXIS(m.outer.source[i],j)!=AXIS(a,j)||AXIS(m.inner.source[i],j)!=AXIS(b,j)||
    AXIS(m.outer.world[i],j)!=AXIS(ROTATE(a),j)||AXIS(m.inner.world[i],j)!=AXIS(ROTATE(b),j))return false;
 }
 return true;
}
constexpr bool FIXTURES() noexcept {
 auto m=BUILD();if(!VERIFY(m)||MESH::FACES[0].count!=4||MESH::SIX_VOLUME()!=8)return false;
 for(unsigned i=1;i<FACES;++i)if(MESH::FACES[i].count!=3)return false;
 for(unsigned i=0;i<VERTICES;++i)for(unsigned j=0;j<3;++j)
  if(AXIS(m.outer.world[i],j)!=2*AXIS(m.inner.world[i],j))return false;
 m.outer.world[0].x++;if(VERIFY(m))return false;
 m=BUILD();m.fungal_fusion_squared.second[0][0].midpoint++;return !VERIFY(m);
}
static_assert(FIXTURES());
}
