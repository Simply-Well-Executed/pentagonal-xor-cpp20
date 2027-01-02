// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_PIKINGSTAR_R03.hpp"
namespace GLONASS::BIOFIZZ::PIKINGSTAR_R04 {
namespace P=PIKINGSTAR_R03;namespace A=P::A;namespace D=P::D;namespace T=P::T;
namespace C=D::C;namespace R=D::R;using T::U;using T::Ratio;using T::Op;using T::Status;
enum class Mode:unsigned { LOCAL, SIMULATED, SUPPLIED };
struct Observation {Mode mode=Mode::LOCAL;U present=31;C::FRAME frame{};};
constexpr bool valid(const Observation& o) noexcept {
 return static_cast<unsigned>(o.mode)<=2&&!(o.present&~31ULL)&&
 (o.mode!=Mode::LOCAL||o.present==31);
}
enum class Stage:unsigned { ADMISSION, DAGGER, CROWN, WIDE, COMPARE };
struct Evidence {
 D::Context context{};Op op{};Ratio lhs{},rhs{},candidate{},reference{};
 Observation requested{};C::FRAME observed{};C::BASE recovered{};
 D::Reason reason{};D::Receipt route{};
 C::RESULT codec=C::RESULT::HOLD;
 Stage stop=Stage::ADMISSION;
 Status execution=Status::HOLD,oracle=Status::HOLD,decision=Status::HOLD;
 bool crown_attempted{},header_match{},wide_attempted{},published{};
};
constexpr void compare(Evidence& e) noexcept {
 e.oracle=A::reference(e.op,e.lhs,e.rhs,e.reference);
 e.decision=Status::HOLD;e.published=false;
 if(e.execution==Status::REJECTED&&e.oracle==Status::REJECTED)e.decision=Status::REJECTED;
 if(e.execution==Status::PASS&&e.oracle==Status::PASS&&A::same(e.candidate,e.reference)){
  A::Entry r{};r.context=e.context;r.execution=e.execution;r.route=e.route;
  if(A::route_ok(r)){e.decision=Status::PASS;e.published=true;}
 }
 // An invalid/contradictory route tag rejects the route even if arithmetic
 // would have been defined. It is not a numerical disagreement.
 if(e.stop==Stage::CROWN&&e.execution==Status::REJECTED)e.decision=Status::REJECTED;
}
// Explicit scalar instrumented dispatch. No hidden D::eval retry.
// LOCAL is an in-process roundtrip, SIMULATED poisons absent slots, SUPPLIED
// uses caller observation verbatim. Neither mode proves hardware loss or
// authenticity. Trusted expected tag is derived from admitted context.
constexpr Status attempt(D::Context c,Op op,Ratio a,Ratio b,const Observation& observation,
 Ratio& out,Evidence& evidence) noexcept {
 Evidence e{};e.context=c;e.op=op;e.lhs=a;e.rhs=b;e.requested=observation;
 if(!D::valid(c)||c.kind!=D::Kind::SCALAR||!D::operation(op)||!valid(observation)||
 !a.d||!b.d||(op==Op::DIV&&!b.n)){
  e.execution=Status::REJECTED;e.oracle=A::reference(op,a,b,e.reference);
  e.decision=Status::REJECTED;evidence=e;return e.decision;
 }
 e.reason=D::Reason::INDUCED;
 if(c.policy==D::Policy::AUTO){
  Ratio x{},y{},z{};e.reason=D::Reason::WIDTH;
  if(T::admit(a.n,a.d,x)==Status::PASS&&T::admit(b.n,b.d,y)==Status::PASS){
   e.reason=D::Reason::INTERMEDIATE;
   if(T::arithmetic(op,x,y,z)==Status::PASS){
    e.stop=Stage::DAGGER;e.reason={};e.execution=Status::PASS;e.candidate=z;
    e.route={c,D::Route::DAGGER,{},0};compare(e);
    if(e.published)out=e.candidate;
    evidence=e;return e.decision;
   }
  }
 }
 e.stop=Stage::CROWN;e.crown_attempted=true;
 if(observation.mode==Mode::SUPPLIED)e.observed=observation.frame;
 else {
  if(D::seal(c,op,e.reason,e.observed)!=Status::PASS){
   e.execution=Status::REJECTED;compare(e);evidence=e;return e.decision;
  }
  if(observation.mode==Mode::SIMULATED)
   for(unsigned k=0;k<5;++k)if(!(observation.present&(1ULL<<k)))
    for(unsigned j=0;j<11;++j)e.observed.byte[k*11+j]=0xa5;
 }
 e.codec=C::recover(e.observed,observation.present,e.recovered);
 if(e.codec==C::RESULT::HOLD||e.codec==C::RESULT::REJECTED){
  e.execution=e.codec==C::RESULT::HOLD?Status::HOLD:Status::REJECTED;
  compare(e);evidence=e;return e.decision;
 }
 e.header_match=C::same(e.recovered,D::tag(c,op,e.reason));
 if(!e.header_match){e.execution=Status::REJECTED;compare(e);evidence=e;return e.decision;}
 e.stop=Stage::WIDE;e.wide_attempted=true;
 R::RATIONAL<2> x{},y{},z{};
 if(R::make(a.n<0,T::mag(a.n),a.d,x)==R::STATE::EXACT&&
 R::make(b.n<0,T::mag(b.n),b.d,y)==R::STATE::EXACT){
  e.execution=D::wide(op,x,y,z);
  if(e.execution==Status::PASS)e.execution=D::A::narrow(z,e.candidate);
 }
 if(e.execution==Status::PASS)e.route={c,D::Route::JIE_WIDE,e.reason,D::wide_label};
 compare(e);if(e.published)out=e.candidate;
 evidence=e;return e.decision;
}
constexpr bool frame_equal(const C::FRAME& a,const C::FRAME& b) noexcept {
 for(unsigned i=0;i<55;++i)if(a.byte[i]!=b.byte[i])return false;return true;
}
constexpr bool audit(const Evidence& e) noexcept {
 Evidence q{};Ratio out{};attempt(e.context,e.op,e.lhs,e.rhs,e.requested,out,q);
 return A::same(e.candidate,q.candidate)&&A::same(e.reference,q.reference)&&
 frame_equal(e.observed,q.observed)&&C::same(e.recovered,q.recovered)&&
 P::same_route(e.route,q.route)&&e.reason==q.reason&&e.codec==q.codec&&
 e.stop==q.stop&&e.execution==q.execution&&e.oracle==q.oracle&&e.decision==q.decision&&
 e.crown_attempted==q.crown_attempted&&e.header_match==q.header_match&&
 e.wide_attempted==q.wide_attempted&&e.published==q.published;
}
// Per-object replay boundary only. Not durable anti-rollback.
// Sequential ticket admission counts failed routes as attempts.
class Journal {
 A::Scope scope_{};Evidence record_[A::capacity]{};unsigned used_{};
public:
 explicit constexpr Journal(A::Scope s) noexcept:scope_(s){}
 constexpr unsigned size()const noexcept{return used_;}
 constexpr bool read(unsigned i,Evidence& out)const noexcept{
  if(i>=used_)return false;out=record_[i];return true;
 }
 constexpr A::Outcome execute(D::Context c,Op op,Ratio a,Ratio b,const Observation& observation,Ratio& out) noexcept{
  if(!A::valid(scope_)||!D::valid(c)||c.kind!=D::Kind::SCALAR||c.source!=scope_.source||c.generation!=scope_.generation)
   return {Status::REJECTED,A::Admission::SCOPE_REJECTED};
  if(used_>=scope_.quota)return {Status::HOLD,A::Admission::CAPACITY_HOLD};
  if(c.ticket!=scope_.first_ticket+used_)return {Status::REJECTED,A::Admission::SCOPE_REJECTED};
  const auto s=attempt(c,op,a,b,observation,out,record_[used_]);++used_;
  return {s,A::Admission::RECORDED};
 }
 constexpr bool audit()const noexcept{
  if(!A::valid(scope_)||used_>scope_.quota)return false;
  for(unsigned i=0;i<used_;++i){
   const auto& e=record_[i];
   if(e.context.source!=scope_.source||e.context.generation!=scope_.generation||
   e.context.ticket!=scope_.first_ticket+i||!PIKINGSTAR_R04::audit(e))return false;
  }
  return true;
 }
};
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
