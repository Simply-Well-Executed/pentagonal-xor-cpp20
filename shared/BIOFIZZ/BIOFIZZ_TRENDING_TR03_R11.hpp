/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_TRENDING_XX_R10.hpp"
namespace GLONASS::BIOFIZZ::TRENDING_TR03_R11 {
namespace B=TRENDING_XX_R10;namespace R=B::R;namespace T=B::T;
using W=long long;
inline constexpr unsigned complete=511;
inline constexpr W bound=1000000;
enum class Fit { missing,inside,outside };
enum class Control { unavailable,agree_accept,agree_reject,false_positive,false_negative };
struct Request {
 unsigned long long source{},generation{};
 W x[3]{};
 int y[9]{};
 unsigned present{};
 unsigned tolerance{}; // absolute source units, declared before scan
};
struct Row {
 Fit fit{};
 W denominator{},prediction_numerator{},residual_numerator{},slope_numerator{};
};
struct Report {
 Request input{};Row row[3]{};R::Summary crown{};
 bool crown_available{},all_rows_observed{},all_rows_inside{};
 Control sexy_vs_linear{};
};
constexpr bool admissible(const Request& q) noexcept {
 if(!q.source||!q.generation||(q.present&~complete)||q.tolerance>bound)return false;
 for(unsigned i=0;i<3;++i)if(q.x[i]<-bound||q.x[i]>bound||(i&&q.x[i]<=q.x[i-1]))return false;
 for(unsigned i=0;i<9;++i)if(q.y[i]<-bound||q.y[i]>bound)return false;
 return true;
}
// Train on the first two coordinates only. Predict the third exactly.
// Residual = observation minus prediction, never sign-stripped.
constexpr Row evaluate_row(const Request& q,unsigned i) noexcept {
 Row r{};if(i>=3||!admissible(q)||((q.present>>(3*i))&7u)!=7u)return r;
 const W a=q.y[3*i],b=q.y[3*i+1],c=q.y[3*i+2];
 const W dx=q.x[1]-q.x[0],span=q.x[2]-q.x[0];
 r.denominator=dx;r.slope_numerator=b-a;
 r.prediction_numerator=a*dx+(b-a)*span;
 r.residual_numerator=c*dx-r.prediction_numerator;
 const W limit=static_cast<W>(q.tolerance)*dx;
 r.fit=(r.residual_numerator>=-limit&&r.residual_numerator<=limit)?Fit::inside:Fit::outside;
 return r;
}
constexpr Control compare(bool available,bool sexy,bool linear) noexcept {
 if(!available)return Control::unavailable;
 return sexy?(linear?Control::agree_accept:Control::false_positive):
             (linear?Control::false_negative:Control::agree_reject);
}
// Reference target is the declared finite linear-holdout rule, not real-world truth.
// Report CROWN separately; never discard a measured value or impute a missing one.
constexpr bool evaluate(const Request& q,Report& out) noexcept {
 if(!admissible(q))return false;
 Report r{};r.input=q;r.all_rows_observed=true;r.all_rows_inside=true;
 for(unsigned i=0;i<3;++i){
  r.row[i]=evaluate_row(q,i);
  if(r.row[i].fit==Fit::missing)r.all_rows_observed=false;
  if(r.row[i].fit!=Fit::inside)r.all_rows_inside=false;
 }
 if(q.present==complete){
  R::Values values{};for(unsigned i=0;i<9;++i)values.lane[i]=q.y[i];
  R::Encoded e{};
  if(R::encode(values,e)){
   if(!R::scan(e.frame,r.crown))return false;
   r.crown_available=true;
  }
 }
 r.sexy_vs_linear=compare(r.crown_available&&r.all_rows_observed,r.crown.sexy!=0,r.all_rows_inside);
 out=r;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,STATISTICAL_VALIDATED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
