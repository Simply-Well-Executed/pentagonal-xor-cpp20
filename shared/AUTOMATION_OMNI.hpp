// SPDX-License-Identifier: 0BSD
#pragma once
#include "AUTOMATION.hpp"
#include "BOOLEANSTAR.hpp"
#include "GLONASS_QUASER_LADDER_5D.hpp"
namespace GLONASS::AUTOMATION::OMNI_PYRAMID {
namespace A=::GLONASS::AUTOMATION;
namespace S=::swe::geometry::booleanstar;
namespace Q=::GLONASS::QUASER_LADDER;
enum class FACE:unsigned { DEG0,DEG90,DEG180,DEG270,OMNI,INVALID };
struct POINT {int x,y,z;};
inline constexpr POINT V[5]={{-1,-1,0},{1,-1,0},{1,1,0},{-1,1,0},{0,0,1}};
struct FACET {unsigned count;unsigned vertex[4];};
inline constexpr FACET F[5]={{3,{0,1,4,0}},{3,{1,2,4,0}},{3,{2,3,4,0}},{3,{3,0,4,0}},{4,{3,2,1,0}}};
constexpr bool topology() noexcept {
 unsigned incidence[5][5]{};int balance[5][5]{};
 for(const auto& f:F)for(unsigned i=0;i<f.count;++i){
  unsigned a=f.vertex[i],b=f.vertex[(i+1)%f.count];if(a>=5||b>=5||a==b)return false;
  unsigned lo=a<b?a:b,hi=a<b?b:a;++incidence[lo][hi];balance[lo][hi]+=a==lo?1:-1;
 }
 unsigned edges=0;for(unsigned a=0;a<5;++a)for(unsigned b=a+1;b<5;++b)
 if(incidence[a][b]){if(incidence[a][b]!=2||balance[a][b])return false;++edges;}
 return edges==8;
}
constexpr FACE face(A::TORQUE t) noexcept {return t.quarter_turns<4?static_cast<FACE>(t.quarter_turns):FACE::INVALID;}
struct WITNESS {FACE facet{};A::TORQUE torque{};A::MINZA::VIEW station[9]{};bool present=false;};
constexpr WITNESS build(A::TORQUE t) noexcept {
 WITNESS w{};if(t.quarter_turns>=4)return w;w.facet=face(t);w.torque=t;
 for(unsigned i=0;i<9;++i){w.station[i]=A::MINZA::view(i,t);if(!w.station[i].valid)return {};}
 w.present=true;return w;
}
constexpr bool verify(const WITNESS& w,A::TORQUE t) noexcept {
 if(!w.present||t.quarter_turns>=4||w.facet!=face(t)||w.torque.quarter_turns!=t.quarter_turns||w.torque.reverse!=t.reverse)return false;
 for(unsigned i=0;i<9;++i){auto a=w.station[i],b=A::MINZA::view(i,t);
 if(!a.valid||a.step!=b.step||a.diamond!=b.diamond||a.station!=b.station||a.boundary!=b.boundary||a.rgb!=b.rgb||
 a.point.x!=b.point.x||a.point.y!=b.point.y||a.point.z!=b.point.z)return false;}
 return true;
}
// OMNI is coverage of four separately witnessed orientations, not a fifth angle.
struct OMNI {WITNESS side[4]{};};
constexpr bool omni(const OMNI& o,bool reverse) noexcept {
 for(unsigned i=0;i<4;++i)if(!verify(o.side[i],{i,reverse}))return false;
 return true;
}
struct BOOLEANSTAR {S::OP op=S::OP::AND;S::STEP operand[4]{};};
constexpr S::RESULT evaluate(const OMNI& o,bool reverse,const BOOLEANSTAR& g) noexcept {
 if(!omni(o,reverse))return {};
 // Boolean value and evidence presence are separate. Governance tokens do not compute.
 S::STEP steps[4]{};for(unsigned i=0;i<4;++i){if(!g.operand[i].present||g.operand[i].op!=g.op)return {};steps[i]=g.operand[i];}
 return S::chain(true,steps,4).result;
}
namespace QUASERISIS {
using MESH=Q::MESH;using RECORD=Q::RECORD;
constexpr MESH geometry(unsigned dim) noexcept {return Q::geometry(dim);}
constexpr Q::STATUS build(unsigned dim,A::U source,A::U protocol,RECORD& out) noexcept {return Q::build(dim,source,protocol,out);}
}
constexpr bool fixtures() noexcept {
 if(!topology()||face({4,false})!=FACE::INVALID)return false;
 for(unsigned r=0;r<2;++r){OMNI o{};for(unsigned i=0;i<4;++i)o.side[i]=build({i,r!=0});
 if(!omni(o,r!=0)||omni(o,r==0))return false;
 BOOLEANSTAR g{};for(auto& s:g.operand)s={S::OP::AND,true,true};
 auto v=evaluate(o,r!=0,g);if(v.status!=S::STATUS::READY||!v.value)return false;
 g.operand[1].operand=false;v=evaluate(o,r!=0,g);if(v.status!=S::STATUS::READY||v.value)return false;
 g.operand[1].present=false;if(evaluate(o,r!=0,g).status!=S::STATUS::HOLD)return false;
 o.side[2].station[4].station=A::MINZA::STATION::LOOPBACK1;if(omni(o,r!=0))return false;
 }
 constexpr unsigned nv[5]={2,3,6,12,24},ne[5]={1,3,9,24,60};
 for(unsigned d=1;d<=5;++d){auto m=QUASERISIS::geometry(d);if(!m.valid||m.vertices!=nv[d-1]||m.edges!=ne[d-1])return false;}
 return !QUASERISIS::geometry(0).valid&&!QUASERISIS::geometry(6).valid;
}
static_assert(fixtures());
inline constexpr bool RELEASE_AUTHORIZED=false;
}
