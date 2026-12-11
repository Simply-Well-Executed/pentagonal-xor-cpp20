// SPDX-License-Identifier: 0BSD
#pragma once
#include "AUTOMATION_OMNI.hpp"
#include "GLONASS_DISCIPLINE_REGISTRY_R01.hpp"
namespace GLONASS::TOTUMKHAF {
namespace A=::GLONASS::AUTOMATION;
namespace O=A::OMNI_PYRAMID;
namespace D=::GLONASS::DISCIPLINE_REGISTRY;
using U=A::U;
inline constexpr unsigned AXES=24, FAMILIES=21;
enum class ROLE { FAMILY_ROUTE, MINZA, NINZA, PING };
enum class STATUS { HOLD, EXACT, INVALID, CONTRADICTED };
struct AXIS {unsigned id{};D::FAMILY family{};ROLE role{};bool valid=false;};
constexpr AXIS axis(unsigned id) noexcept {
 if(id>=1&&id<=21)return {id,static_cast<D::FAMILY>(id-1),ROLE::FAMILY_ROUTE,true};
 if(id==22)return {id,D::FAMILY::systems_science,ROLE::MINZA,true};
 if(id==23)return {id,D::FAMILY::biology,ROLE::NINZA,true};
 if(id==24)return {id,D::FAMILY::economics,ROLE::PING,true};
 return {};
}
struct ROUTE {unsigned axis_id{};D::REF node{};U transfer{},protocol{};unsigned dimension{};A::TORQUE torque{};};
constexpr bool same(const ROUTE& a,const ROUTE& b) noexcept {
 return a.axis_id==b.axis_id&&D::same(a.node,b.node)&&a.transfer==b.transfer&&
 a.protocol==b.protocol&&a.dimension==b.dimension&&a.torque.quarter_turns==b.torque.quarter_turns&&a.torque.reverse==b.torque.reverse;
}
constexpr const D::NODE* lookup(const D::REGISTRY& r,const ROUTE& p) noexcept {
 auto a=axis(p.axis_id);
 if(!a.valid||!D::valid(r)||!D::valid(p.node)||!p.transfer||!p.protocol||
 p.dimension<1||p.dimension>5||p.torque.quarter_turns>=4)return nullptr;
 for(unsigned i=0;i<r.count;++i)if(D::same(r.node[i].identity,p.node)&&r.node[i].family==a.family)return &r.node[i];
 return nullptr;
}
// NINZA preserves separate MINZA routes. PING uses a reversible 24-slot
// permutation; this is a new adapter, not the historical 54-byte braid.
constexpr unsigned PING(unsigned slot,A::TORQUE t) noexcept {
 if(slot>=AXES||t.quarter_turns>=4)return AXES;
 unsigned k=(slot+6*t.quarter_turns)%AXES;
 return t.reverse?AXES-1-k:k;
}
constexpr unsigned UNPING(unsigned slot,A::TORQUE t) noexcept {
 if(slot>=AXES||t.quarter_turns>=4)return AXES;
 unsigned k=t.reverse?AXES-1-slot:slot;
 return (k+AXES-6*t.quarter_turns)%AXES;
}
struct RECEIPT {
 ROUTE route{};D::NODE node{};unsigned ping_slot{};
 O::WITNESS minza{};O::OMNI ninza{};O::BOOLEANSTAR gate{};
 O::QUASERISIS::RECORD quaser{};STATUS state=STATUS::HOLD;
};
// Geometry and Boolean gate are structural witnesses only, not scientific
// measurements or authenticated execution evidence.
constexpr STATUS build(const D::REGISTRY& registry,const ROUTE& p,const O::OMNI& n,
 const O::BOOLEANSTAR& gate,RECEIPT& out) noexcept {
 auto node=lookup(registry,p);if(!node)return STATUS::INVALID;
 for(const auto& side:n.side)if(!side.present)return STATUS::HOLD;
 if(!O::omni(n,p.torque.reverse))return STATUS::CONTRADICTED;
 if(gate.op!=O::S::OP::AND)return STATUS::INVALID;
 auto g=O::evaluate(n,p.torque.reverse,gate);
 if(g.status!=O::S::STATUS::READY||!g.value)return STATUS::HOLD;
 RECEIPT w{};w.route=p;w.node=*node;w.ping_slot=PING(p.axis_id-1,p.torque);
 w.minza=n.side[p.torque.quarter_turns];w.ninza=n;w.gate=gate;
 if(O::QUASERISIS::build(p.dimension,p.node.record,p.protocol,w.quaser)!=O::Q::STATUS::EXACT)return STATUS::HOLD;
 w.state=STATUS::EXACT;out=w;return STATUS::EXACT;
}
constexpr bool same_quaser(const O::QUASERISIS::RECORD& a,const O::QUASERISIS::RECORD& b) noexcept {
 if(a.state!=b.state||a.source!=b.source||a.protocol!=b.protocol||a.mesh.valid!=b.mesh.valid||
 a.mesh.dim!=b.mesh.dim||a.mesh.vertices!=b.mesh.vertices||a.mesh.edges!=b.mesh.edges)return false;
 for(unsigned i=0;i<b.mesh.vertices;++i)for(unsigned j=0;j<b.mesh.dim;++j){
  if(a.mesh.point[i].axis[j]!=b.mesh.point[i].axis[j])return false;
  const auto& x=a.coordinate[i][j];const auto& y=b.coordinate[i][j];
  if(!O::Q::R::VALID(x)||x.exact.numerator!=y.exact.numerator||x.exact.denominator!=y.exact.denominator||
   x.exact.negative!=y.exact.negative||x.unit!=y.unit||x.kind!=y.kind||x.source_id!=y.source_id||
   x.protocol_id!=y.protocol_id||x.uncertainty_id!=y.uncertainty_id||x.calibration_id!=y.calibration_id)return false;
  for(unsigned k=0;k<7;++k)if(x.dimension.exponent[k]!=y.dimension.exponent[k])return false;
 }
 for(unsigned i=0;i<b.mesh.edges;++i)if(a.mesh.edge[i].a!=b.mesh.edge[i].a||a.mesh.edge[i].b!=b.mesh.edge[i].b)return false;
 return true;
}
constexpr STATUS recover(const RECEIPT& w,const D::REGISTRY& registry,const ROUTE& expected,
 const O::OMNI& n,const O::BOOLEANSTAR& gate,ROUTE& out) noexcept {
 RECEIPT e{};auto s=build(registry,expected,n,gate,e);if(s!=STATUS::EXACT)return s;
 if(w.state!=STATUS::EXACT||!same(w.route,expected)||!D::same(w.node,e.node)||
 w.ping_slot!=e.ping_slot||UNPING(w.ping_slot,expected.torque)!=expected.axis_id-1||
 !O::verify(w.minza,expected.torque)||!O::omni(w.ninza,expected.torque.reverse)||
 w.gate.op!=gate.op||!same_quaser(w.quaser,e.quaser))return STATUS::CONTRADICTED;
 for(unsigned i=0;i<4;++i)if(w.gate.operand[i].op!=gate.operand[i].op||
 w.gate.operand[i].present!=gate.operand[i].present||w.gate.operand[i].operand!=gate.operand[i].operand)return STATUS::CONTRADICTED;
 out=w.route;return STATUS::EXACT;
}
constexpr A::T::RESULT THROW(A::AUTOMATION& automation,const A::PLAN& plan,const A::T::QUALIFICATION& q,
 const RECEIPT& w,const D::REGISTRY& registry,const ROUTE& expected,const O::OMNI& n,const O::BOOLEANSTAR& gate) noexcept {
 ROUTE restored{};auto s=recover(w,registry,expected,n,gate,restored);
 if(s==STATUS::HOLD)return A::T::RESULT::HOLD;
 if(s!=STATUS::EXACT||!A::valid(plan)||!automation.matches_plan(plan)||!A::T::SAME(plan.football,q.descriptor)||
 plan.football.transfer!=expected.transfer||plan.football.subject.protocol!=expected.protocol||
 plan.football.subject.identity!=expected.node.record||plan.football.subject.revision!=expected.node.revision||
 plan.torque.quarter_turns!=expected.torque.quarter_turns||plan.torque.reverse!=expected.torque.reverse)return A::T::RESULT::REJECTED;
 return automation.THROW(q);
}
constexpr bool mapping_fixture() noexcept {
 if(axis(0).valid||axis(25).valid||axis(22).family!=axis(5).family||axis(23).family!=axis(10).family||axis(24).family!=axis(15).family)return false;
 for(unsigned q=0;q<4;++q)for(unsigned r=0;r<2;++r){
  bool seen[24]{};A::TORQUE t{q,r!=0};
  for(unsigned i=0;i<24;++i){auto j=PING(i,t);if(j>=24||seen[j]||UNPING(j,t)!=i)return false;seen[j]=true;}
 }
 return true;
}
static_assert(mapping_fixture());
inline constexpr bool RELEASE_AUTHORIZED=false;
}
