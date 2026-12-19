// SPDX-License-Identifier: 0BSD
#pragma once
#include "KINGCHARLES_SIMULATION_999.hpp"
#include "REMBAI/REMBAI.hpp"
#include "../../FEDRESERVEWIFIHOTSPOT/ECONOMIC_INPUT.hpp"
namespace KINGCHARLES::COMMODITY_TICK {
namespace S=::KINGCHARLES::SIMULATION_999;
namespace R=S::R;
namespace E=::FEDRESERVEWIFIHOTSPOT;
using U=S::U;
using STATUS=S::STATUS;
template<unsigned N>using Q=S::Q<N>;
inline constexpr unsigned CATEGORIES=9;
template<unsigned N>struct WORLD {
 S::WORLD<N> money{};
 U inventory[S::SECTORS][CATEGORIES]{};
};
template<unsigned N>struct SALE {
 U record{},source{},parent{};unsigned month{},seller{},buyer{};
 ::REMBAI::Carriage category{};U quantity{};
 ::REMBAI::Surplus supply{};
 Q<N> price_per_unit{};
 E::ObservationGate gate{};
};
template<unsigned N>struct RECEIPT {
 SALE<N> event{};
 S::RECEIPT<N> cash{};
 U surplus{},seller_before{},seller_after{},buyer_before{},buyer_after{};
};
// Supply quantities use a common declared commodity unit; price is in
// the same scenario numeraire as cash, per unit. Caller authenticates
// evidence, units and supply vintage. No live quote or real settlement.
template<unsigned N>constexpr STATUS settle(const WORLD<N>& w,const SALE<N>& e,WORLD<N>& out,RECEIPT<N>& receipt) noexcept {
 const unsigned c=static_cast<unsigned>(e.category);
 if(c>=CATEGORIES||e.seller>=S::SECTORS||e.buyer>=S::SECTORS||
 e.seller==e.buyer||!e.quantity||!R::accounting(e.price_per_unit)||
 e.price_per_unit.negative)return STATUS::UNDEFINED;
 if(!E::qualified(e.gate))return STATUS::HOLD;
 const auto available=::REMBAI::available(e.supply);
 if(!available.valid||e.quantity>available.value||
 e.quantity>w.inventory[e.seller][c]||
 w.inventory[e.buyer][c]>~U(0)-e.quantity)return STATUS::HOLD;
 Q<N> quantity{},payment{};
 if(R::make(false,e.quantity,1,quantity)!=R::STATE::EXACT||
 R::product(quantity,e.price_per_unit,payment)!=R::STATE::EXACT)return STATUS::HOLD;
 WORLD<N> next=w;RECEIPT<N> r{};r.event=e;r.surplus=available.value;
 S::TRANSFER<N> cash{e.record,e.source,e.parent,e.month,e.buyer,e.seller,payment};
 auto status=S::tick(w.money,cash,next.money,r.cash);
 if(status!=STATUS::EXACT)return status;
 r.seller_before=w.inventory[e.seller][c];r.buyer_before=w.inventory[e.buyer][c];
 next.inventory[e.seller][c]-=e.quantity;
 next.inventory[e.buyer][c]+=e.quantity;
 r.seller_after=next.inventory[e.seller][c];r.buyer_after=next.inventory[e.buyer][c];
 out=next;receipt=r;return STATUS::EXACT;
}
// Existing BETABEE admission retained separately. Its signed output is
// an analytical result, never automatically booked as cash or inventory.
constexpr E::Result operating_indicator(E::EconomicGate gate,E::Input input) noexcept {
 return E::qualified_flight(gate,input);
}
constexpr bool regression() noexcept {
 bool ok=true;WORLD<4> w{};w.money.root_record=1;w.money.source=1;w.money.last_record=1;
 w.money.root={2024,2,29,0};w.money.issued=w.money.root;
 w.inventory[1][0]=100;
 ok=ok&&R::make(false,1000,1,w.money.cash[0])==R::STATE::EXACT;
 SALE<4> e{};e.record=2;e.source=1;e.parent=1;e.month=1;e.seller=1;e.buyer=0;
 e.category=::REMBAI::Carriage::energy;e.quantity=10;e.supply={100,70,20,true};
 e.gate={E::Source::bls,E::Evidence::verified,true,true,true,true};
 ok=ok&&R::make(false,5,1,e.price_per_unit)==R::STATE::EXACT;
 RECEIPT<4> r{};
 ok=ok&&settle(w,e,w,r)==STATUS::EXACT&&w.inventory[1][0]==90&&w.inventory[0][0]==10;
 ok=ok&&S::K::F::F::equal(w.money.cash[0],950,1)&&S::K::F::F::equal(w.money.cash[1],50,1);
 e.record=3;e.parent=2;e.quantity=11;
 ok=ok&&settle(w,e,w,r)==STATUS::HOLD&&w.money.last_record==2&&w.inventory[1][0]==90;
 e.quantity=1;e.gate.evidence=E::Evidence::stale;
 ok=ok&&settle(w,e,w,r)==STATUS::HOLD&&w.money.last_record==2;
 ok=ok&&operating_indicator({true,true,true,true,true,false,true},{2275,180,10,2,-170667,100}).direction==E::Flight::hold;
 return ok;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
