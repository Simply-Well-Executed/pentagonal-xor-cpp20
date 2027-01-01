/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_SOLDAT_R01.hpp"
namespace GLONASS::BIOFIZZ::SOLDAT_R02 {
namespace S=SOLDAT_R01;namespace D=S::D;namespace T=S::T;namespace A=S::A;
namespace P=S::P;namespace B=S::B;namespace R=D::R;namespace J=D::J;
namespace Q=PIKINGSTAR_R02;namespace F=PIKINGSTAR_R05;namespace C=D::C;
using S::Bank;using S::Status;using S::Op;using S::U;using S::I;using S::Ratio;
// User-selected 48 additional XX folds on the already upright R01 seat.
// The original down-facing normal is not silently replaced. A separate
// 48-fold cycle starting down would end down.
inline constexpr unsigned folds=48;
struct Fold {S::Normal station[folds+1]{};unsigned completed{};};
constexpr bool cycle(S::Normal start,Fold& out) noexcept {
 if(!S::axis(start))return false;
 Fold w{};w.station[0]=start;
 for(unsigned i=0;i<folds;++i){
  if(!S::zcline(w.station[i],w.station[i+1]))return false;
  ++w.completed;
 }
 out=w;return true;
}
constexpr bool audit_fold(const Fold& f) noexcept {
 if(f.completed!=folds||!S::axis(f.station[0]))return false;
 for(unsigned i=0;i<folds;++i){
  S::Normal n{};if(!S::zcline(f.station[i],n)||!S::same(n,f.station[i+1]))return false;
 }
 return S::same(f.station[0],f.station[folds]);
}
constexpr bool upright(const S::Layout& l,const Fold& f) noexcept {
 return S::upright(l)&&audit_fold(f)&&S::same(f.station[0],l.fastpath_after)&&
 S::same(f.station[folds],{0,0,1});
}
enum class Action:unsigned { BINARY, JEWLA, LONGA };
template<unsigned N> struct Request {
 D::Context context{};Action action{};Op op{};
 J::Q<N> lhs{},rhs{};J::JEWEL<N> first{},second{};
 J::LONGA<N> accumulator{};J::TINGZ clock{};P::Observation observation{};
};
template<unsigned N> struct Value {J::Q<N> number{};J::LONGA<N> longa{};J::TINGZ clock{};};
template<unsigned N> struct Span {
 Request<N> request{};S::Joint input{},output{};Bank bank{};
 D::Receipt route{};D::Reason reason{};C::FRAME frame{};C::BASE header{};
 C::RESULT codec=C::RESULT::HOLD;
 Value<N> candidate{},reference{};
 Status execution=Status::HOLD,oracle=Status::HOLD,decision=Status::HOLD;
 bool crown{},matched{},wide{},released{};
};
template<unsigned N> constexpr bool same(const Value<N>& a,const Value<N>& b) noexcept {
 return Q::same(a.number,b.number)&&Q::same(a.longa,b.longa)&&Q::same(a.clock,b.clock);
}
template<unsigned N> constexpr bool admitted(const Request<N>& r) noexcept {
 const auto c=r.context;
 if(!D::valid(c)||!P::valid(r.observation)||!D::operation(r.op))return false;
 if(r.action==Action::BINARY)
  return c.kind==D::Kind::SCALAR&&R::accounting(r.lhs)&&R::accounting(r.rhs)&&
   (r.op!=Op::DIV||!R::zero(r.rhs.numerator));
 if(r.op!=Op::ADD)return false;
 if(r.action==Action::JEWLA)return c.kind==D::Kind::JEWLA&&c.source==r.first.source&&
  c.ticket==r.first.record&&Q::valid(r.first)&&Q::valid(r.second)&&r.first.unit==r.second.unit;
 if(r.action==Action::LONGA)return c.kind==D::Kind::LONGA&&c.source==r.first.source&&
  c.ticket==r.first.record&&Q::valid(r.first)&&r.accumulator.unit==r.first.unit&&
  r.first.record>r.accumulator.last_record&&r.accumulator.count!=~U(0)&&R::accounting(r.accumulator.value);
 return false;
}
// Observe the selected bank directly: no second production dispatch.
template<unsigned N> constexpr Status route(const J::Q<N>& a,const J::Q<N>& b,Span<N>& e) noexcept {
 const auto c=e.request.context;const auto op=e.request.op;
 e.reason=D::Reason::INDUCED;
 if(c.policy==S::S::AUTO){
  Ratio x{},y{},z{};e.reason=D::Reason::WIDTH;
  if(D::A::narrow(a,x)==Status::PASS&&D::A::narrow(b,y)==Status::PASS){
   e.reason=D::Reason::INTERMEDIATE;
   const auto st=T::arithmetic(op,x,y,z);
   if(st==Status::REJECTED)return st;
   if(st==Status::PASS){
    e.reason=D::Reason::DESTINATION;
    if(R::make(z.n<0,T::mag(z.n),z.d,e.candidate.number)==R::STATE::EXACT){
     e.bank=Bank::CROCODILE;e.reason={};e.route={c,S::S::DAGGER,{},0};return Status::PASS;
    }
   }
  }
 }
 e.bank=Bank::ALIGATOR;e.crown=true;
 const auto& o=e.request.observation;
 if(o.mode==P::Mode::SUPPLIED)e.frame=o.frame;
 else {
  if(D::seal(c,op,e.reason,e.frame)!=Status::PASS)return Status::REJECTED;
  if(o.mode==P::Mode::SIMULATED)
   for(unsigned k=0;k<5;++k)if(!(o.present&(1ULL<<k)))
    for(unsigned i=0;i<11;++i)e.frame.byte[k*11+i]=0xa5;
 }
 e.codec=C::recover(e.frame,o.present,e.header);
 if(e.codec==C::RESULT::HOLD)return Status::HOLD;
 if(e.codec==C::RESULT::REJECTED)return Status::REJECTED;
 e.matched=C::same(e.header,D::tag(c,op,e.reason));
 if(!e.matched)return Status::REJECTED;
 e.wide=true;const auto st=D::wide(op,a,b,e.candidate.number);
 if(st==Status::PASS)e.route={c,S::S::SWITCHBLADE_WIDE,e.reason,D::wide_label};
 return st;
}
template<unsigned N> constexpr void reconcile(Span<N>& e) noexcept {
 const auto c=e.request.context;
 e.released=false;e.decision=Status::HOLD;
 if(!A::same(e.input.context,c)||!A::same(e.output.context,c)||
 !e.input.count||e.output.count!=e.input.count-1)return;
 if(e.execution==Status::REJECTED&&e.oracle==Status::REJECTED){e.decision=Status::REJECTED;return;}
 if(e.crown&&!e.wide&&e.execution==Status::REJECTED){e.decision=Status::REJECTED;return;}
 if(e.execution!=Status::PASS||e.oracle!=Status::PASS||!same(e.candidate,e.reference))return;
 A::Entry r{};r.context=c;r.execution=Status::PASS;r.route=e.route;
 if(!A::route_ok(r))return;
 if(e.bank==Bank::CROCODILE){
  if(e.crown||e.wide||e.route.route!=S::S::DAGGER)return;
 }else if(e.bank==Bank::ALIGATOR){
  if(!e.crown||!e.matched||!e.wide||e.route.route!=S::S::SWITCHBLADE_WIDE)return;
 }else return;
 e.decision=Status::PASS;e.released=true;
}
template<unsigned N> constexpr void calculate(const Request<N>& r,U remaining,Span<N>& out) noexcept {
 static_assert(N>=1&&N<=64);
 Span<N> e{};e.request=r;e.input={r.context,remaining};
 e.output={r.context,remaining?remaining-1:0};
 if(!admitted(r)){
  e.execution=e.oracle=Status::REJECTED;reconcile(e);out=e;return;
 }
 const auto a=r.action==Action::LONGA?r.accumulator.value:r.action==Action::JEWLA?r.first.value:r.lhs;
 const auto b=r.action==Action::LONGA?r.first.value:r.action==Action::JEWLA?r.second.value:r.rhs;
 e.execution=route(a,b,e);
 if(r.action==Action::LONGA){
  if(e.execution==Status::PASS){
   auto next=r.clock;auto l=r.accumulator;l.value=e.candidate.number;
   const auto st=B::charge(r.clock.budget,r.clock.time,B::EVENT::CALCULATION,next.budget,next.time);
   if(st!=B::STATUS::EXACT)e.execution=st==B::STATUS::UNDEFINED?Status::REJECTED:Status::HOLD;
   else {l.last_record=r.first.record;++l.count;e.candidate.longa=l;e.candidate.clock=next;}
  }
  J::RECEIPT<N> proof{};
  e.oracle=Q::status(J::append(r.accumulator,r.first,r.clock,e.reference.longa,e.reference.clock,proof));
  if(e.oracle==Status::PASS)e.reference.number=e.reference.longa.value;
 }else if(r.action==Action::JEWLA)e.oracle=Q::status(J::add(a,b,e.reference.number));
 else e.oracle=F::reference(r.op,a,b,e.reference.number);
 reconcile(e);out=e;
}
template<unsigned N> constexpr bool audit_span(const Span<N>& e) noexcept {
 Span<N> v{};calculate(e.request,e.input.count,v);
 return A::same(e.input.context,v.input.context)&&A::same(e.output.context,v.output.context)&&
 e.output.count==v.output.count&&e.bank==v.bank&&PIKINGSTAR_R03::same_route(e.route,v.route)&&
 e.reason==v.reason&&P::frame_equal(e.frame,v.frame)&&C::same(e.header,v.header)&&
 e.codec==v.codec&&same(e.candidate,v.candidate)&&same(e.reference,v.reference)&&
 e.execution==v.execution&&e.oracle==v.oracle&&e.decision==v.decision&&
 e.crown==v.crown&&e.matched==v.matched&&e.wide==v.wide&&e.released==v.released;
}
// One bridge per explicit limb representation. No unmetered duplicate
// production attempt. Reference calculation is assurance overhead.
template<unsigned N> class Bridge {
 static_assert(N>=1&&N<=64);
 A::Scope scope_{};S::Layout layout_{};Fold fold_{};B::LEDGER budget_{};
 Span<N> records_[A::capacity]{};unsigned used_{};
public:
 explicit constexpr Bridge(A::Scope s,S::Layout l=S::XX_FOLD) noexcept:scope_(s),layout_(l),
 budget_{B::UNIT::COUNT,A::valid(s)?s.quota:0,0,0,A::valid(s)?s.quota:0}{
  if(S::upright(l))cycle(l.fastpath_after,fold_);
 }
 Bridge(const Bridge&)=delete;Bridge& operator=(const Bridge&)=delete;
 constexpr unsigned size()const noexcept{return used_;}
 constexpr B::LEDGER budget()const noexcept{return budget_;}
 constexpr bool read(unsigned i,Span<N>& out)const noexcept {
  if(i>=used_)return false;
  out=records_[i];return true;
 }
 constexpr A::Outcome execute(const Request<N>& r,Value<N>& out) noexcept {
  const auto c=r.context;
  if(!upright(layout_,fold_)||!A::valid(scope_)||!D::valid(c)||
   c.source!=scope_.source||c.generation!=scope_.generation)
   return {Status::REJECTED,A::Admission::SCOPE_REJECTED};
  if(used_>=scope_.quota)return {Status::HOLD,A::Admission::CAPACITY_HOLD};
  if(c.ticket!=scope_.first_ticket+used_)return {Status::REJECTED,A::Admission::SCOPE_REJECTED};
  B::LEDGER next{};
  if(B::apply(budget_,B::UNIT::COUNT,B::OP::SPEND_AVAILABLE,1,next)!=B::STATUS::EXACT)
   return {Status::HOLD,A::Admission::CAPACITY_HOLD};
  Span<N> e{};calculate(r,budget_.available,e);
  if(e.output.count!=next.available)return {Status::HOLD,A::Admission::CAPACITY_HOLD};
  records_[used_]=e;++used_;budget_=next;
  if(e.released)out=e.candidate;
  return {e.decision,A::Admission::RECORDED};
 }
 constexpr bool audit(S::Summary& out)const noexcept {
  if(!upright(layout_,fold_)||!A::valid(scope_)||used_>scope_.quota||!B::balanced(budget_)||
   budget_.unit!=B::UNIT::COUNT||budget_.allocation!=scope_.quota||budget_.reservation||budget_.expenditure!=used_)return false;
  S::Summary s{};
  for(unsigned i=0;i<used_;++i){
   const auto& e=records_[i];const auto c=e.request.context;
   if(!D::valid(c)||c.source!=scope_.source||c.generation!=scope_.generation||
    c.ticket!=scope_.first_ticket+i||e.input.count!=scope_.quota-i||!audit_span(e))return false;
   ++s.attempts;
   if(e.bank==Bank::CROCODILE)++s.crocodile;
   else if(e.bank==Bank::ALIGATOR)++s.aligator;
   else if(e.bank==Bank::NONE)++s.unrouted;
   else return false;
   if(e.decision==Status::PASS)++s.passed;
   else if(e.decision==Status::HOLD)++s.held;
   else if(e.decision==Status::REJECTED)++s.rejected;
   else return false;
   if(e.execution==Status::PASS&&e.oracle==Status::PASS&&!same(e.candidate,e.reference))++s.discrepancies;
  }
  if(s.attempts!=s.crocodile+s.aligator+s.unrouted||s.attempts!=s.passed+s.held+s.rejected)return false;
  out=s;return true;
 }
};
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
