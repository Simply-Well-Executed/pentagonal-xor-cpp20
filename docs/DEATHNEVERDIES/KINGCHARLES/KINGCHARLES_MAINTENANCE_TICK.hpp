// SPDX-License-Identifier: 0BSD
#pragma once
#include "KINGCHARLES_PRODUCTION_TICK.hpp"
namespace KINGCHARLES::MAINTENANCE_TICK {
namespace P=::KINGCHARLES::PRODUCTION_TICK;
namespace S=P::S;
namespace R=S::R;
using U=S::U;using STATUS=S::STATUS;
template<unsigned N>using Q=S::Q<N>;
struct FACILITY {U capacity{},condition{},maximum_condition{};};
template<unsigned N>struct WORLD {P::WORLD<N> production{};FACILITY facility[S::SECTORS]{};};
template<unsigned N>struct EVENT {
 U record{},source{},parent{};unsigned month{},operator_sector{},provider{};
 U wear{},repair{},materials[P::C::CATEGORIES]{};
 Q<N> payment{};P::E::ObservationGate gate{};
};
template<unsigned N>struct RECEIPT {
 EVENT<N> event{};S::RECEIPT<N> cash{};FACILITY before{},after{};
 U consumed[P::C::CATEGORIES]{},effective_capacity{};
};
// Condition units are scenario-defined. Effective capacity is an explicitly
// discrete count of service slots, rounded down with remainder retained below.
struct CAPACITY {U slots{},remainder{},denominator{};};
constexpr STATUS capacity(const FACILITY& f,CAPACITY& out) noexcept {
 if(!f.maximum_condition||f.condition>f.maximum_condition)return STATUS::UNDEFINED;
 if(f.condition&&f.capacity>~U(0)/f.condition)return STATUS::HOLD;
 U p=f.capacity*f.condition;
 out={p/f.maximum_condition,p%f.maximum_condition,f.maximum_condition};
 return STATUS::EXACT;
}
// Explicit wear and repair per event, not elapsed-time physical depreciation.
// Cash settlement, material consumption and condition change commit together.
template<unsigned N>constexpr STATUS maintain(const WORLD<N>& w,const EVENT<N>& e,WORLD<N>& out,RECEIPT<N>& receipt) noexcept {
 if(e.operator_sector>=S::SECTORS||e.provider>=S::SECTORS||e.operator_sector==e.provider||
 !R::accounting(e.payment)||e.payment.negative)return STATUS::UNDEFINED;
 if(!P::E::qualified(e.gate))return STATUS::HOLD;
 const auto f=w.facility[e.operator_sector];
 if(!f.maximum_condition||f.condition>f.maximum_condition||e.wear>f.condition)return STATUS::UNDEFINED;
 U remaining=f.condition-e.wear;
 if(e.repair>f.maximum_condition-remaining)return STATUS::HOLD;
 WORLD<N> next=w;RECEIPT<N> r{};r.event=e;r.before=f;
 for(unsigned i=0;i<P::C::CATEGORIES;++i){
  auto& stock=next.production.commerce.inventory[e.operator_sector][i];
  if(e.materials[i]>stock)return STATUS::HOLD;
  stock-=e.materials[i];r.consumed[i]=e.materials[i];
 }
 auto& nf=next.facility[e.operator_sector];nf.condition=remaining+e.repair;
 CAPACITY cap{};auto st=capacity(nf,cap);if(st!=STATUS::EXACT)return st;
 S::TRANSFER<N> pay{e.record,e.source,e.parent,e.month,e.operator_sector,e.provider,e.payment};
 st=S::tick(w.production.commerce.money,pay,next.production.commerce.money,r.cash);
 if(st!=STATUS::EXACT)return st;
 r.after=nf;r.effective_capacity=cap.slots;
 out=next;receipt=r;return STATUS::EXACT;
}
constexpr bool regression() noexcept {
 bool ok=true;WORLD<4> w{};auto& m=w.production.commerce.money;
 m.root_record=1;m.source=1;m.last_record=1;m.root={2024,2,29,0};m.issued=m.root;
 w.facility[1]={100,80,100};w.production.commerce.inventory[1][0]=10;
 ok=ok&&R::make(false,1000,1,m.cash[1])==R::STATE::EXACT;
 EVENT<4> e{};e.record=2;e.source=1;e.parent=1;e.month=1;e.operator_sector=1;e.provider=6;
 e.wear=10;e.repair=5;e.materials[0]=2;e.gate={P::E::Source::bls,P::E::Evidence::verified,true,true,true,true};
 ok=ok&&R::make(false,50,1,e.payment)==R::STATE::EXACT;
 RECEIPT<4> r{};ok=ok&&maintain(w,e,w,r)==STATUS::EXACT&&w.facility[1].condition==75&&r.effective_capacity==75;
 ok=ok&&w.production.commerce.inventory[1][0]==8&&S::K::F::F::equal(m.cash[1],950,1)&&S::K::F::F::equal(m.cash[6],50,1);
 e.record=3;e.parent=2;e.materials[0]=9;
 ok=ok&&maintain(w,e,w,r)==STATUS::HOLD&&m.last_record==2&&w.facility[1].condition==75;
 CAPACITY c{};ok=ok&&capacity({10,1,3},c)==STATUS::EXACT&&c.slots==3&&c.remainder==1;
 return ok;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
