/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../../docs/PHYSICS_LAB/COREAO.hpp"
#include "../../docs/PHYSICS_LAB/COOKBOOK_QUALIFIED_ROUTES.hpp"
#include "../../docs/FEDRESERVEWIFIHOTSPOT/ECONOMIC_INPUT.hpp"
#include "../../docs/DEATHNEVERDIES/KINGCHARLES/KINGCHARLES.hpp"
#include "../../docs/DEATHNEVERDIES/KINGCHARLES/REMBAI/REMBAI.hpp"
#include "GLONASS_MEMORYGON_SPARSE.hpp"
// Computational recipe experiment only. No physical apparatus or live market.
namespace GLONASS::COOKING11::KITCHEN {
namespace P=COOKBOOK_PHYSICS;
namespace Q=COOKBOOK_QUALIFIED;
namespace E=FEDRESERVEWIFIHOTSPOT;
namespace M=GLONASS::MEMORYGON;
using U=unsigned long long;
inline constexpr bool RELEASE_HOLD=true;
enum class STATUS:unsigned { HOLD, PASS, REJECTED };
enum class WITNESS:unsigned { MISSING, VERIFIED, CONTRADICTED };
enum class AXIS:unsigned { IDENTITY,COMPOSITION,GEOMETRY,MASS,ENERGY,CHARGE,
 TRANSPORT,INTERACTION,PHASE,TIME,UNCERTAINTY };
enum class LAYER:unsigned { PHYSICAL=1,LINK,NETWORK,TRANSPORT,SESSION,PRESENTATION,APPLICATION };
struct BINDING {U recipe{},revision{},protocol{},run{};};
constexpr bool VALID(BINDING b) noexcept {return b.recipe&&b.revision&&b.protocol&&b.run;}
constexpr bool SAME(BINDING a,BINDING b) noexcept {
 return a.recipe==b.recipe&&a.revision==b.revision&&a.protocol==b.protocol&&a.run==b.run;
}
struct RECEIPT {BINDING binding{};AXIS axis{};U source{},witness{};WITNESS state{};};
struct INGREDIENT {
 unsigned material_id{}; // 1-based canonical 36-founder registry
 U quantity{}; // common declared material unit, not inferred from founder identity
 REMBAI::Surplus supply{};
};
struct RECIPE {
 BINDING binding{};
 unsigned route_index{}; // zero-based frozen 160-route cookbook
 INGREDIENT input[2]{};
 U material_unit{},energy_unit{};
 U retained{},recovered{},loss{};
 P::JEWELS energy{};
 KINGCHARLES::Input allocation{};
 E::EconomicGate economic_gate{};
 E::Input economics{};
 RECEIPT coordinate[11]{};
};
struct REPORT {
 P::COREAO ancestry{};
 KINGCHARLES::Basket allocation{};
 E::Result economics{};
 U available[2]{};
 STATUS status{STATUS::HOLD};
};
constexpr REPORT COOK(const RECIPE& r) noexcept {
 REPORT out{};bool missing=false,bad=false;
 if(!VALID(r.binding)||!r.material_unit||!r.energy_unit||
    r.route_index>=Q::active.count||!Q::active.valid)return {{},{},{},{},STATUS::REJECTED};
 if(!Q::eligible(Q::active.entries[r.route_index]))bad=true;
 for(unsigned i=0;i<2;++i){
  const auto& x=r.input[i];
  if(!x.material_id||x.material_id>P::FOUNDERS||!x.quantity)bad=true;
  const auto supply=REMBAI::available(x.supply);
  out.available[i]=supply.value;
  if(!supply.valid)missing=true;
  else if(x.quantity>supply.value)bad=true;
 }
 if(!bad){
  out.ancestry=P::bigbang(P::founder(r.input[0].material_id-1),P::founder(r.input[1].material_id-1));
  if(!P::integrity(out.ancestry))bad=true;
 }
 // Independent material and energy ledgers; no mixed-unit summation.
 constexpr U MAX=~U{0};
 if(r.input[0].quantity>MAX-r.input[1].quantity||
    r.retained>MAX-r.recovered||r.retained+r.recovered>MAX-r.loss)bad=true;
 else if(r.input[0].quantity+r.input[1].quantity!=r.retained+r.recovered+r.loss)bad=true;
 if(!P::balanced(r.energy))bad=true;
 out.allocation=KINGCHARLES::weigh(r.allocation);
 if(!out.allocation.valid){
  if(r.allocation.verified)bad=true;else missing=true;
 }
 out.economics=E::qualified_flight(r.economic_gate,r.economics);
 if(out.economics.direction==E::Flight::hold)missing=true;
 for(unsigned i=0;i<11;++i){
  const auto& w=r.coordinate[i];
  if(w.state==WITNESS::MISSING){missing=true;continue;}
  if(w.state!=WITNESS::VERIFIED||!SAME(w.binding,r.binding)||
     static_cast<unsigned>(w.axis)!=i||!w.source||!w.witness)bad=true;
  for(unsigned j=0;j<i;++j)
   if(r.coordinate[j].state==WITNESS::VERIFIED&&w.witness==r.coordinate[j].witness)bad=true;
 }
 out.status=bad?STATUS::REJECTED:missing?STATUS::HOLD:STATUS::PASS;
 return out;
}
// PASS is scoped synthetic accounting, not physical fusion or release.
// Receipt IDs are structural references, not authenticated independent evidence.
// No durable persistence, scheduler, real procurement or transitive qualification.
constexpr M::SPARSE::RESULT SNAPSHOT(const M::J::RECORD& r) noexcept {
 return M::SPARSE::ENCODE_I(r);
}
} // namespace GLONASS::COOKING11::KITCHEN
