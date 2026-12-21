// SPDX-License-Identifier: 0BSD
#pragma once
#include "KINGCHARLES_EQUITY_TICK.hpp"
namespace KINGCHARLES::DIVIDEND_TICK {
namespace E=::KINGCHARLES::EQUITY_TICK;
namespace S=E::S;
namespace R=E::R;
using U=S::U;using STATUS=S::STATUS;
template<unsigned N>using Q=S::Q<N>;
template<unsigned N>struct WORLD {
 E::WORLD<N> equity{};
 Q<N> retained[S::SECTORS]{};
};
// Retained earnings are a separately supplied opening accounting balance;
// not cash, and not automatically inferred from revenues or share issuance.
template<unsigned N>struct EVENT {
 U record{},source{},parent{};unsigned month{},issuer{};
 Q<N> amount{};E::B::M::P::E::ObservationGate gate{};
};
template<unsigned N>struct RECEIPT {
 EVENT<N> event{};S::A::CIVIL target{};
 E::REGISTER ownership{};
 Q<N> before{},after{},paid[S::SECTORS]{},cash_before{},cash_after{};
};
// One atomic scenario event: exact fractional distributions, no cent rounding
// or silent residual loss. All holders participate pro rata under this model.
template<unsigned N>constexpr STATUS distribute(const WORLD<N>& w,const EVENT<N>& e,WORLD<N>& out,RECEIPT<N>& receipt) noexcept {
 const auto& m=w.equity.banking.operations.production.commerce.money;
 if(e.issuer>=S::SECTORS||!m.root_record||!m.source||!m.last_record||
 !e.source||e.parent!=m.last_record||e.record<=m.last_record||e.month<m.month||
 !E::B::nonnegative(e.amount)||R::zero(e.amount.numerator))return STATUS::UNDEFINED;
 if(!E::B::M::P::E::qualified(e.gate))return STATUS::HOLD;
 const auto& ownership=w.equity.ownership[e.issuer];
 if(!E::balanced(ownership,e.issuer)||!ownership.issued||
 !E::B::nonnegative(w.retained[e.issuer]))return STATUS::UNDEFINED;
 RECEIPT<N> r{};r.event=e;r.ownership=ownership;r.before=w.retained[e.issuer];
 if(!S::A::boundary(m.root,e.month,r.target))return STATUS::UNDEFINED;
 if(S::A::admit(m.root,m.issued,r.target)!=S::A::CONFIDENCE::TRUE_STATE||
 !S::total(m,r.cash_before))return STATUS::HOLD;
 WORLD<N> next=w;auto& money=next.equity.banking.operations.production.commerce.money;
 if(R::difference(r.before,e.amount,r.after)!=R::STATE::EXACT||r.after.negative||
 R::difference(m.cash[e.issuer],e.amount,money.cash[e.issuer])!=R::STATE::EXACT||
 money.cash[e.issuer].negative)return STATUS::HOLD;
 Q<N> sum{},weight{},delta{};
 for(unsigned i=0;i<S::SECTORS;++i){
  if(!ownership.held[i])continue;
  if(R::make(false,ownership.held[i],ownership.issued,weight)!=R::STATE::EXACT||
  R::product(e.amount,weight,r.paid[i])!=R::STATE::EXACT||
  R::sum(sum,r.paid[i],sum)!=R::STATE::EXACT||
  R::sum(money.cash[i],r.paid[i],money.cash[i])!=R::STATE::EXACT)return STATUS::HOLD;
 }
 if(R::difference(sum,e.amount,delta)!=R::STATE::EXACT||!R::zero(delta.numerator)||
 !S::total(money,r.cash_after)||
 R::difference(r.cash_after,r.cash_before,delta)!=R::STATE::EXACT||!R::zero(delta.numerator))return STATUS::HOLD;
 next.retained[e.issuer]=r.after;money.month=e.month;money.last_record=e.record;
 out=next;receipt=r;return STATUS::EXACT;
}
inline bool regression() noexcept {
 bool ok=true;WORLD<4> w{};auto& m=w.equity.banking.operations.production.commerce.money;
 m.root_record=1;m.source=1;m.last_record=1;m.root={2024,2,29,0};m.issued=m.root;
 auto& reg=w.equity.ownership[1];reg.issued=100;reg.held[0]=80;reg.held[4]=20;
 ok=ok&&R::make(false,500,1,m.cash[1])==R::STATE::EXACT&&R::make(false,200,1,w.retained[1])==R::STATE::EXACT;
 EVENT<4> e{};e.record=2;e.source=1;e.parent=1;e.month=1;e.issuer=1;
 e.gate={E::B::M::P::E::Source::bls,E::B::M::P::E::Evidence::verified,true,true,true,true};
 ok=ok&&R::make(false,100,1,e.amount)==R::STATE::EXACT;
 RECEIPT<4> r{};
 ok=ok&&distribute(w,e,w,r)==STATUS::EXACT&&S::K::F::F::equal(r.paid[0],80,1)&&
 S::K::F::F::equal(r.paid[4],20,1)&&S::K::F::F::equal(w.retained[1],100,1)&&
 S::K::F::F::equal(m.cash[1],400,1)&&S::K::F::F::equal(r.cash_after,500,1);
 ok=ok&&distribute(w,e,w,r)==STATUS::UNDEFINED&&m.last_record==2;
 e.record=3;e.parent=2;
 ok=ok&&R::make(false,101,1,e.amount)==R::STATE::EXACT&&distribute(w,e,w,r)==STATUS::HOLD&&m.last_record==2;
 // Fractional dividend: exact shares of one monetary unit, no truncation.
 ok=ok&&R::make(false,1,1,e.amount)==R::STATE::EXACT&&distribute(w,e,w,r)==STATUS::EXACT&&
 S::K::F::F::equal(r.paid[0],4,5)&&S::K::F::F::equal(r.paid[4],1,5);
 return ok;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
