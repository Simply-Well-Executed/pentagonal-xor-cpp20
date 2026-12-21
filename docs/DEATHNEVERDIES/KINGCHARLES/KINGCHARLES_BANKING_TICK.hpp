// SPDX-License-Identifier: 0BSD
#pragma once
#include "KINGCHARLES_MAINTENANCE_TICK.hpp"
namespace KINGCHARLES::BANKING_TICK {
namespace M=::KINGCHARLES::MAINTENANCE_TICK;
namespace S=M::S;
namespace R=S::R;
using U=S::U;using STATUS=S::STATUS;
template<unsigned N>using Q=S::Q<N>;
inline constexpr unsigned MAX_LOANS=32;
enum class LIFE { EMPTY, ACTIVE, REPAID, DEFAULTED };
template<unsigned N>struct LOAN {
 U record{},source{};unsigned lender{},borrower{},opened{},due{},accrued_through{};
 Q<N> original{},principal{},interest{},monthly_rate{},written_off{};
 LIFE life=LIFE::EMPTY;
};
template<unsigned N>struct WORLD {M::WORLD<N> operations{};LOAN<N> loans[MAX_LOANS]{};};
template<unsigned N>struct OFFER {
 U record{},source{},parent{};unsigned month{},due{},lender{},borrower{},slot{};
 Q<N> numerator{},denominator{},monthly_rate{};
 M::P::E::ObservationGate gate{};
};
template<unsigned N>struct PAYMENT {
 U record{},source{},parent{};unsigned month{},slot{};Q<N> amount{};
};
struct DEFAULT_EVENT {U record{},source{},parent{};unsigned month{},slot{};};
template<unsigned N>struct RECEIPT {
 U record{},loan_record{};LOAN<N> before{},after{};
 S::RECEIPT<N> cash{};Q<N> interest_paid{},principal_paid{},loss{};
 bool cash_moved=false;
};
template<unsigned N>constexpr bool nonnegative(const Q<N>& q) noexcept {
 return R::accounting(q)&&!q.negative;
}
template<unsigned N>constexpr bool accrue(LOAN<N>& l,unsigned month) noexcept {
 if(l.life!=LIFE::ACTIVE||month<l.accrued_through||month>12)return false;
 Q<N> elapsed{},amount{};
 if(!nonnegative(l.principal)||!nonnegative(l.interest)||!nonnegative(l.monthly_rate)||
 R::make(false,month-l.accrued_through,1,elapsed)!=R::STATE::EXACT||
 R::product(l.principal,l.monthly_rate,amount)!=R::STATE::EXACT||
 R::product(amount,elapsed,amount)!=R::STATE::EXACT||
 R::sum(l.interest,amount,l.interest)!=R::STATE::EXACT)return false;
 l.accrued_through=month;return true;
}
// Prefunded sandbox lending: cash is transferred, not created. QSTAR is
// a hypothetical allocation rule, not creditworthiness or regulatory capital.
template<unsigned N>constexpr STATUS originate(const WORLD<N>& w,const OFFER<N>& e,WORLD<N>& out,RECEIPT<N>& receipt) noexcept {
 const auto& m=w.operations.production.commerce.money;
 if(e.slot>=MAX_LOANS||e.lender>=S::SECTORS||e.borrower>=S::SECTORS||
 e.lender==e.borrower||e.due<=e.month||e.due>12||!nonnegative(e.monthly_rate))return STATUS::UNDEFINED;
 if(w.loans[e.slot].life!=LIFE::EMPTY||!M::P::E::qualified(e.gate))return STATUS::HOLD;
 typename S::K::SCENARIO<N> q{};q.record=e.record;q.source=e.source;q.month=e.month;
 q.sector=static_cast<typename S::K::SECTOR>(e.lender);q.capital=m.cash[e.lender];
 q.numerator=e.numerator;q.denominator=e.denominator;
 typename S::K::RECEIPT<N> exposure{};auto st=S::K::allocate(q,exposure);
 if(st!=S::K::STATUS::EXACT)return st==S::K::STATUS::UNDEFINED?STATUS::UNDEFINED:STATUS::HOLD;
 if(R::zero(exposure.exposure.scaled.numerator))return STATUS::UNDEFINED;
 WORLD<N> next=w;RECEIPT<N> r{};r.record=e.record;r.loan_record=e.record;
 S::TRANSFER<N> t{e.record,e.source,e.parent,e.month,e.lender,e.borrower,exposure.exposure.scaled};
 auto cash=S::tick(m,t,next.operations.production.commerce.money,r.cash);
 if(cash!=STATUS::EXACT)return cash;
 auto& l=next.loans[e.slot];l.record=e.record;l.source=e.source;l.lender=e.lender;l.borrower=e.borrower;
 l.opened=e.month;l.due=e.due;l.accrued_through=e.month;l.original=t.amount;l.principal=t.amount;
 l.monthly_rate=e.monthly_rate;l.life=LIFE::ACTIVE;r.after=l;r.cash_moved=true;
 out=next;receipt=r;return STATUS::EXACT;
}
// Simple interest on outstanding principal; interest-first payment allocation.
// No implicit compounding, fees, refinancing, or interest capitalization.
template<unsigned N>constexpr STATUS repay(const WORLD<N>& w,const PAYMENT<N>& e,WORLD<N>& out,RECEIPT<N>& receipt) noexcept {
 if(e.slot>=MAX_LOANS||!nonnegative(e.amount)||R::zero(e.amount.numerator))return STATUS::UNDEFINED;
 const auto& m=w.operations.production.commerce.money;
 const auto& old=w.loans[e.slot];
 if(old.life!=LIFE::ACTIVE||e.month<old.accrued_through||e.month>12)return STATUS::UNDEFINED;
 WORLD<N> next=w;auto& l=next.loans[e.slot];RECEIPT<N> r{};
 r.record=e.record;r.loan_record=l.record;r.before=old;
 if(!accrue(l,e.month))return STATUS::HOLD;
 Q<N> difference{};
 if(R::difference(e.amount,l.interest,difference)!=R::STATE::EXACT)return STATUS::HOLD;
 if(difference.negative){
  r.interest_paid=e.amount;
  if(R::difference(l.interest,e.amount,l.interest)!=R::STATE::EXACT)return STATUS::HOLD;
 }else{
  r.interest_paid=l.interest;r.principal_paid=difference;l.interest={};
  if(R::difference(l.principal,difference,l.principal)!=R::STATE::EXACT||l.principal.negative)return STATUS::HOLD;
 }
 S::TRANSFER<N> t{e.record,e.source,e.parent,e.month,l.borrower,l.lender,e.amount};
 auto st=S::tick(m,t,next.operations.production.commerce.money,r.cash);
 if(st!=STATUS::EXACT)return st;
 if(R::zero(l.principal.numerator)&&R::zero(l.interest.numerator))l.life=LIFE::REPAID;
 r.after=l;r.cash_moved=true;out=next;receipt=r;return STATUS::EXACT;
}
// Explicit terminal scenario write-off at/after maturity. No cash transfer.
// This simplified model extinguishes the claim and matching obligation;
// real charge-offs need not discharge a debt.
template<unsigned N>constexpr STATUS write_off(const WORLD<N>& w,const DEFAULT_EVENT& e,WORLD<N>& out,RECEIPT<N>& receipt) noexcept {
 if(e.slot>=MAX_LOANS)return STATUS::UNDEFINED;
 const auto& m=w.operations.production.commerce.money;
 const auto& old=w.loans[e.slot];
 if(old.life!=LIFE::ACTIVE||e.month<old.due||e.month<m.month||
 !m.root_record||!m.source||!m.last_record||!e.source||e.parent!=m.last_record||e.record<=m.last_record)return STATUS::UNDEFINED;
 S::A::CIVIL target{};if(!S::A::boundary(m.root,e.month,target))return STATUS::UNDEFINED;
 if(S::A::admit(m.root,m.issued,target)!=S::A::CONFIDENCE::TRUE_STATE)return STATUS::HOLD;
 Q<N> total{};if(!S::total(m,total))return STATUS::HOLD;
 WORLD<N> next=w;auto& l=next.loans[e.slot];RECEIPT<N> r{};
 r.record=e.record;r.loan_record=l.record;r.before=old;
 if(!accrue(l,e.month)||R::sum(l.principal,l.interest,r.loss)!=R::STATE::EXACT)return STATUS::HOLD;
 l.written_off=r.loss;l.principal={};l.interest={};l.life=LIFE::DEFAULTED;
 next.operations.production.commerce.money.month=e.month;
 next.operations.production.commerce.money.last_record=e.record;
 r.after=l;out=next;receipt=r;return STATUS::EXACT;
}
// Single canonical claim record supplies both creditor asset and debtor liability.
template<unsigned N>constexpr STATUS claims(const WORLD<N>& w,unsigned sector,Q<N>& asset,Q<N>& liability) noexcept {
 if(sector>=S::SECTORS)return STATUS::UNDEFINED;
 Q<N> a{},b{},v{};
 for(const auto& l:w.loans)if(l.life==LIFE::ACTIVE){
  if(l.lender>=S::SECTORS||l.borrower>=S::SECTORS||l.lender==l.borrower||
   !nonnegative(l.principal)||!nonnegative(l.interest))return STATUS::UNDEFINED;
  if(R::sum(l.principal,l.interest,v)!=R::STATE::EXACT)return STATUS::HOLD;
  if(l.lender==sector&&R::sum(a,v,a)!=R::STATE::EXACT)return STATUS::HOLD;
  if(l.borrower==sector&&R::sum(b,v,b)!=R::STATE::EXACT)return STATUS::HOLD;
 }
 asset=a;liability=b;return STATUS::EXACT;
}
inline bool regression() noexcept {
 bool ok=true;WORLD<4> w{};auto& m=w.operations.production.commerce.money;
 m.root_record=1;m.source=1;m.last_record=1;m.root={2024,2,29,0};m.issued=m.root;
 ok=ok&&R::make(false,50000000,1,m.cash[3])==R::STATE::EXACT;
 OFFER<4> e{};e.record=2;e.source=1;e.parent=1;e.month=1;e.due=12;e.lender=3;e.borrower=1;
 e.gate={M::P::E::Source::bls,M::P::E::Evidence::verified,true,true,true,true};
 ok=ok&&R::make(false,20,1,e.numerator)==R::STATE::EXACT&&R::make(false,200,1,e.denominator)==R::STATE::EXACT&&
 R::make(false,1,100,e.monthly_rate)==R::STATE::EXACT;
 RECEIPT<4> r{};ok=ok&&originate(w,e,w,r)==STATUS::EXACT&&S::K::F::F::equal(w.loans[0].principal,500000,1);
 Q<4> asset{},liability{};ok=ok&&claims(w,3,asset,liability)==STATUS::EXACT&&S::K::F::F::equal(asset,500000,1);
 ok=ok&&claims(w,1,asset,liability)==STATUS::EXACT&&S::K::F::F::equal(liability,500000,1);
 PAYMENT<4> p{};p.record=3;p.source=1;p.parent=2;p.month=2;
 ok=ok&&R::make(false,15000,1,p.amount)==R::STATE::EXACT&&repay(w,p,w,r)==STATUS::EXACT&&
 S::K::F::F::equal(r.interest_paid,5000,1)&&S::K::F::F::equal(w.loans[0].principal,490000,1);
 ok=ok&&repay(w,p,w,r)==STATUS::UNDEFINED&&m.last_record==3;
 DEFAULT_EVENT d{4,1,3,12,0};ok=ok&&write_off(w,d,w,r)==STATUS::EXACT&&
 S::K::F::F::equal(r.loss,539000,1)&&w.loans[0].life==LIFE::DEFAULTED;
 Q<4> sum{};ok=ok&&S::total(m,sum)&&S::K::F::F::equal(sum,50000000,1);
 return ok;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
