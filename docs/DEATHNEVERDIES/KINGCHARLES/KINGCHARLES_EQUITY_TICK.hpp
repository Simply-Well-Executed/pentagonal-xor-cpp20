// SPDX-License-Identifier: 0BSD
#pragma once
#include "KINGCHARLES_BANKING_TICK.hpp"
namespace KINGCHARLES::EQUITY_TICK {
namespace B=::KINGCHARLES::BANKING_TICK;
namespace S=B::S;
namespace R=S::R;
using U=S::U;using STATUS=S::STATUS;
template<unsigned N>using Q=S::Q<N>;
struct REGISTER {U issued{},held[S::SECTORS]{};};
template<unsigned N>struct WORLD {
 B::WORLD<N> banking{};
 REGISTER ownership[S::SECTORS]{};
};
enum class ACTION { ISSUE, TRADE };
template<unsigned N>struct EVENT {
 U record{},source{},parent{};unsigned month{},issuer{},seller{},buyer{};
 ACTION action{};U shares{};Q<N> price{};
 B::M::P::E::ObservationGate gate{};
};
template<unsigned N>struct RECEIPT {
 EVENT<N> event{};REGISTER before{},after{};
 Q<N> consideration{};S::RECEIPT<N> cash{};
};
constexpr bool balanced(const REGISTER& r,unsigned issuer) noexcept {
 if(issuer>=S::SECTORS||r.held[issuer])return false;
 U sum=0;
 for(U x:r.held){if(x>~U(0)-sum)return false;sum+=x;}
 return sum==r.issued;
}
// Primary issue pays the issuer; secondary trade pays the selling owner.
// No treasury shares, short sales, exchange execution or implicit repricing.
template<unsigned N>constexpr STATUS transact(const WORLD<N>& w,const EVENT<N>& e,WORLD<N>& out,RECEIPT<N>& receipt) noexcept {
 if(e.issuer>=S::SECTORS||e.seller>=S::SECTORS||e.buyer>=S::SECTORS||
 e.buyer==e.issuer||e.buyer==e.seller||!e.shares||
 !B::nonnegative(e.price)||R::zero(e.price.numerator))return STATUS::UNDEFINED;
 if(!B::M::P::E::qualified(e.gate))return STATUS::HOLD;
 const auto& old=w.ownership[e.issuer];
 if(!balanced(old,e.issuer))return STATUS::UNDEFINED;
 WORLD<N> next=w;auto& reg=next.ownership[e.issuer];RECEIPT<N> r{};
 r.event=e;r.before=old;
 if(e.shares>~U(0)-reg.held[e.buyer])return STATUS::HOLD;
 switch(e.action){
 case ACTION::ISSUE:
  if(e.seller!=e.issuer)return STATUS::UNDEFINED;
  if(e.shares>~U(0)-reg.issued)return STATUS::HOLD;
  reg.issued+=e.shares;break;
 case ACTION::TRADE:
  if(e.seller==e.issuer)return STATUS::UNDEFINED;
  if(e.shares>reg.held[e.seller])return STATUS::HOLD;
  reg.held[e.seller]-=e.shares;break;
 default:return STATUS::UNDEFINED;
 }
 reg.held[e.buyer]+=e.shares;
 if(!balanced(reg,e.issuer))return STATUS::HOLD;
 Q<N> units{};
 if(R::make(false,e.shares,1,units)!=R::STATE::EXACT||
 R::product(units,e.price,r.consideration)!=R::STATE::EXACT)return STATUS::HOLD;
 const auto& money=w.banking.operations.production.commerce.money;
 S::TRANSFER<N> t{e.record,e.source,e.parent,e.month,e.buyer,e.seller,r.consideration};
 auto st=S::tick(money,t,next.banking.operations.production.commerce.money,r.cash);
 if(st!=STATUS::EXACT)return st;
 r.after=reg;out=next;receipt=r;return STATUS::EXACT;
}
// Hypothetical valuation sensitivity: mark = reference * (1 - sensitivity * stress).
// Stress and sensitivity are independent scenario inputs in [0,1].
// This does not assert a universal credit/equity relationship or book cash.
template<unsigned N>constexpr STATUS credit_mark(const Q<N>& reference,const Q<N>& stress,const Q<N>& sensitivity,Q<N>& mark) noexcept {
 if(!B::nonnegative(reference)||!B::nonnegative(stress)||!B::nonnegative(sensitivity))return STATUS::UNDEFINED;
 Q<N> one{},a{},b{},shock{},factor{},v{};
 if(R::make(false,1,1,one)!=R::STATE::EXACT||
 R::difference(one,stress,a)!=R::STATE::EXACT||
 R::difference(one,sensitivity,b)!=R::STATE::EXACT)return STATUS::HOLD;
 if(a.negative||b.negative)return STATUS::UNDEFINED;
 if(R::product(stress,sensitivity,shock)!=R::STATE::EXACT||
 R::difference(one,shock,factor)!=R::STATE::EXACT||
 R::product(reference,factor,v)!=R::STATE::EXACT)return STATUS::HOLD;
 mark=v;return STATUS::EXACT;
}
inline bool regression() noexcept {
 bool ok=true;WORLD<4> w{};auto& m=w.banking.operations.production.commerce.money;
 m.root_record=1;m.source=1;m.last_record=1;m.root={2024,2,29,0};m.issued=m.root;
 ok=ok&&R::make(false,1000,1,m.cash[0])==R::STATE::EXACT&&R::make(false,1000,1,m.cash[4])==R::STATE::EXACT;
 EVENT<4> e{};e.record=2;e.source=1;e.parent=1;e.month=1;e.issuer=1;e.seller=1;e.buyer=0;e.action=ACTION::ISSUE;e.shares=100;
 e.gate={B::M::P::E::Source::bls,B::M::P::E::Evidence::verified,true,true,true,true};
 ok=ok&&R::make(false,5,1,e.price)==R::STATE::EXACT;
 RECEIPT<4> r{};
 ok=ok&&transact(w,e,w,r)==STATUS::EXACT&&w.ownership[1].issued==100&&w.ownership[1].held[0]==100&&S::K::F::F::equal(m.cash[1],500,1);
 e.record=3;e.parent=2;e.action=ACTION::TRADE;e.seller=0;e.buyer=4;e.shares=20;
 ok=ok&&R::make(false,6,1,e.price)==R::STATE::EXACT&&transact(w,e,w,r)==STATUS::EXACT&&
 w.ownership[1].issued==100&&w.ownership[1].held[0]==80&&w.ownership[1].held[4]==20&&S::K::F::F::equal(m.cash[1],500,1);
 e.record=4;e.parent=3;e.shares=81;
 ok=ok&&transact(w,e,w,r)==STATUS::HOLD&&m.last_record==3;
 Q<4> ref{},stress{},sensitivity{},mark{};
 ok=ok&&R::make(false,100,1,ref)==R::STATE::EXACT&&R::make(false,1,5,stress)==R::STATE::EXACT&&
 R::make(false,1,2,sensitivity)==R::STATE::EXACT&&credit_mark(ref,stress,sensitivity,mark)==STATUS::EXACT&&S::K::F::F::equal(mark,90,1);
 Q<4> total{};ok=ok&&S::total(m,total)&&S::K::F::F::equal(total,2000,1);
 return ok;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
