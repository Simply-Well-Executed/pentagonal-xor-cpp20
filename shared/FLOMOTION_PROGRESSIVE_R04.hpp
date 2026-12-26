/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "FLOMOTION_PRECISION_R03.hpp"
// Additive progressive precision. No BIOFIZZ, hardware or publication dependency.
namespace GLONASS::FLOMOTION_PROGRESSIVE_R04 {
namespace P=FLOMOTION_PRECISION_R03;
using U=P::U;using Status=P::Status;using Interval=P::Interval;using Ratio=P::Ratio;
inline constexpr U trace_max=8,work_max=512;
enum class Reason:unsigned {WIDTH_MET,WORK_LIMIT,TERM_LIMIT,ARITHMETIC,DISAGREEMENT};
struct Request {U x_hundredths{},max_terms{},work_budget{};unsigned absolute_digits{};};
struct Attempt {
 U terms{},reserved{};
 Interval raw_D{},raw_C{},D{},C{},C_identity{};
 bool identity_available{};
};
struct Report {
 Request input{};
 U tolerance_ticks{},count{},reserved{},failed_terms{},failed_reservation{};
 bool has_enclosure{};
 Reason reason{Reason::WORK_LIMIT};
 Interval D{},C{};
 Attempt trace[trace_max]{};
};
constexpr bool request_valid(const Request& r) noexcept {
 return r.x_hundredths<=3200&&r.max_terms&&r.max_terms<=128&&r.work_budget&&
 r.work_budget<=work_max&&r.absolute_digits&&r.absolute_digits<=9;
}
constexpr bool equal(Interval a,Interval b) noexcept{return a.lo==b.lo&&a.hi==b.hi;}
constexpr bool normalized(Interval a) noexcept{return P::valid(a)&&a.hi<=P::S;}
constexpr bool width_met(const Report& z) noexcept {
 return z.has_enclosure&&normalized(z.D)&&normalized(z.C)&&
 z.D.hi-z.D.lo<=z.tolerance_ticks&&z.C.hi-z.C.lo<=z.tolerance_ticks;
}
// Structural reconciliation, not independent numerical certification.
// Reconstruct cumulative intersection and charged term-unit ledger.
constexpr bool audit(const Report& z) noexcept {
 if(!request_valid(z.input)||z.count>trace_max||z.reserved>z.input.work_budget||
 z.has_enclosure!=(z.count!=0))return false;
 U tol{};if(!P::power10(12-z.input.absolute_digits,tol)||tol!=z.tolerance_ticks)return false;
 const bool high=z.input.x_hundredths<=100;
 Interval d{0,P::S},c{0,P::S};
 U previous=0,total=0;
 for(U i=0;i<z.count;++i){
  const auto& a=z.trace[i];
  if(!a.terms||a.terms>z.input.max_terms||a.terms<=previous||
   (high&&(a.terms!=i+1||a.terms>7))||a.reserved!=(high?1:a.terms+1)||
   a.identity_available==high||!normalized(a.raw_D)||!normalized(a.raw_C))return false;
  if(a.identity_available){
   Interval check{};
   if(!P::intersect(a.raw_C,a.C_identity,check)||!equal(check,a.raw_C))return false;
  }
  if(!P::intersect(d,a.raw_D,d)||!P::intersect(c,a.raw_C,c)||
   !equal(d,a.D)||!equal(c,a.C))return false;
  total+=a.reserved;previous=a.terms;
  if(i+1<z.count&&d.hi-d.lo<=tol&&c.hi-c.lo<=tol)return false;
 }
 const bool failed=z.reason==Reason::ARITHMETIC||z.reason==Reason::DISAGREEMENT;
 if(failed){
  if(!z.failed_terms||z.failed_terms<=previous||z.failed_terms>z.input.max_terms||
   (high&&(z.failed_terms!=previous+1||z.failed_terms>7))||
   z.failed_reservation!=(high?1:z.failed_terms+1))return false;
 }else if(z.failed_terms||z.failed_reservation)return false;
 if(total+z.failed_reservation!=z.reserved)return false;
 if(z.has_enclosure&&(!equal(d,z.D)||!equal(c,z.C)))return false;
 if(!z.has_enclosure&&(!equal(z.D,{})||!equal(z.C,{})))return false;
 if(z.reason==Reason::WIDTH_MET)return width_met(z);
 if(z.reason!=Reason::WORK_LIMIT&&z.reason!=Reason::TERM_LIMIT&&!failed)return false;
 return !width_met(z);
}
constexpr Status finish(Report& z,Reason reason,Report& out) noexcept {
 z.reason=reason;
 if(!audit(z))return Status::HOLD;
 out=z;return reason==Reason::WIDTH_MET?Status::PASS:Status::HOLD;
}
constexpr bool append(Report& z,U n,U charge,Interval d,Interval c,
 bool identity,Interval id) noexcept {
 if(z.count>=trace_max||!normalized(d)||!normalized(c))return false;
 Attempt a{};a.terms=n;a.reserved=charge;a.raw_D=d;a.raw_C=c;
 a.identity_available=identity;a.C_identity=id;
 const Interval old_d=z.has_enclosure?z.D:Interval{0,P::S};
 const Interval old_c=z.has_enclosure?z.C:Interval{0,P::S};
 if(!P::intersect(old_d,d,a.D)||!P::intersect(old_c,c,a.C))return false;
 z.trace[z.count++]=a;z.D=a.D;z.C=a.C;z.has_enclosure=true;return true;
}
constexpr Status fail(Report& z,U n,U charge,Reason reason,Report& out) noexcept {
 z.failed_terms=n;z.failed_reservation=charge;return finish(z,reason,out);
}
// D coefficient magnitudes B_(2n)/(2n)! * 3/(2n+3), n=1..7.
// C coefficient magnitude is (2n-1) times D; signs are opposite.
// Adjacent partial sums enclose the alternating remainder for 0<=x<=1.
inline constexpr U numerator[7]={1,1,1,1,1,691,1};
inline constexpr U denominator[7]={20,1680,90720,4435200,207567360,6538371840000ULL,423437414400ULL};
constexpr Status series(Report& z,Report& out) noexcept {
 const Interval x{z.input.x_hundredths*(P::S/100),z.input.x_hundredths*(P::S/100)};
 Interval x2{},power=P::one,d{},c=P::one,linear{};
 // For admitted x these initial operations cannot overflow; if violated,
 // no diagnostic enclosure is fabricated.
 if(!P::mul(x,x,x2)||!P::fraction(x,3,8,linear)||!P::subtract(P::one,linear,d))return Status::HOLD;
 const U cap=z.input.max_terms<7?z.input.max_terms:7;
 for(U n=1;n<=cap;++n){
  if(z.reserved==z.input.work_budget)return finish(z,Reason::WORK_LIMIT,out);
  ++z.reserved;
  const Interval old_d=d,old_c=c;
  Interval dt{},ct{};
  if(!P::mul(power,x2,power)||!P::fraction(power,numerator[n-1],denominator[n-1],dt)||
   !P::fraction(power,numerator[n-1]*(2*n-1),denominator[n-1],ct))
   return fail(z,n,1,Reason::ARITHMETIC,out);
  if(n&1){
   if(!P::add(d,dt,d)||!P::subtract(c,ct,c))return fail(z,n,1,Reason::ARITHMETIC,out);
  }else if(!P::subtract(d,dt,d)||!P::add(c,ct,c))return fail(z,n,1,Reason::ARITHMETIC,out);
  Interval bd=(n&1)?Interval{old_d.lo,d.hi}:Interval{d.lo,old_d.hi};
  Interval bc=(n&1)?Interval{c.lo,old_c.hi}:Interval{old_c.lo,c.hi};
  if(!P::intersect(bd,{0,P::S},bd)||!P::intersect(bc,{0,P::S},bc)||
   !append(z,n,1,bd,bc,false,{}))return fail(z,n,1,Reason::DISAGREEMENT,out);
  if(width_met(z))return finish(z,Reason::WIDTH_MET,out);
 }
 return finish(z,Reason::TERM_LIMIT,out);
}
// Exponential route retains R03 exactly. Each invocation reserves m+1
// term-pair evaluations (m retained + one tail bound). Repeated work is
// charged again. Other arithmetic is not included in this work metric.
constexpr Status exponential(Report& z,Report& out) noexcept {
 U next=1,previous=0;
 for(U i=0;i<trace_max;++i){
  const U remaining=z.input.work_budget-z.reserved;
  if(remaining<=1)return finish(z,Reason::WORK_LIMIT,out);
  if(next>remaining-1)next=remaining-1;
  if(next<=previous)return finish(z,Reason::WORK_LIMIT,out);
  const U charge=next+1;z.reserved+=charge;
  P::Debye result{};
  const auto s=P::debye(z.input.x_hundredths,next,z.input.absolute_digits,result);
  if(s==Status::REJECTED||result.x_hundredths!=z.input.x_hundredths||
   result.terms!=next||result.digits!=z.input.absolute_digits||
   result.tolerance_ticks!=z.tolerance_ticks||!result.identity_available||
   result.route!=P::Route::EXPONENTIAL)
   return fail(z,next,charge,Reason::ARITHMETIC,out);
  if(!append(z,next,charge,result.D,result.C,true,result.C_identity))
   return fail(z,next,charge,Reason::DISAGREEMENT,out);
  if(width_met(z))return finish(z,Reason::WIDTH_MET,out);
  if(next==z.input.max_terms)return finish(z,Reason::TERM_LIMIT,out);
  previous=next;next=next*2;
  if(next>z.input.max_terms)next=z.input.max_terms;
 }
 return finish(z,Reason::TERM_LIMIT,out);
}
constexpr Status evaluate(const Request& r,Report& out) noexcept {
 if(!request_valid(r))return Status::REJECTED;
 Report z{};z.input=r;
 if(!P::power10(12-r.absolute_digits,z.tolerance_ticks))return Status::REJECTED;
 return r.x_hundredths<=100?series(z,out):exponential(z,out);
}
// THERMITE: fixed modeled conductance and temperature difference. Horizon is
// the declared integer-ms search domain, not a control command or prediction.
struct Boundary {
 P::O::Transfer horizon{};
 U upper_mj{},last_allowed_ms{},first_exceeded_ms{};
 bool has_exceeded{},exact_contact{};
 Ratio last_heat{},first_heat{};
};
constexpr Status boundary(const P::O::Transfer& t,U upper_mj,Boundary& out) noexcept {
 if(!P::K::T::temperature(t.hot_mk)||!P::K::T::temperature(t.cold_mk)||
 t.hot_mk<t.cold_mk||t.conductance_mw_per_k>P::K::T::LIMIT||
 t.duration_ms>P::K::T::LIMIT||!upper_mj||upper_mj>P::K::T::LIMIT)return Status::REJECTED;
 Boundary z{};z.horizon=t;z.upper_mj=upper_mj;
 // Both products fit: temperature and G <=10^9, U<=10^9.
 const U slope=(t.hot_mk-t.cold_mk)*t.conductance_mw_per_k;
 const U limit=upper_mj*1000000ULL;
 const U end=slope?limit/slope:t.duration_ms;
 z.last_allowed_ms=end<t.duration_ms?end:t.duration_ms;
 z.has_exceeded=z.last_allowed_ms<t.duration_ms;
 if(z.has_exceeded)z.first_exceeded_ms=z.last_allowed_ms+1;
 auto last=t;last.duration_ms=z.last_allowed_ms;
 int cmp=0;
 if(!P::H::heat(last,z.last_heat)||!P::O::compare(z.last_heat,{upper_mj,1},cmp)||cmp>0)return Status::HOLD;
 z.exact_contact=cmp==0;
 if(z.has_exceeded){
  auto first=t;first.duration_ms=z.first_exceeded_ms;
  if(!P::H::heat(first,z.first_heat)||!P::O::compare(z.first_heat,{upper_mj,1},cmp)||cmp<=0)return Status::HOLD;
 }
 // Check quotient boundary independently via exact bounded products.
 if(slope&&z.last_allowed_ms>limit/slope)return Status::HOLD;
 if(z.has_exceeded&&(!slope||z.first_exceeded_ms<=limit/slope))return Status::HOLD;
 if(z.exact_contact!=(slope!=0&&z.last_allowed_ms==limit/slope&&limit%slope==0))return Status::HOLD;
 out=z;return Status::PASS;
}
// Discrete inverse only: enumerate every admitted tenth-second grid point.
// Empty set is a valid result, not a fabricated continuous root.
struct Inverse {Ratio target{};U count{},tested{};U tick[101]{};};
constexpr Status inverse_prism(Ratio target,Inverse& out) noexcept {
 Inverse z{};if(!P::O::reduce(target,z.target))return Status::REJECTED;
 for(U i=0;i<=100;++i){
  P::Prism p{};if(P::prism(i,p)!=Status::PASS)return Status::HOLD;
  ++z.tested;
  if(P::O::equal(p.area_squared,z.target))z.tick[z.count++]=i;
 }
 out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
} // namespace GLONASS::FLOMOTION_PROGRESSIVE_R04
