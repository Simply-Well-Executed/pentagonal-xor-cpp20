// SPDX-License-Identifier: 0BSD
#pragma once
#include "KINGCHARLES_COMMODITY_TICK.hpp"
namespace KINGCHARLES::PRODUCTION_TICK {
namespace C=::KINGCHARLES::COMMODITY_TICK;
namespace S=C::S;
namespace E=C::E;
using U=C::U;using STATUS=C::STATUS;
struct QUOTA {U record{},limit{},sold{};unsigned month{};};
template<unsigned N>struct WORLD {
 C::WORLD<N> commerce{};
 QUOTA quota[S::SECTORS][C::CATEGORIES]{};
};
template<unsigned N>struct SALE {
 C::SALE<N> event{};
 U quota_record{};
};
template<unsigned N>constexpr STATUS sell(const WORLD<N>& w,const SALE<N>& e,WORLD<N>& out,C::RECEIPT<N>& receipt) noexcept {
 const auto& x=e.event;unsigned c=static_cast<unsigned>(x.category);
 if(x.seller>=S::SECTORS||c>=C::CATEGORIES||!e.quota_record)return STATUS::UNDEFINED;
 const auto& q=w.quota[x.seller][c];
 if(q.record!=e.quota_record||q.month!=x.month||q.sold>q.limit||
 x.quantity>q.limit-q.sold)return STATUS::HOLD;
 const auto available=::REMBAI::available(x.supply);
 if(!available.valid||available.value!=q.limit)return STATUS::HOLD;
 WORLD<N> next=w;C::RECEIPT<N> r{};
 auto st=C::settle(w.commerce,x,next.commerce,r);
 if(st!=STATUS::EXACT)return st;
 next.quota[x.seller][c].sold+=x.quantity;
 out=next;receipt=r;return STATUS::EXACT;
}
struct RECIPE {
 U record{},source{},parent{},recipe_id{},batches{};
 unsigned month{},sector{};
 U consume[C::CATEGORIES]{},produce[C::CATEGORIES]{};
 E::ObservationGate gate{};
};
template<unsigned N>struct RECEIPT {
 RECIPE event{};
 S::A::CIVIL target{};
 U before[C::CATEGORIES]{},consumed[C::CATEGORIES]{},produced[C::CATEGORIES]{},after[C::CATEGORIES]{};
 S::Q<N> cash_total{};
};
// Different commodity quantities cannot be summed as physical mass.
// A recipe is a caller-qualified transformation, not a thermodynamic claim.
// All inputs must exist before outputs are credited; no within-tick recycling.
template<unsigned N>constexpr STATUS produce(const WORLD<N>& w,const RECIPE& e,WORLD<N>& out,RECEIPT<N>& receipt) noexcept {
 const auto& m=w.commerce.money;
 if(!m.root_record||!m.source||!m.last_record||!e.record||!e.source||!e.recipe_id||
 !e.batches||e.parent!=m.last_record||e.record<=m.last_record||e.month<m.month||
 e.sector>=S::SECTORS)return STATUS::UNDEFINED;
 if(!E::qualified(e.gate))return STATUS::HOLD;
 RECEIPT<N> r{};r.event=e;
 if(!S::A::boundary(m.root,e.month,r.target))return STATUS::UNDEFINED;
 if(S::A::admit(m.root,m.issued,r.target)!=S::A::CONFIDENCE::TRUE_STATE||
 !S::total(m,r.cash_total))return STATUS::HOLD;
 WORLD<N> next=w;bool input=false,output=false;
 for(unsigned c=0;c<C::CATEGORIES;++c){
  if(e.consume[c]>~U(0)/e.batches||e.produce[c]>~U(0)/e.batches)return STATUS::HOLD;
  r.before[c]=w.commerce.inventory[e.sector][c];
  r.consumed[c]=e.consume[c]*e.batches;r.produced[c]=e.produce[c]*e.batches;
  input=input||r.consumed[c]!=0;output=output||r.produced[c]!=0;
  if(r.consumed[c]>r.before[c])return STATUS::HOLD;
  U rest=r.before[c]-r.consumed[c];
  if(r.produced[c]>~U(0)-rest)return STATUS::HOLD;
  r.after[c]=rest+r.produced[c];next.commerce.inventory[e.sector][c]=r.after[c];
 }
 if(!input||!output)return STATUS::UNDEFINED;
 next.commerce.money.month=e.month;next.commerce.money.last_record=e.record;
 out=next;receipt=r;return STATUS::EXACT;
}
constexpr bool regression() noexcept {
 bool ok=true;WORLD<4> w{};auto& m=w.commerce.money;
 m.root_record=1;m.source=1;m.last_record=1;m.root={2024,2,29,0};m.issued=m.root;
 w.commerce.inventory[1][0]=100;
 ok=ok&&S::R::make(false,1000,1,m.cash[0])==S::R::STATE::EXACT;
 RECIPE e{};e.record=2;e.source=1;e.parent=1;e.recipe_id=1;e.batches=2;e.month=1;e.sector=1;
 e.consume[0]=5;e.produce[1]=3;e.gate={E::Source::bls,E::Evidence::verified,true,true,true,true};
 RECEIPT<4> r{};
 ok=ok&&produce(w,e,w,r)==STATUS::EXACT&&r.consumed[0]==10&&r.produced[1]==6&&
 w.commerce.inventory[1][0]==90&&w.commerce.inventory[1][1]==6;
 e.record=3;e.parent=2;e.batches=100;
 ok=ok&&produce(w,e,w,r)==STATUS::HOLD&&m.last_record==2;
 w.quota[1][1]={7,4,0,1};
 SALE<4> sale{};sale.quota_record=7;auto& x=sale.event;
 x.record=3;x.source=1;x.parent=2;x.month=1;x.seller=1;x.buyer=0;
 x.category=::REMBAI::Carriage::industrial;x.quantity=3;x.supply={6,1,1,true};x.gate=e.gate;
 ok=ok&&S::R::make(false,5,1,x.price_per_unit)==S::R::STATE::EXACT;
 C::RECEIPT<4> sr{};
 ok=ok&&sell(w,sale,w,sr)==STATUS::EXACT&&w.quota[1][1].sold==3;
 x.record=4;x.parent=3;x.quantity=2;
 ok=ok&&sell(w,sale,w,sr)==STATUS::HOLD&&m.last_record==3&&w.quota[1][1].sold==3;
 return ok;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
