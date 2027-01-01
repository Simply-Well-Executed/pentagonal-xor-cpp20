// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_TYEAR_R40.hpp"
namespace GLONASS::BIOFIZZ::ACCOUNTABILITY_R01 {
namespace D=TYEAR_R39;namespace T=D::T;namespace R=D::R;namespace B=D::B;
using T::U;using T::I;using T::Ratio;using T::Op;using T::Status;
inline constexpr unsigned capacity=64;
struct Scope {U source{},generation{},first_ticket{};unsigned quota{};};
constexpr bool valid(Scope s) noexcept {
 return s.source&&s.generation&&s.first_ticket&&s.quota&&s.quota<=capacity&&
 s.first_ticket<=~0ULL-(s.quota-1);
}
constexpr bool same(Ratio a,Ratio b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool same(D::Context a,D::Context b) noexcept {
 return a.source==b.source&&a.generation==b.generation&&a.ticket==b.ticket&&a.kind==b.kind&&a.policy==b.policy;
}
constexpr bool known(Status s) noexcept {return s==Status::PASS||s==Status::HOLD||s==Status::REJECTED;}
// Separate expanded-capacity reference path, not the DAGGER bounded kernel.
// 5x32 bits covers two 64-bit input products and their carry. The reference
// shares INFINITI_RATIONAL with the production wide path; not independent PENCE.
constexpr Status reference(Op op,Ratio a,Ratio b,Ratio& out) noexcept {
 if(!D::operation(op)||!a.d||!b.d||(op==Op::DIV&&!b.n))return Status::REJECTED;
 R::RATIONAL<5> x{},y{},z{};
 if(R::make(a.n<0,T::mag(a.n),a.d,x)!=R::STATE::EXACT||
 R::make(b.n<0,T::mag(b.n),b.d,y)!=R::STATE::EXACT)return Status::HOLD;
 const auto s=op==Op::ADD?R::sum(x,y,z):op==Op::SUB?R::difference(x,y,z):
 op==Op::MUL?R::product(x,y,z):R::quotient(x,y,z);
 if(s!=R::STATE::EXACT)return s==R::STATE::UNDEFINED?Status::REJECTED:Status::HOLD;
 for(unsigned i=2;i<5;++i)if(z.numerator.limb[i]||z.denominator.limb[i])return Status::HOLD;
 const U n=U(z.numerator.limb[0])|(U(z.numerator.limb[1])<<32);
 const U d=U(z.denominator.limb[0])|(U(z.denominator.limb[1])<<32);
 if(n>static_cast<U>(T::limit)||d>static_cast<U>(T::limit)||!d)return Status::HOLD;
 out={z.negative?-static_cast<I>(n):static_cast<I>(n),d};return Status::PASS;
}
enum class Finding:unsigned { MATCH, LIMIT, DISCREPANCY };
struct Entry {
 D::Context context{};Op op{};Ratio lhs{},rhs{},candidate{},reference_value{};
 Status execution=Status::HOLD,oracle=Status::HOLD,decision=Status::HOLD;
 Finding finding=Finding::LIMIT;D::Receipt route{};
 U budget_before{},budget_after{};bool published{};
};
constexpr bool route_ok(const Entry& e) noexcept {
 if(e.execution!=Status::PASS)return e.route.route==D::Route{}&&e.route.label==0;
 if(!same(e.route.context,e.context))return false;
 if(e.route.route==D::Route::DAGGER)
  return e.context.policy==D::Policy::AUTO&&e.route.label==0&&e.route.reason==D::Reason{};
 if(e.route.route!=D::Route::JIE_WIDE||e.route.label!=D::wide_label||!D::reason_valid(e.route.reason))return false;
 return (e.context.policy==D::Policy::INDUCE_JIE)==(e.route.reason==D::Reason::INDUCED);
}
constexpr void reconcile(Entry& e) noexcept {
 e.published=false;
 if(!known(e.execution)||!known(e.oracle)||!route_ok(e)){
  e.finding=Finding::DISCREPANCY;e.decision=Status::HOLD;return;
 }
 if(e.execution==Status::PASS&&e.oracle==Status::PASS&&same(e.candidate,e.reference_value)){
  e.finding=Finding::MATCH;e.decision=Status::PASS;e.published=true;return;
 }
 if(e.execution==Status::REJECTED&&e.oracle==Status::REJECTED){
  e.finding=Finding::MATCH;e.decision=Status::REJECTED;return;
 }
 if(e.execution==Status::HOLD&&e.oracle==Status::HOLD){
  e.finding=Finding::LIMIT;e.decision=Status::HOLD;return;
 }
 e.finding=Finding::DISCREPANCY;e.decision=Status::HOLD;
}
constexpr bool audit_entry(const Entry& e) noexcept {
 Ratio expected{};const auto s=reference(e.op,e.lhs,e.rhs,expected);
 if(s!=e.oracle||!same(expected,e.reference_value))return false;
 if(e.execution!=Status::PASS&&!same(e.candidate,Ratio{}))return false;
 Entry r=e;reconcile(r);
 return r.finding==e.finding&&r.decision==e.decision&&r.published==e.published&&
 e.budget_before>0&&e.budget_after==e.budget_before-1;
}
enum class Admission:unsigned { RECORDED, SCOPE_REJECTED, CAPACITY_HOLD };
struct Outcome {Status decision=Status::HOLD;Admission admission=Admission::CAPACITY_HOLD;};
struct Summary {unsigned attempted{},published{},held{},rejected{},discrepancies{},dagger{},jie{};};
class Ledger {
 Scope scope_{};B::LEDGER budget_{B::UNIT::COUNT,0,0,0,0};
 Entry records_[capacity]{};unsigned used_{};
public:
 explicit constexpr Ledger(Scope s) noexcept:scope_(s),
 budget_{B::UNIT::COUNT,valid(s)?s.quota:0,0,0,valid(s)?s.quota:0}{}
 constexpr unsigned size()const noexcept{return used_;}
 constexpr B::LEDGER budget()const noexcept{return budget_;}
 constexpr bool read(unsigned i,Entry& out)const noexcept {
  if(i>=used_)return false;out=records_[i];return true;
 }
 // Every in-scope attempted scalar operation consumes one COUNT even on
 // failure; scope/capacity admission failures are explicitly returned, not logged.
 // Caller must serialize access. No disk persistence or authenticated identity.
 constexpr Outcome execute(D::Context c,Op op,Ratio a,Ratio b,Ratio& out) noexcept {
  if(!valid(scope_)||!D::valid(c)||c.kind!=D::Kind::SCALAR||
   c.source!=scope_.source||c.generation!=scope_.generation)
   return {Status::REJECTED,Admission::SCOPE_REJECTED};
  if(used_>=scope_.quota)return {Status::HOLD,Admission::CAPACITY_HOLD};
  if(c.ticket!=scope_.first_ticket+used_)return {Status::REJECTED,Admission::SCOPE_REJECTED};
  B::LEDGER next{};
  if(B::apply(budget_,B::UNIT::COUNT,B::OP::SPEND_AVAILABLE,1,next)!=B::STATUS::EXACT)
   return {Status::HOLD,Admission::CAPACITY_HOLD};
  Entry e{};e.context=c;e.op=op;e.lhs=a;e.rhs=b;
  e.budget_before=budget_.available;e.budget_after=next.available;
  e.execution=D::eval(c,op,a,b,e.candidate,e.route);
  e.oracle=reference(op,a,b,e.reference_value);reconcile(e);
  records_[used_]=e;++used_;budget_=next;
  if(e.published)out=e.candidate;
  return {e.decision,Admission::RECORDED};
 }
 constexpr bool audit(Summary& out)const noexcept {
  if(!valid(scope_)||used_>scope_.quota||!B::balanced(budget_)||budget_.unit!=B::UNIT::COUNT||
   budget_.allocation!=scope_.quota||budget_.reservation||budget_.expenditure!=used_)return false;
  Summary s{};
  for(unsigned i=0;i<used_;++i){
   const auto& e=records_[i];
   if(!D::valid(e.context)||e.context.kind!=D::Kind::SCALAR||e.context.source!=scope_.source||
    e.context.generation!=scope_.generation||e.context.ticket!=scope_.first_ticket+i||
    e.budget_before!=scope_.quota-i||!audit_entry(e))return false;
   ++s.attempted;
   if(e.decision==Status::PASS)++s.published;
   else if(e.decision==Status::HOLD)++s.held;
   else ++s.rejected;
   if(e.finding==Finding::DISCREPANCY)++s.discrepancies;
   if(e.execution==Status::PASS){
    if(e.route.route==D::Route::DAGGER)++s.dagger;
    else if(e.route.route==D::Route::JIE_WIDE)++s.jie;
   }
  }
  if(s.attempted!=s.published+s.held+s.rejected)return false;
  out=s;return true;
 }
};
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
