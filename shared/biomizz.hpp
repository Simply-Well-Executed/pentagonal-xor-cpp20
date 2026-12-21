// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOMEASUREMENTS_P.hpp"
#include "CONCERTO_TEMPORAL.hpp"
#include "BIOMIZZ_ZED.hpp"
#include "FLAWLESS.hpp"
#include "BIOMIZZ_PARITY.hpp"
#include "BIOMIZZ_PRECEDENCE.hpp"
#include "BIOMIZZ_BUDGETING.hpp"
#include "BIOMIZZ_OPTIMAL.hpp"
#include "BIOMIZZ_XHTML_STRICT.hpp"
#include "BIOMIZZ_STATELESS.hpp"
#include "BIOMIZZ_PI_RECONCILIATION.hpp"
#include "BIOMIZZ_GIT_999.hpp"
#include "BIOMIZZ_JEWELS_LONGAS_TINGZ.hpp"
#include "BIOMIZZ_QSTAR_FUSION.hpp"
namespace GLONASS::BIOMIZZ {
namespace FRACTION_FOLD=::GLONASS::BIOMIZZ_JEWELS_LONGAS_TINGZ;
namespace QSTAR_FUSION=::GLONASS::BIOMIZZ_QSTAR_FUSION;
namespace GIT_999=::GLONASS::BIOMIZZ_GIT_999;
namespace PI_RECONCILIATION=::GLONASS::BIOMIZZ_PI_RECONCILIATION;
namespace STATELESS=::GLONASS::BIOMIZZ_STATELESS;
namespace XHTML_STRICT=::GLONASS::BIOMIZZ_XHTML_STRICT;
namespace OPTIMAL=::GLONASS::BIOMIZZ_OPTIMAL;
namespace BUDGETING=::GLONASS::BIOMIZZ_BUDGETING;
namespace PRECEDENCE=::GLONASS::BIOMIZZ_PRECEDENCE;
namespace PARITY=::GLONASS::BIOMIZZ_PARITY;
namespace FLAWLESS=::GLONASS::FLAWLESS;
namespace CALCU=::GLONASS::BIOMIZZ_CALCU;
namespace ZED=::GLONASS::BIOMIZZ_ZED;
namespace P=::GLONASS::BIOMEASUREMENTS_P;
namespace R=P::R;
namespace T=::GLONASS::CONCERTO::TEMPORAL;
using U=R::U;
using STATUS=P::STATUS;
using SOURCE=P::SOURCE;
template<unsigned N>using Q=R::RATIONAL<N>;
template<unsigned N>using PUBLISHING=P::PUBLISHING<N>;
template<unsigned N>using STATISTIC=P::STATISTIC<N>;
template<unsigned N>using NARRATIVE=P::NARRATIVE<N>;
using P::reconcile;using P::admit;using P::narrative;using P::precision;using P::base;
inline constexpr U MAX_ROWS=4096;
template<unsigned N>constexpr bool equal(const Q<N>& a,const Q<N>& b) noexcept {
 if(!R::accounting(a)||!R::accounting(b))return false;
 auto x=a,y=b;
 return R::normalize(x)==R::STATE::EXACT&&R::normalize(y)==R::STATE::EXACT&&
 x.negative==y.negative&&R::cmp(x.numerator,y.numerator)==0&&R::cmp(x.denominator,y.denominator)==0;
}
template<unsigned N>constexpr bool unit(const Q<N>& q) noexcept {
 return P::nonnegative(q)&&R::cmp(q.numerator,q.denominator)<=0;
}
// SIGMA and PI: finite signed sums/products, no implicit missing rows.
template<unsigned N>constexpr STATUS sigma(const Q<N>* x,U count,Q<N>& out) noexcept {
 if(count>MAX_ROWS||(!x&&count))return STATUS::REJECTED;
 if(!count)return STATUS::HOLD;
 Q<N> s{};
 for(U i=0;i<count;++i){if(!R::accounting(x[i]))return STATUS::REJECTED;
 if constexpr(N<=64){if(FRACTION_FOLD::add(s,x[i],s)!=R::STATE::EXACT)return STATUS::HOLD;}
 else if(R::sum(s,x[i],s)!=R::STATE::EXACT)return STATUS::HOLD;}
 out=s;return STATUS::EXACT;
}
template<unsigned N>constexpr STATUS pi(const Q<N>* x,U count,Q<N>& out) noexcept {
 if(count>MAX_ROWS||(!x&&count))return STATUS::REJECTED;
 if(!count)return STATUS::HOLD;
 Q<N> p{};if(R::make(false,1,1,p)!=R::STATE::EXACT)return STATUS::HOLD;
 for(U i=0;i<count;++i){if(!R::accounting(x[i]))return STATUS::REJECTED;
 if constexpr(N<=64){if(FRACTION_FOLD::multiply(p,x[i],p)!=R::STATE::EXACT)return STATUS::HOLD;}
 else if(R::product(p,x[i],p)!=R::STATE::EXACT)return STATUS::HOLD;}
 out=p;return STATUS::EXACT;
}
// Exact weighted sum and normalized weighted mean. Weights are nonnegative;
// signed observations are admitted. Zero total weight is undefined.
template<unsigned N>struct WEIGHTED {Q<N> sum{},weight{},mean{};U count{};};
template<unsigned N>constexpr STATUS weighted_sigma(const Q<N>* x,const Q<N>* weights,U count,WEIGHTED<N>& out) noexcept {
 if(count>MAX_ROWS||(!x&&count)||(!weights&&count))return STATUS::REJECTED;
 if(!count)return STATUS::HOLD;
 WEIGHTED<N> v{};
 for(U i=0;i<count;++i){
  if(!R::accounting(x[i])||!P::nonnegative(weights[i]))return STATUS::REJECTED;
  if constexpr(N<=64){
   if(FRACTION_FOLD::multiply_add(v.sum,x[i],weights[i],v.sum)!=R::STATE::EXACT||
   FRACTION_FOLD::add(v.weight,weights[i],v.weight)!=R::STATE::EXACT)return STATUS::HOLD;
  }else{
   Q<N> term{};
   if(R::product(x[i],weights[i],term)!=R::STATE::EXACT||
   R::sum(v.sum,term,v.sum)!=R::STATE::EXACT||
   R::sum(v.weight,weights[i],v.weight)!=R::STATE::EXACT)return STATUS::HOLD;
  }
 }
 if(R::zero(v.weight.numerator))return STATUS::REJECTED;
 if(R::quotient(v.sum,v.weight,v.mean)!=R::STATE::EXACT)return STATUS::HOLD;
 v.count=count;out=v;return STATUS::EXACT;
}
// THETA: immutable reference to assumptions and effective logical time.
struct THETA {SOURCE source{};U model{},assumption_set{};T::RECORD effective{};};
constexpr bool valid(const THETA& t) noexcept {
 return P::valid(t.source)&&t.model&&t.assumption_set&&
 T::assess(t.effective)==T::STATUS::EXACT&&t.source.protocol==t.effective.basis.protocol;
}
template<unsigned N>struct MOMENTS {U count{};Q<N> sum{},mean{},population_variance{},sample_variance{};bool sample_present{};};
// Two-pass exact central moments. Sample variance is absent for n=1.
template<unsigned N>constexpr STATUS moments(const Q<N>* x,U count,MOMENTS<N>& out) noexcept {
 MOMENTS<N> m{};auto s=sigma(x,count,m.sum);if(s!=STATUS::EXACT)return s;
 Q<N> n{},ss{};
 if(R::make(false,count,1,n)!=R::STATE::EXACT||R::quotient(m.sum,n,m.mean)!=R::STATE::EXACT)return STATUS::HOLD;
 for(U i=0;i<count;++i){Q<N> d{},square{};
 if(R::difference(x[i],m.mean,d)!=R::STATE::EXACT)return STATUS::HOLD;
 if constexpr(N<=64){if(FRACTION_FOLD::multiply_add(ss,d,d,ss)!=R::STATE::EXACT)return STATUS::HOLD;}
 else if(R::product(d,d,square)!=R::STATE::EXACT||R::sum(ss,square,ss)!=R::STATE::EXACT)return STATUS::HOLD;}
 if(R::quotient(ss,n,m.population_variance)!=R::STATE::EXACT)return STATUS::HOLD;
 if(count>1){if(R::make(false,count-1,1,n)!=R::STATE::EXACT||
 R::quotient(ss,n,m.sample_variance)!=R::STATE::EXACT)return STATUS::HOLD;m.sample_present=true;}
 m.count=count;out=m;return STATUS::EXACT;
}
template<unsigned N>struct COVARIANCE {Q<N> mean_x{},mean_y{},population{},sample{};U count{};bool sample_present{};};
// Paired observations in caller-aligned order; signed covariance is valid.
template<unsigned N>constexpr STATUS covariance(const Q<N>* x,const Q<N>* y,U count,COVARIANCE<N>& out) noexcept {
 COVARIANCE<N> v{};Q<N> sx{},sy{},n{},ss{};
 auto a=sigma(x,count,sx);if(a!=STATUS::EXACT)return a;
 auto b=sigma(y,count,sy);if(b!=STATUS::EXACT)return b;
 if(R::make(false,count,1,n)!=R::STATE::EXACT||
 R::quotient(sx,n,v.mean_x)!=R::STATE::EXACT||R::quotient(sy,n,v.mean_y)!=R::STATE::EXACT)return STATUS::HOLD;
 for(U i=0;i<count;++i){
  Q<N> dx{},dy{},term{};
  if(R::difference(x[i],v.mean_x,dx)!=R::STATE::EXACT||
  R::difference(y[i],v.mean_y,dy)!=R::STATE::EXACT)return STATUS::HOLD;
  if constexpr(N<=64){if(FRACTION_FOLD::multiply_add(ss,dx,dy,ss)!=R::STATE::EXACT)return STATUS::HOLD;}
  else if(R::product(dx,dy,term)!=R::STATE::EXACT||R::sum(ss,term,ss)!=R::STATE::EXACT)return STATUS::HOLD;
 }
 if(R::quotient(ss,n,v.population)!=R::STATE::EXACT)return STATUS::HOLD;
 if(count>1){
  if(R::make(false,count-1,1,n)!=R::STATE::EXACT||R::quotient(ss,n,v.sample)!=R::STATE::EXACT)return STATUS::HOLD;
  v.sample_present=true;
 }
 v.count=count;out=v;return STATUS::EXACT;
}
inline bool weighted_regression() noexcept {
 bool ok=true;Q<2> x[2]{},y[2]{},w[2]{};
 ok=ok&&R::make(false,1,1,x[0])==R::STATE::EXACT&&R::make(false,3,1,x[1])==R::STATE::EXACT;
 y[0]=x[1];y[1]=x[0];
 ok=ok&&R::make(false,1,4,w[0])==R::STATE::EXACT&&R::make(false,3,4,w[1])==R::STATE::EXACT;
 WEIGHTED<2> v{};ok=ok&&weighted_sigma(x,w,2,v)==STATUS::EXACT&&FRACTION_FOLD::equal(v.mean,false,5,2);
 COVARIANCE<2> c{};ok=ok&&covariance(x,y,2,c)==STATUS::EXACT&&
 FRACTION_FOLD::equal(c.population,true,1,1)&&FRACTION_FOLD::equal(c.sample,true,2,1);
 MOMENTS<2> m{};ok=ok&&moments(x,2,m)==STATUS::EXACT&&FRACTION_FOLD::equal(m.population_variance,false,1,1);
 w[0]={};w[1]={};ok=ok&&weighted_sigma(x,w,2,v)==STATUS::REJECTED&&FRACTION_FOLD::equal(v.mean,false,5,2);
 return ok;
}
// EXPERIENCE: actual/expected, zero expected is undefined, not zero.
template<unsigned N>constexpr STATUS experience(const Q<N>& actual,const Q<N>& expected,Q<N>& out) noexcept {
 if(!P::nonnegative(actual)||!P::nonnegative(expected))return STATUS::REJECTED;
 if(R::zero(expected.numerator))return STATUS::HOLD;
 return R::quotient(actual,expected,out)==R::STATE::EXACT?STATUS::EXACT:STATUS::HOLD;
}
template<unsigned N>constexpr STATUS credibility(const Q<N>& z,const Q<N>& observed,const Q<N>& prior,Q<N>& out) noexcept {
 if(!unit(z)||!R::accounting(observed)||!R::accounting(prior))return STATUS::REJECTED;
 Q<N> one{},rest{},a{},b{},v{};
 if(R::make(false,1,1,one)!=R::STATE::EXACT||R::difference(one,z,rest)!=R::STATE::EXACT||
 R::product(z,observed,a)!=R::STATE::EXACT||R::product(rest,prior,b)!=R::STATE::EXACT||
 R::sum(a,b,v)!=R::STATE::EXACT)return STATUS::HOLD;
 out=v;return STATUS::EXACT;
}
template<unsigned N>constexpr STATUS reserve(const Q<N>& ultimate,const Q<N>& paid,Q<N>& out) noexcept {
 if(!P::nonnegative(ultimate)||!P::nonnegative(paid))return STATUS::REJECTED;
 Q<N> r{};if(R::difference(ultimate,paid,r)!=R::STATE::EXACT)return STATUS::HOLD;
 out=r;return r.negative?STATUS::REVIEW:STATUS::EXACT;
}
struct SCOPE {SOURCE source{};U currency{},book{},period{};THETA theta{};};
constexpr bool valid(const SCOPE& s) noexcept {
 return P::valid(s.source)&&s.currency&&s.book&&s.period&&valid(s.theta)&&s.source.protocol==s.theta.source.protocol;
}
template<unsigned N>struct CASHFLOW {SOURCE source{};T::RECORD time{};Q<N> amount{},rate{};};
// Each rate applies to the interval ending at the associated strictly ordered
// time. No annualization or implicit rate/time conversion.
template<unsigned N>struct VALUATION {SCOPE scope{};T::RECORD origin{};U count{};Q<N> present{},factor{};};
template<unsigned N>constexpr STATUS present_value(const SCOPE& scope,const T::RECORD& origin,
 const CASHFLOW<N>* rows,U count,VALUATION<N>& out) noexcept {
 if(!valid(scope))return STATUS::HOLD;
 if(count>MAX_ROWS||(!rows&&count))return STATUS::REJECTED;
 if(!count)return STATUS::HOLD;
 if(T::assess(origin)!=T::STATUS::EXACT||origin.basis.protocol!=scope.source.protocol||
 !T::same(origin.basis,scope.theta.effective.basis)||
 ::GLONASS::CONCERTO::T::LESS(origin.elapsed,scope.theta.effective.elapsed))return STATUS::REJECTED;
 VALUATION<N> v{scope,origin,count};Q<N> one{};
 if(R::make(false,1,1,one)!=R::STATE::EXACT)return STATUS::HOLD;
 v.factor=one;auto last=origin.elapsed;
 for(U i=0;i<count;++i){const auto& r=rows[i];
 if(!P::valid(r.source)||r.source.protocol!=scope.source.protocol||
 T::assess(r.time)!=T::STATUS::EXACT||!T::same(r.time.basis,origin.basis)||
 !::GLONASS::CONCERTO::T::LESS(last,r.time.elapsed)||!R::accounting(r.amount)||!R::accounting(r.rate))return STATUS::REJECTED;
 Q<N> f{},term{};
 if(R::sum(one,r.rate,f)!=R::STATE::EXACT)return STATUS::HOLD;
 if(f.negative||R::zero(f.numerator))return STATUS::REJECTED;
 if(R::product(v.factor,f,v.factor)!=R::STATE::EXACT||
 R::quotient(r.amount,v.factor,term)!=R::STATE::EXACT||
 R::sum(v.present,term,v.present)!=R::STATE::EXACT)return STATUS::HOLD;
 last=r.time.elapsed;
 }out=v;return STATUS::EXACT;
}
template<unsigned N>struct ROLLFORWARD {
 SCOPE scope{};SOURCE observed_source{};
 Q<N> opening{},new_obligations{},payments{},assumption_change{},unwinding{},observed_closing{};
};
template<unsigned N>struct CLOSURE {Q<N> calculated{},observed{},pigma{};};
template<unsigned N>constexpr STATUS close(const ROLLFORWARD<N>& b,CLOSURE<N>& out) noexcept {
 if(!valid(b.scope)||!P::valid(b.observed_source))return STATUS::HOLD;
 if(b.observed_source.protocol!=b.scope.source.protocol||
 b.observed_source.record==b.scope.source.record)return STATUS::REJECTED;
 const Q<N> fields[]={b.opening,b.new_obligations,b.payments,b.assumption_change,b.unwinding,b.observed_closing};
 for(const auto& q:fields)if(!R::accounting(q))return STATUS::REJECTED;
 if(!P::nonnegative(b.payments))return STATUS::REJECTED;
 CLOSURE<N> c{};c.observed=b.observed_closing;
 if(R::sum(b.opening,b.new_obligations,c.calculated)!=R::STATE::EXACT||
 R::difference(c.calculated,b.payments,c.calculated)!=R::STATE::EXACT||
 R::sum(c.calculated,b.assumption_change,c.calculated)!=R::STATE::EXACT||
 R::sum(c.calculated,b.unwinding,c.calculated)!=R::STATE::EXACT)return STATUS::HOLD;
 PUBLISHING<N> p{b.scope.source,b.scope.currency,b.scope.book,b.scope.period,c.calculated,c.observed};
 auto s=reconcile(p,c.pigma);if(s==STATUS::EXACT||s==STATUS::REVIEW)out=c;return s;
}
// ATTEST: externally supplied verification of exact inputs and recomputed result.
// A different source ID alone is not proof of independent custody.
template<unsigned N,class V>constexpr STATUS attest(const ROLLFORWARD<N>& b,const CLOSURE<N>& claimed,const V& verifier) noexcept {
 CLOSURE<N> c{};auto s=close(b,c);if(s!=STATUS::EXACT&&s!=STATUS::REVIEW)return s;
 if(!equal(c.calculated,claimed.calculated)||!equal(c.observed,claimed.observed)||!equal(c.pigma,claimed.pigma))return STATUS::REJECTED;
 if(!verifier.verify(b,claimed))return STATUS::HOLD;
 return s;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
inline constexpr bool FRAUD_VERDICT=false,ACTUARIAL_CERTIFICATION=false;
}
