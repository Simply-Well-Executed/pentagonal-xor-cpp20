// SPDX-License-Identifier: 0BSD
#pragma once
#include "HLINE.hpp"
namespace GLONASS::CUP_OF_TEA {
namespace R=HLINE::R;
using U=R::U;
template<unsigned N>using Q=R::RATIONAL<N>;
enum class STATUS { EXACT,HOLD,REJECTED };
template<unsigned N>constexpr bool probability(const Q<N>& p) noexcept {
 return R::accounting(p)&&!p.negative&&R::cmp(p.numerator,p.denominator)<=0;
}
// Loss units are caller-declared integer quanta of LGD-adjusted exposure.
// Conditional independence given a factor scenario is an explicit assumption.
template<unsigned N>struct ROW {Q<N> zero_default{},total{},equity{},senior{};};
template<unsigned N,unsigned A,unsigned C>constexpr STATUS conditional(
 const Q<N>(&p)[A],const unsigned(&loss)[A],unsigned attachment,
 Q<N>(&scratch)[C],ROW<N>& out) noexcept {
 static_assert(A>0&&C>0&&C<=4096);
 unsigned extent=0;
 for(unsigned i=0;i<A;++i){
  if(!probability(p[i]))return STATUS::REJECTED;
  if(loss[i]>C-1-extent)return STATUS::HOLD;
  extent+=loss[i];
 }
 Q<N> one{};if(R::make(false,1,1,one)!=R::STATE::EXACT)return STATUS::HOLD;
 for(unsigned j=0;j<C;++j)scratch[j]={};
 scratch[0]=one;unsigned high=0;ROW<N> r{};r.zero_default=one;
 for(unsigned i=0;i<A;++i){
  Q<N> survival{};
  if(R::difference(one,p[i],survival)!=R::STATE::EXACT||
     R::product(r.zero_default,survival,r.zero_default)!=R::STATE::EXACT)return STATUS::HOLD;
  if(!loss[i])continue;
  high+=loss[i];
  for(unsigned k=high+1;k>0;--k){
   unsigned j=k-1;Q<N> stay{},hit{},next{};
   if(R::product(scratch[j],survival,stay)!=R::STATE::EXACT)return STATUS::HOLD;
   if(j>=loss[i]&&R::product(scratch[j-loss[i]],p[i],hit)!=R::STATE::EXACT)return STATUS::HOLD;
   if(R::sum(stay,hit,next)!=R::STATE::EXACT)return STATUS::HOLD;
   scratch[j]=next;
  }
 }
 Q<N> mass{};
 for(unsigned j=0;j<=high;++j){
  unsigned eq=j<attachment?j:attachment;Q<N> units{},term{};
  if(R::sum(mass,scratch[j],mass)!=R::STATE::EXACT||
     R::make(false,j,1,units)!=R::STATE::EXACT||
     R::product(units,scratch[j],term)!=R::STATE::EXACT||
     R::sum(r.total,term,r.total)!=R::STATE::EXACT||
     R::make(false,eq,1,units)!=R::STATE::EXACT||
     R::product(units,scratch[j],term)!=R::STATE::EXACT||
     R::sum(r.equity,term,r.equity)!=R::STATE::EXACT)return STATUS::HOLD;
 }
 Q<N> check{};
 if(R::difference(mass,one,check)!=R::STATE::EXACT||!R::zero(check.numerator)||
    R::difference(r.total,r.equity,r.senior)!=R::STATE::EXACT)return STATUS::HOLD;
 out=r;return STATUS::EXACT;
}
// Unbounded-in-concept diagnostic ratio, not a probability or lending rule.
// 9000 percent corresponds to ratio 90, not a probability of 90.
template<unsigned N>constexpr STATUS stress_ratio(const Q<N>& demand,const Q<N>& capacity,Q<N>& out) noexcept {
 if(!R::accounting(demand)||!R::accounting(capacity)||demand.negative||
 capacity.negative||R::zero(capacity.numerator))return STATUS::REJECTED;
 return R::quotient(demand,capacity,out)==R::STATE::EXACT?STATUS::EXACT:STATUS::HOLD;
}
constexpr bool regression() noexcept {
 Q<2> p[2]{},scratch[4]{},v{};unsigned loss[2]={1,2};ROW<2> r{};
 if(R::make(false,1,2,p[0])!=R::STATE::EXACT||
    HLINE::quikhav(p[0],v)!=R::STATE::EXACT)return false;
 p[1]=p[0];
 if(conditional(p,loss,1,scratch,r)!=STATUS::EXACT)return false;
 return r.zero_default.numerator.limb[0]==1&&r.zero_default.denominator.limb[0]==4&&
 r.total.numerator.limb[0]==3&&r.total.denominator.limb[0]==2&&
 r.equity.numerator.limb[0]==3&&r.equity.denominator.limb[0]==4&&
 r.senior.numerator.limb[0]==3&&r.senior.denominator.limb[0]==4;
}
static_assert(regression());
inline constexpr bool COPULA_QUALIFIED=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
