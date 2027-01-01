/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_QUILT_R01.hpp"
#include "BIOFIZZ_COORDINATION_R01.hpp"
#include "BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp"
namespace SWE::BIOFIZZ::ACTOR_QUILT_R01 {
namespace Q=MATH_QUILT_R01;namespace C=COORDINATION_R01;
namespace T=QUASTAR_TONAR_PROMIBARB_R02;
using W=Q::W;using U=Q::U;
static_assert(U(T::Actor::buf33)==1ULL&&U(T::Actor::vec9a)==2ULL&&U(T::Actor::sixndy)==3ULL);
struct Request {
 U cycle{},actor_sources[3]{}; // Buf33, Vec9a, 6ndy in canonical actor order
 W prime_magnitude{};T::Pole poles[3]{};
 T::Operation operation{};T::Wireless from{},to{};
 C::Request coordination{};
};
struct Buf33 {U source{};T::Pole pole{};T::Ratio tx{},inverse{};};
struct Vec9a {U source{};T::Pole pole{};T::Ratio rx{},inverse{};Q::Quilt return_geometry{};};
struct Sixndy {
 U source{};T::Pole pole{},ground{};
 W jig_x{},jig_y{},jig_h{};bool crosshair_aligned{};
 // Topology is established; no numerical 6ndy transform follows from it.
 bool numeric_defined{};
};
struct Witness {
 Request source{};T::Route route{};T::Duplex duplex{};T::Topology topology{};
 C::Witness coordination{};Buf33 buf33{};Vec9a vec9a{};Sixndy sixndy{};
 bool modeled_exchange{};
};
// Additive adapter, not a redefinition of existing DONBASS or queue Vec9a types.
// Actor records are distinct from stage records and endpoints. Same physical
// endpoint can model a self-loop; this does not collapse actor identities.
constexpr bool evaluate(const Request& in,Witness& out) noexcept {
 if(!in.cycle)return false;
 for(U i=0ULL;i<3ULL;++i){
  if(!in.actor_sources[i])return false;
  for(U j=0ULL;j<i;++j)if(in.actor_sources[i]==in.actor_sources[j])return false;
  for(U j=0ULL;j<4ULL;++j)if(in.actor_sources[i]==in.coordination.sources[j])return false;
 }
 Witness w{};w.source=in;
 if(!T::route(in.operation,in.from,in.to,w.route)||
    !T::duplex(in.prime_magnitude,w.duplex)||!T::topology(in.poles,w.topology)||
    !C::loopback(in.coordination,w.coordination))return false;
 const auto& s=w.coordination.shadow;
 // offset denominator in 1..10000 by validated reflection contract.
 // Q=(offset)^2-aperture^2; preserve its unreduced signed rational.
 const W d=s.offset.d;
 if(d<1LL||d>10000LL)return false;
 w.buf33={in.actor_sources[0],in.poles[0],w.duplex.tx,w.duplex.tx_return};
 w.vec9a.source=in.actor_sources[1];w.vec9a.pole=in.poles[1];
 w.vec9a.rx=w.duplex.rx;w.vec9a.inverse=w.duplex.rx_return;
 if(!Q::evaluate({s.jacket,d*d},w.vec9a.return_geometry))return false;
 if(w.vec9a.return_geometry.inside!=s.spatial_catch)return false;
 w.sixndy={in.actor_sources[2],in.poles[2],w.topology.ground,
  w.topology.x,w.topology.y,w.topology.h,w.topology.crosshair_aligned,false};
 // Passive K never authorizes a modeled active exchange. Geometry still retained.
 w.modeled_exchange=w.route.intentional_tx_model&&w.coordination.modeled_catch;
 out=w;return true;
}
inline constexpr bool SIXNDY_NUMERIC_DEFINED=false,PHYSICAL_RF_VERIFIED=false,
 PAYLOAD_AUTHORIZED=false,NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
