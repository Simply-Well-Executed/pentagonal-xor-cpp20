// SPDX-License-Identifier: 0BSD
#pragma once
#include "KINGCHARLES.hpp"
#include "../../../shared/biomizz.hpp"
namespace KINGCHARLES::PORTFOLIO_COVARIANCE {
namespace B=::GLONASS::BIOMIZZ;
namespace R=B::R;
using U=R::U;using STATUS=B::STATUS;
template<unsigned N>using Q=B::Q<N>;
inline constexpr unsigned MAX_ASSETS=32,MAX_PERIODS=64;
template<unsigned N>struct PANEL {
 U source{},scope{},numeraire{};
 unsigned assets{},periods{};
 U dates[MAX_PERIODS]{};
 Q<N> returns[MAX_ASSETS][MAX_PERIODS]{};
 bool present[MAX_ASSETS][MAX_PERIODS]{};
};
template<unsigned N>struct RECEIPT {
 U source{},scope{},numeraire{};
 unsigned assets{},periods{};
 Q<N> weights[MAX_ASSETS]{},means[MAX_ASSETS]{};
 Q<N> matrix[MAX_ASSETS][MAX_ASSETS]{};
 Q<N> portfolio[MAX_PERIODS]{},mean{},variance{},matrix_variance{};
 bool reconciled{};
};
// Canonical basket order; all returns must share a declared numeraire,
// observation calendar and return convention. No missing-value imputation.
// Caller authenticates source and scope. Population covariance only.
// Exact agreement between matrix quadratic form and direct portfolio series
// is a computational cross-check, not independent data authentication.
template<unsigned N>inline STATUS evaluate(const Basket& basket,const PANEL<N>& p,RECEIPT<N>& out) noexcept {
 static_assert(N>=1&&N<=64);
 if(!basket.valid||!basket.denominator||!p.source||!p.scope||!p.numeraire||
 (p.assets!=16&&p.assets!=24&&p.assets!=32)||!p.periods||p.periods>MAX_PERIODS)return STATUS::REJECTED;
 U sum=0;
 for(unsigned i=0;i<MAX_ASSETS;++i){
  if(i>=p.assets&&basket.numerator[i])return STATUS::REJECTED;
  if(basket.numerator[i]>basket.denominator-sum)return STATUS::REJECTED;
  sum+=basket.numerator[i];
 }
 if(sum!=basket.denominator)return STATUS::REJECTED;
 for(unsigned t=0;t<p.periods;++t)
  if(!p.dates[t]||(t&&p.dates[t]<=p.dates[t-1]))return STATUS::REJECTED;
 RECEIPT<N> v{};v.source=p.source;v.scope=p.scope;v.numeraire=p.numeraire;
 v.assets=p.assets;v.periods=p.periods;
 for(unsigned i=0;i<p.assets;++i){
  for(unsigned t=0;t<p.periods;++t)
   if(!p.present[i][t]||!R::accounting(p.returns[i][t]))return STATUS::HOLD;
  if(R::make(false,basket.numerator[i],basket.denominator,v.weights[i])!=R::STATE::EXACT)return STATUS::HOLD;
  for(unsigned t=0;t<p.periods;++t)
   if(B::FRACTION_FOLD::multiply_add(v.portfolio[t],v.weights[i],p.returns[i][t],v.portfolio[t])!=R::STATE::EXACT)return STATUS::HOLD;
 }
 for(unsigned i=0;i<p.assets;++i){
  for(unsigned j=i;j<p.assets;++j){
   B::COVARIANCE<N> c{};
   auto st=B::covariance(p.returns[i],p.returns[j],p.periods,c);
   if(st!=STATUS::EXACT)return st;
   v.matrix[i][j]=c.population;v.matrix[j][i]=c.population;
   if(i==j){if(c.population.negative)return STATUS::HOLD;v.means[i]=c.mean_x;}
  }
 }
 for(unsigned i=0;i<p.assets;++i){
  Q<N> row{};
  for(unsigned j=0;j<p.assets;++j)
   if(B::FRACTION_FOLD::multiply_add(row,v.matrix[i][j],v.weights[j],row)!=R::STATE::EXACT)return STATUS::HOLD;
  if(B::FRACTION_FOLD::multiply_add(v.matrix_variance,v.weights[i],row,v.matrix_variance)!=R::STATE::EXACT)return STATUS::HOLD;
 }
 B::MOMENTS<N> m{};auto st=B::moments(v.portfolio,p.periods,m);
 if(st!=STATUS::EXACT)return st;
 v.mean=m.mean;v.variance=m.population_variance;
 if(v.matrix_variance.negative||!B::equal(v.variance,v.matrix_variance))return STATUS::HOLD;
 v.reconciled=true;out=v;return STATUS::EXACT;
}
inline bool regression() noexcept {
 bool ok=true;Basket b{};b.valid=true;b.denominator=2;b.numerator[0]=1;b.numerator[1]=1;
 PANEL<2> p{};p.source=1;p.scope=1;p.numeraire=1;p.assets=16;p.periods=2;p.dates[0]=1;p.dates[1]=2;
 for(unsigned i=0;i<p.assets;++i)for(unsigned t=0;t<p.periods;++t)p.present[i][t]=true;
 ok=ok&&R::make(false,1,1,p.returns[0][0])==R::STATE::EXACT&&R::make(false,3,1,p.returns[0][1])==R::STATE::EXACT;
 p.returns[1][0]=p.returns[0][1];p.returns[1][1]=p.returns[0][0];
 RECEIPT<2> r{};
 ok=ok&&evaluate(b,p,r)==STATUS::EXACT&&r.reconciled&&
 B::FRACTION_FOLD::equal(r.matrix[0][0],false,1,1)&&
 B::FRACTION_FOLD::equal(r.matrix[0][1],true,1,1)&&
 B::FRACTION_FOLD::equal(r.mean,false,2,1)&&R::zero(r.variance.numerator);
 p.present[1][1]=false;
 ok=ok&&evaluate(b,p,r)==STATUS::HOLD&&r.reconciled;
 p.present[1][1]=true;b.numerator[0]=2;b.numerator[1]=0;
 ok=ok&&evaluate(b,p,r)==STATUS::EXACT&&B::FRACTION_FOLD::equal(r.variance,false,1,1);
 return ok;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
