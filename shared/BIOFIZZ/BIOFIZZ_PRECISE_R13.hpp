/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_TARGETTING_TR04_R12.hpp"
namespace GLONASS::BIOFIZZ::PRECISE_R13 {
namespace T=TARGETTING_TR04_R12;namespace V=T::V;namespace B=T::B;
using W=T::W;using U=T::U;using Status=T::Status;
enum class Verdict { pending,BULLSEYE,BULLHORN,MISS,UNOBSERVED,CANCELLED };
constexpr bool hit(Verdict v) noexcept {return v==Verdict::BULLSEYE||v==Verdict::BULLHORN;}
// Exact residual numerator on positive denominator; no abs overflow, no rounding.
// Explicit finite bounds inherited from the TARGETTING coordinate domain.
constexpr bool classify(W residual,W denominator,unsigned tolerance,Verdict& out) noexcept {
 if(denominator<=0||denominator>2*V::bound||tolerance>V::bound||
 residual<-10000000000000LL||residual>10000000000000LL)return false;
 const W m=static_cast<W>(tolerance)*denominator;
 out=residual==0?Verdict::BULLSEYE:residual>=-m&&residual<=m?Verdict::BULLHORN:Verdict::MISS;
 return true;
}
constexpr bool classify(const T::Entry& e,Verdict& out) noexcept {
 if(!T::audit(e))return false;
 Verdict v{};
 switch(e.verdict){
  case T::Verdict::pending:v=Verdict::pending;break;
  case T::Verdict::CANCELLED:v=Verdict::CANCELLED;break;
  case T::Verdict::UNOBSERVED:v=Verdict::UNOBSERVED;break;
  case T::Verdict::HIT:case T::Verdict::MISS:
   if(!classify(e.residual,e.target.denominator,e.target.input.tolerance,v)||
      hit(v)!=(e.verdict==T::Verdict::HIT))return false;
   break;
  default:return false;
 }
 out=v;return true;
}
struct Entry {T::Entry source{};Verdict verdict{};};
constexpr bool refine(const T::Entry& e,Entry& out) noexcept {
 Entry p{};p.source=e;if(!classify(e,p.verdict))return false;out=p;return true;
}
constexpr bool audit(const Entry& e) noexcept {Verdict v{};return classify(e.source,v)&&v==e.verdict;}
struct Summary {unsigned staged{},bullseye{},bullhorn{},miss{},unobserved{},cancelled{},pending{};};
constexpr void count(Summary& s,Verdict v) noexcept {
 ++s.staged;
 switch(v){
  case Verdict::BULLSEYE:++s.bullseye;break;
  case Verdict::BULLHORN:++s.bullhorn;break;
  case Verdict::MISS:++s.miss;break;
  case Verdict::UNOBSERVED:++s.unobserved;break;
  case Verdict::CANCELLED:++s.cancelled;break;
  case Verdict::pending:++s.pending;break;
 }
}
class Ledger {
 T::Ledger prior_;
public:
 explicit constexpr Ledger(T::Scope s) noexcept:prior_(s){}
 constexpr Status stage(const T::Request& q) noexcept {return prior_.stage(q);}
 constexpr Status observe(const T::Observation& o) noexcept {return prior_.observe(o);}
 constexpr Status cancel(U s,U g,U t) noexcept {return prior_.cancel(s,g,t);}
 constexpr bool read(unsigned i,Entry& out)const noexcept {
  T::Entry e{};return prior_.read(i,e)&&refine(e,out);
 }
 constexpr bool audit(Summary& out)const noexcept {
  T::Summary before{};if(!prior_.audit(before))return false;
  Summary s{};
  for(unsigned i=0;i<before.staged;++i){Entry e{};if(!read(i,e)||!PRECISE_R13::audit(e))return false;count(s,e.verdict);}
  if(s.staged!=before.staged||s.bullseye+s.bullhorn!=before.hit||s.miss!=before.miss||
   s.unobserved!=before.unobserved||s.cancelled!=before.cancelled||s.pending!=before.pending)return false;
  out=s;return true;
 }
 constexpr Status publish()const noexcept {return prior_.publish();}
};
static_assert(sizeof(Ledger)<65536);
struct TrendReview {V::Report source{};Verdict row[3]{};Summary summary{};};
constexpr bool review(const V::Request& q,TrendReview& out) noexcept {
 TrendReview r{};if(!V::evaluate(q,r.source))return false;
 for(unsigned i=0;i<3;++i){
  const auto& z=r.source.row[i];
  if(z.fit==V::Fit::missing)r.row[i]=Verdict::UNOBSERVED;
  else if(!classify(z.residual_numerator,z.denominator,q.tolerance,r.row[i])||
   hit(r.row[i])!=(z.fit==V::Fit::inside))return false;
  count(r.summary,r.row[i]);
 }
 out=r;return true;
}
struct CrownReview {T::CrownReview source{};Entry row[3]{};Summary summary{};};
constexpr bool review(const B::Request& q,const B::Preview& p,unsigned tolerance,CrownReview& out) noexcept {
 CrownReview r{};if(!T::review(q,p,tolerance,r.source))return false;
 for(unsigned i=0;i<3;++i){if(!refine(r.source.row[i],r.row[i]))return false;count(r.summary,r.row[i].verdict);}
 out=r;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,STATISTICAL_VALIDATED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
