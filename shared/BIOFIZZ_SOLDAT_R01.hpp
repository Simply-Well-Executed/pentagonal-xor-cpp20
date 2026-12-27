/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_SWITCHBLADE_R01.hpp"
#include "BIOFIZZ_PIKINGSTAR_R07.hpp"
namespace GLONASS::BIOFIZZ::SOLDAT_R01 {
namespace S=SWITCHBLADE_R01;namespace P=PIKINGSTAR_R04;namespace A=P::A;
namespace D=P::D;namespace T=P::T;namespace B=D::B;
using T::I;using T::U;using T::Ratio;using T::Op;using T::Status;
// Orientation only: two exact positive quarter turns about X. Do not
// reinterpret historical Z-CLINE waveforms or modify numerical operands.
struct Normal {int x{},y{},z{};};
constexpr bool same(Normal a,Normal b) noexcept{return a.x==b.x&&a.y==b.y&&a.z==b.z;}
constexpr bool axis(Normal p) noexcept{
 return p.x>=-1&&p.x<=1&&p.y>=-1&&p.y<=1&&p.z>=-1&&p.z<=1&&p.x*p.x+p.y*p.y+p.z*p.z==1;
}
constexpr bool zcline(Normal p,Normal& out) noexcept{
 if(!axis(p))return false;
 const Normal mid{p.x,-p.z,p.y};
 out={mid.x,-mid.z,mid.y};return true;
}
enum class Bank:unsigned { NONE,CROCODILE,ALIGATOR };
struct Layout {Normal fastpath_before{0,0,-1},fastpath_after{0,0,1};
 Bank left=Bank::CROCODILE,right=Bank::ALIGATOR;bool mutualjointed=true;};
constexpr bool upright(Layout l) noexcept{
 Normal n{};return same(l.fastpath_before,{0,0,-1})&&zcline(l.fastpath_before,n)&&
 same(n,l.fastpath_after)&&same(n,{0,0,1})&&l.left==Bank::CROCODILE&&
 l.right==Bank::ALIGATOR&&l.mutualjointed;
}
inline constexpr Layout XX_FOLD{};
static_assert(upright(XX_FOLD));
// A bank is a selected route, not a sign conversion or an ownership claim.
// Both joints refer to the same retained operation. No second payload or
// route execution is needed to compute the accounting disposition.
constexpr Bank bank(const P::Evidence& e) noexcept{
 return e.crown_attempted?Bank::ALIGATOR:
 e.stop==P::Stage::DAGGER?Bank::CROCODILE:Bank::NONE;
}
struct Joint {D::Context context{};U count{};};
struct Span {Joint input{},output{};P::Evidence witness{};Bank selected{};
 Status decision=Status::HOLD;bool released{};};
constexpr bool agrees(const Span& s) noexcept{
 const auto& e=s.witness;
 if(!A::same(s.input.context,e.context)||!A::same(s.output.context,e.context)||
 !s.input.count||s.output.count!=s.input.count-1||s.selected!=bank(e))return false;
 if(s.selected==Bank::CROCODILE&&(e.crown_attempted||e.wide_attempted||e.context.policy!=S::AUTO))return false;
 if(s.selected==Bank::ALIGATOR&&e.wide_attempted&&!e.header_match)return false;
 if(e.decision==Status::PASS){
  A::Entry r{};r.context=e.context;r.execution=e.execution;r.route=e.route;
  if(!e.published||e.execution!=Status::PASS||e.oracle!=Status::PASS||
   !A::same(e.candidate,e.reference)||!A::route_ok(r))return false;
  if(s.selected==Bank::CROCODILE)return e.route.route==S::DAGGER;
  if(s.selected==Bank::ALIGATOR)return e.route.route==S::SWITCHBLADE_WIDE&&e.header_match&&e.wide_attempted;
  return false;
 }
 return !e.published&&(e.decision==Status::HOLD||e.decision==Status::REJECTED);
}
constexpr void reconcile(Span& s) noexcept{
 s.decision=agrees(s)?s.witness.decision:Status::HOLD;
 s.released=s.decision==Status::PASS;
}
struct Summary {unsigned attempts{},crocodile{},aligator{},unrouted{},passed{},held{},rejected{},discrepancies{};};
// One shared COUNT ledger for both banks. One ticket, one attempted
// operation, one span. Scope/capacity rejections are returned separately.
// Caller serializes access. This is not a physical suspension bridge.
class Bridge {
 A::Scope scope_{};B::LEDGER budget_{};Span record_[A::capacity]{};unsigned used_{};
 Layout layout_{};
public:
 explicit constexpr Bridge(A::Scope s,Layout l=XX_FOLD) noexcept:scope_(s),
 budget_{B::UNIT::COUNT,A::valid(s)?s.quota:0,0,0,A::valid(s)?s.quota:0},layout_(l){}
 Bridge(const Bridge&)=delete;Bridge& operator=(const Bridge&)=delete;
 constexpr unsigned size()const noexcept{return used_;}
 constexpr B::LEDGER budget()const noexcept{return budget_;}
 constexpr bool read(unsigned i,Span& out)const noexcept{
  if(i>=used_)return false;
  out=record_[i];return true;
 }
 constexpr A::Outcome execute(D::Context c,Op op,Ratio a,Ratio b,const P::Observation& observation,Ratio& out) noexcept{
  if(!upright(layout_)||!A::valid(scope_)||!D::valid(c)||c.kind!=D::Kind::SCALAR||
   c.source!=scope_.source||c.generation!=scope_.generation)return {Status::REJECTED,A::Admission::SCOPE_REJECTED};
  if(used_>=scope_.quota)return {Status::HOLD,A::Admission::CAPACITY_HOLD};
  if(c.ticket!=scope_.first_ticket+used_)return {Status::REJECTED,A::Admission::SCOPE_REJECTED};
  B::LEDGER next{};
  if(B::apply(budget_,B::UNIT::COUNT,B::OP::SPEND_AVAILABLE,1,next)!=B::STATUS::EXACT)
   return {Status::HOLD,A::Admission::CAPACITY_HOLD};
  Span s{};s.input={c,budget_.available};s.output={c,next.available};
  Ratio candidate{};const auto st=P::attempt(c,op,a,b,observation,candidate,s.witness);
  s.selected=bank(s.witness);reconcile(s);
  if(st!=s.witness.decision||(s.released&&!A::same(candidate,s.witness.candidate))){
   s.decision=Status::HOLD;s.released=false;
  }
  record_[used_]=s;++used_;budget_=next;
  if(s.released)out=candidate;
  return {s.decision,A::Admission::RECORDED};
 }
 constexpr bool audit(Summary& out)const noexcept{
  if(!upright(layout_)||!A::valid(scope_)||used_>scope_.quota||!B::balanced(budget_)||
   budget_.unit!=B::UNIT::COUNT||budget_.allocation!=scope_.quota||budget_.reservation||budget_.expenditure!=used_)return false;
  Summary z{};
  for(unsigned i=0;i<used_;++i){
   const auto& s=record_[i];const auto c=s.input.context;
   if(!D::valid(c)||c.kind!=D::Kind::SCALAR||c.source!=scope_.source||c.generation!=scope_.generation||
    c.ticket!=scope_.first_ticket+i||s.input.count!=scope_.quota-i||!P::audit(s.witness))return false;
   Span check=s;reconcile(check);
   if(s.decision!=check.decision||s.released!=check.released)return false;
   ++z.attempts;
   if(s.selected==Bank::CROCODILE)++z.crocodile;
   else if(s.selected==Bank::ALIGATOR)++z.aligator;
   else if(s.selected==Bank::NONE)++z.unrouted;
   else return false;
   if(!agrees(s))++z.discrepancies;
   if(s.decision==Status::PASS)++z.passed;
   else if(s.decision==Status::HOLD)++z.held;
   else if(s.decision==Status::REJECTED)++z.rejected;
   else return false;
  }
  if(z.attempts!=z.crocodile+z.aligator+z.unrouted||
   z.attempts!=z.passed+z.held+z.rejected)return false;
  out=z;return true;
 }
};
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
