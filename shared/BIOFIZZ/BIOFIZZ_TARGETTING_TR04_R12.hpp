/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_TRENDING_TR03_R11.hpp"
namespace GLONASS::BIOFIZZ::TARGETTING_TR04_R12 {
namespace V=TRENDING_TR03_R11;namespace B=V::B;
using W=long long;using U=unsigned long long;
inline constexpr unsigned capacity=16;
enum class Status { PASS,HOLD,REJECTED };
enum class Verdict { pending,HIT,MISS,UNOBSERVED,CANCELLED };
struct Scope {U source{},generation{},first_ticket{};unsigned quota{};};
constexpr bool valid(Scope s) noexcept {
 return s.source&&s.generation&&s.first_ticket&&s.quota&&s.quota<=capacity&&s.first_ticket<=~0ULL-(s.quota-1);
}
struct Request {
 U source{},generation{},ticket{},axis{},unit{};
 W x[3]{};int training[2]{};unsigned tolerance{};
};
constexpr bool bounded(W n) noexcept {return n>=-V::bound&&n<=V::bound;}
constexpr bool valid(const Request& q) noexcept {
 if(!q.source||!q.generation||!q.ticket||!q.axis||!q.unit||q.tolerance>V::bound)return false;
 return bounded(q.x[0])&&bounded(q.x[1])&&bounded(q.x[2])&&
 q.x[0]<q.x[1]&&q.x[1]<q.x[2]&&bounded(q.training[0])&&bounded(q.training[1]);
}
struct Target {Request input{};W denominator{},prediction{},lower{},upper{};};
constexpr bool plan(const Request& q,Target& out) noexcept {
 if(!valid(q))return false;
 Target t{};t.input=q;t.denominator=q.x[1]-q.x[0];
 const W slope=static_cast<W>(q.training[1])-q.training[0];
 t.prediction=static_cast<W>(q.training[0])*t.denominator+slope*(q.x[2]-q.x[0]);
 const W margin=static_cast<W>(q.tolerance)*t.denominator;
 t.lower=t.prediction-margin;t.upper=t.prediction+margin;
 out=t;return true;
}
constexpr bool audit(const Target& t) noexcept {
 const auto& q=t.input;if(!valid(q))return false;
 // Alternate form: extrapolate from the second training point.
 const W dx=q.x[1]-q.x[0],p=static_cast<W>(q.training[1])*dx+
 (static_cast<W>(q.training[1])-q.training[0])*(q.x[2]-q.x[1]);
 const W m=static_cast<W>(q.tolerance)*dx;
 return t.denominator==dx&&t.prediction==p&&t.lower==p-m&&t.upper==p+m;
}
struct Observation {U source{},generation{},ticket{},axis{},unit{};W x{};bool present{};int value{};};
struct Entry {Target target{};Observation observation{};Verdict verdict{};W residual{};};
constexpr bool bound_to(const Target& t,const Observation& o) noexcept {
 const auto& q=t.input;
 return o.source==q.source&&o.generation==q.generation&&o.ticket==q.ticket&&o.axis==q.axis&&o.unit==q.unit&&o.x==q.x[2];
}
constexpr bool score(const Target& t,const Observation& o,Entry& out) noexcept {
 if(!audit(t)||!bound_to(t,o)||(!o.present&&o.value!=0)||(o.present&&!bounded(o.value)))return false;
 Entry e{};e.target=t;e.observation=o;e.verdict=Verdict::UNOBSERVED;
 if(o.present){
  const W actual=static_cast<W>(o.value)*t.denominator;
  e.residual=actual-t.prediction;
  e.verdict=actual>=t.lower&&actual<=t.upper?Verdict::HIT:Verdict::MISS;
 }
 out=e;return true;
}
constexpr bool empty(const Observation& o) noexcept {
 return !o.source&&!o.generation&&!o.ticket&&!o.axis&&!o.unit&&!o.x&&!o.present&&!o.value;
}
constexpr bool audit(const Entry& e) noexcept {
 if(!audit(e.target))return false;
 if(e.verdict==Verdict::pending||e.verdict==Verdict::CANCELLED)return empty(e.observation)&&e.residual==0;
 const auto& o=e.observation;const auto& t=e.target;
 if(!bound_to(t,o))return false;
 if(!o.present)return o.value==0&&e.verdict==Verdict::UNOBSERVED&&e.residual==0;
 if(!bounded(o.value))return false;
 const W r=static_cast<W>(o.value)*t.denominator-t.prediction;
 const W m=static_cast<W>(t.input.tolerance)*t.denominator;
 return e.residual==r&&e.verdict==(r>=-m&&r<=m?Verdict::HIT:Verdict::MISS);
}
struct Summary {unsigned staged{},hit{},miss{},unobserved{},cancelled{},pending{};};
class Ledger {
 Scope scope_{};Entry entry_[capacity]{};unsigned used_{};
 constexpr bool in_scope(const Request& q)const noexcept {
  return valid(scope_)&&q.source==scope_.source&&q.generation==scope_.generation;
 }
public:
 explicit constexpr Ledger(Scope s) noexcept:scope_(s){}
 constexpr Status stage(const Request& q) noexcept {
  if(!in_scope(q)||!valid(q))return Status::REJECTED;
  if(used_>=scope_.quota||(used_&&entry_[used_-1].verdict==Verdict::pending))return Status::HOLD;
  if(q.ticket!=scope_.first_ticket+used_)return Status::REJECTED;
  Target t{};if(!plan(q,t)||!TARGETTING_TR04_R12::audit(t))return Status::HOLD;
  entry_[used_].target=t;++used_;return Status::PASS;
 }
 constexpr Status observe(const Observation& o) noexcept {
  if(!used_||entry_[used_-1].verdict!=Verdict::pending)return Status::REJECTED;
  Entry e{};if(!score(entry_[used_-1].target,o,e))return Status::REJECTED;
  if(!TARGETTING_TR04_R12::audit(e))return Status::HOLD;
  entry_[used_-1]=e;return Status::PASS;
 }
 // Cancel only a pending ticket. Retain the target and consume its ticket.
 constexpr Status cancel(U source,U generation,U ticket) noexcept {
  if(!used_||entry_[used_-1].verdict!=Verdict::pending||source!=scope_.source||
   generation!=scope_.generation||ticket!=entry_[used_-1].target.input.ticket)return Status::REJECTED;
  entry_[used_-1].verdict=Verdict::CANCELLED;return Status::PASS;
 }
 constexpr bool read(unsigned i,Entry& out)const noexcept {
  if(i>=used_)return false;
  out=entry_[i];return true;
 }
 constexpr bool audit(Summary& out)const noexcept {
  if(!valid(scope_)||used_>scope_.quota)return false;
  Summary s{};s.staged=used_;
  for(unsigned i=0;i<used_;++i){
   const auto& e=entry_[i];const auto& q=e.target.input;
   if(!in_scope(q)||q.ticket!=scope_.first_ticket+i||!TARGETTING_TR04_R12::audit(e))return false;
   switch(e.verdict){
    case Verdict::HIT:++s.hit;break;
    case Verdict::MISS:++s.miss;break;
    case Verdict::UNOBSERVED:++s.unobserved;break;
    case Verdict::CANCELLED:++s.cancelled;break;
    case Verdict::pending:if(i+1!=used_)return false;++s.pending;break;
    default:return false;
   }
  }
  if(s.staged!=s.hit+s.miss+s.unobserved+s.cancelled+s.pending)return false;
  out=s;return true;
 }
 // No runtime consumer publication is authorized in this revision.
 constexpr Status publish()const noexcept {return Status::HOLD;}
};
static_assert(sizeof(Ledger)<65536);
// Retrospective bridge, not a blind prediction: R10 already contains all points.
struct CrownReview {V::Report reference{};Entry row[3]{};};
constexpr bool review(const B::Request& q,const B::Preview& p,unsigned tolerance,CrownReview& out) noexcept {
 if(!B::audit(q,p))return false;
 V::Request v{};v.source=q.source;v.generation=q.generation;v.present=V::complete;v.tolerance=tolerance;
 const W step=q.axis==B::Axis::income_quintile?2:1;
 v.x[0]=1;v.x[1]=1+step;v.x[2]=1+2*step;
 for(unsigned i=0;i<9;++i)v.y[i]=q.observations.lane[i];
 CrownReview r{};if(!V::evaluate(v,r.reference)||!r.reference.crown_available||!B::same_summary(p.summary,r.reference.crown))return false;
 for(unsigned i=0;i<3;++i){
  Request t{q.source,q.generation,i+1,static_cast<U>(q.axis),static_cast<U>(q.unit),{v.x[0],v.x[1],v.x[2]},
   {v.y[3*i],v.y[3*i+1]},tolerance};
  Target target{};if(!plan(t,target))return false;
  Observation o{t.source,t.generation,t.ticket,t.axis,t.unit,t.x[2],true,v.y[3*i+2]};
  if(!score(target,o,r.row[i])||!audit(r.row[i]))return false;
  const auto& z=r.reference.row[i];
  if(z.denominator!=target.denominator||z.prediction_numerator!=target.prediction||
   z.residual_numerator!=r.row[i].residual||(z.fit==V::Fit::inside)!=(r.row[i].verdict==Verdict::HIT))return false;
 }
 out=r;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,STATISTICAL_VALIDATED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
