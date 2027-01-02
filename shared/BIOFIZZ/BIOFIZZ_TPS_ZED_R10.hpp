/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_VECTOR_ACCELERATION_XX_R09.hpp"
#include "BIOFIZZ_TRANSPORT_RING_R10.hpp"
#include "../GLONASS/GLONASS_JEWELAJEWLA.hpp"
namespace GLONASS::BIOFIZZ::TPS_ZED_R10 {
namespace B=VECTOR_ACCELERATION_XX_R09;
namespace V=B::V;namespace A=B::A;namespace N=V::N;
namespace G=TRANSPORT_RING_R10;
namespace J=::GLONASS::QUARTZE::JEWELAJEWLA;
using U=V::U;using I=V::I;using Status=V::Status;
struct Request {V::Request motion{};N::Vec reference_mm_s{};U session{};unsigned alternate{};};
// Each role has separate ZED coordinate and source binding. The address
// is a local coordinate, not an identity, network address or physical location.
struct Zed {V::Frame frame{};G::Role role{};U tick{},address{};};
constexpr bool zed(V::Frame frame,G::Role role,U tick,Zed& out) noexcept {
 const unsigned k=static_cast<unsigned>(role);
 if(!frame.source||!frame.protocol||!frame.sample||!frame.cartesian||k>=G::nodes||tick>V::H)return false;
 U addr{};J::POINT p{};
 if(!J::INDEX({tick,k,1},addr)||!J::POINT_AT(addr,p)||p.x!=tick||p.y!=k||p.z!=1)return false;
 out={frame,role,tick,addr};return true;
}
struct XVA {Zed zed{};V::Vector x_um{},v_mm_s{},a_left_m_s2{},a_right_m_s2{};bool left_known{},right_known{};};
struct XAT {Zed zed{};V::Vector x_um{},a_left_m_s2{},a_right_m_s2{};U relative_ms{},absolute_ms{};bool left_known{},right_known{};};
// Proposed functional separation. R09 aliases remain historical.
struct Velulari {Zed zed{};V::Point start{},query{},terminal{};U threshold_ms{},zero_ms{};};
struct Vevfa {Zed zed{};V::Vector velocity_mm_s{},momentum_g_mm_s{};V::Ratio speed_squared{};N::Vec direction{};bool direction_defined{};};
struct Vector {Zed zed{};V::Algebra algebra{};};
struct Acceleration {Zed zed{};V::Vector left_m_s2{},right_m_s2{},left_force_mn{},right_force_mn{},impulse_g_mm_s{};bool left_known{},right_known{},work_negative{};U twice_initial_energy_nj{};V::Ratio work_factor{};V::T::Signed power_left_uw{},power_right_uw{};};
enum class Phase:unsigned {IN_FLIGHT,TPS_REQUIRED};
struct TPS {Zed zed{};Phase phase{};bool zero_energy{},next_law_known{};};
struct Report {
 Request request{};XVA xva{};XAT xat{};Velulari velulari{};Vevfa vevfa{};
 Vector vector{};Acceleration acceleration{};TPS tps{};
 G::State transport{};
};
// R09 right-hand rest is retained as historical hypothesis only.
// At H (or initial zero), TPS has no outgoing physical law. Missing
// derivative is explicit, not a numerical zero or permission to restart.
constexpr Status project(const Request& in,const B::Preview& prior,Report& out) noexcept {
 if(!in.session||in.alternate>=G::nodes||!in.motion.cartesian||
 in.motion.query_ms>V::H||!in.motion.phase_digit||in.motion.phase_digit>9||
 !N::bounded(in.reference_mm_s,N::velocity_max))return Status::REJECTED;
 const auto& v=prior.vector;const auto& a=prior.acceleration;
 if(!a.reconciled||!V::same(a.frame,v.frame)||v.request.cartesian!=in.motion.cartesian||
 v.request.query_ms!=in.motion.query_ms||v.request.phase_digit!=in.motion.phase_digit||
 a.request.cartesian!=in.motion.cartesian||a.request.query_ms!=in.motion.query_ms||
 a.request.phase_digit!=in.motion.phase_digit||v.query.relative_ms!=in.motion.query_ms||
 a.query.relative_ms!=v.query.relative_ms)return Status::HOLD;
 const auto& origin=prior.prior.prior.inertia;
 // Reconcile the inherited observations instead of trusting a caller's flag.
 V::Report checked{};A::Report audited{};
 if(V::build(origin,in.motion,prior.prior.terminal.supine,checked)!=Status::PASS||
 A::audit(origin,v,prior.prior.terminal,audited)!=Status::PASS||
 !V::same(checked.query,v.query)||!V::same(audited.query.acceleration_left_m_s2,a.query.acceleration_left_m_s2)||
 !V::same(audited.query.acceleration_right_m_s2,a.query.acceleration_right_m_s2))return Status::HOLD;
 Report z{};z.request=in;
 Zed tags[G::nodes]{};
 for(unsigned k=0;k<G::nodes;++k)if(!zed(v.frame,static_cast<G::Role>(k),v.query.relative_ms,tags[k]))return Status::HOLD;
 const auto& q=v.query;const auto& dyn=audited.query;
 const bool left=dyn.has_left&&!v.start.zero_energy;
 const bool right=q.relative_ms<V::H&&!q.zero_energy;
 z.xva={tags[0],q.position_um,q.velocity_mm_s,left?dyn.acceleration_left_m_s2:V::Vector{},right?dyn.acceleration_right_m_s2:V::Vector{},left,right};
 z.xat={tags[1],q.position_um,z.xva.a_left_m_s2,z.xva.a_right_m_s2,q.relative_ms,q.absolute_ms,left,right};
 z.velulari={tags[2],v.start,q,v.terminal,v.threshold_ms,v.zero_ms};
 z.vevfa={tags[3],q.velocity_mm_s,q.momentum_g_mm_s,q.speed_squared,q.primitive_direction,q.direction_defined};
 z.vector.zed=tags[4];
 if(!V::algebra(v.frame.cartesian,v.origin.velocity_mm_s,in.reference_mm_s,1,z.vector.algebra))return Status::HOLD;
 z.acceleration={tags[5],z.xva.a_left_m_s2,z.xva.a_right_m_s2,left?dyn.force_left_mn:V::Vector{},right?dyn.force_right_mn:V::Vector{},dyn.impulse_g_mm_s,left,right,dyn.work_negative,dyn.twice_initial_energy_nj,dyn.work_factor,left?dyn.power_left_uw:V::T::Signed{},right?dyn.power_right_uw:V::T::Signed{}};
 z.tps={tags[6],q.zero_energy?Phase::TPS_REQUIRED:Phase::IN_FLIGHT,q.zero_energy,false};
 if(!G::initialize(in.session,in.alternate,z.transport))return Status::HOLD;
 out=z;return Status::PASS;
}
struct Preview {B::Preview prior{};Report current{};};
inline Status preview(const Request& in,const B::B::B::N::Input& inertia,
 const B::B::B::B::E::Input& exchange,const B::B::B::X::Request& thermal,
 const B::B::B::R::ZCLINE::Frame& a,const B::B::B::R::ZCLINE::Frame& b,B::B::B::R::PiPiPi::Layout layout,
 U x,U y,const B::B::B::Geometry::Box& before,const B::B::B::Geometry::Box& after,Preview& out) noexcept {
 Preview z{};const auto s=B::preview(in.motion,inertia,exchange,thermal,a,b,layout,x,y,before,after,z.prior);
 if(s!=Status::PASS)return s;
 const auto r=project(in,z.prior,z.current);if(r!=Status::PASS)return r;
 out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
