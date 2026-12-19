// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOMIZZ_CAPO_999.hpp"
// Methodology: NIST Engineering Statistics Handbook 3.2.3.3,
// https://itl.nist.gov/div898/handbook/ppc/section2/ppc233.htm
// Kalibera & Jones, ISMM 2013, doi:10.1145/2464157.2464160.
// Original implementation; no third-party source imported.
namespace GLONASS::BIOMIZZ_CAPO_VARIANCE {
namespace C=::GLONASS::BIOMIZZ_CAPO_999;
namespace R=C::R;
using U=C::U;using STATUS=C::STATUS;
template<unsigned N>using Q=R::RATIONAL<N>;
template<unsigned N>struct COMPONENTS {
 Q<N> build{},run{},iteration{},mean_variance{};
 bool negative_estimate=false;
};
struct DESIGN {bool independent_levels=false,stationary_iterations=false,paired_equivalence=false;};
// Explicit caller attestations are necessary, not proof of independence.
template<unsigned N>constexpr bool scaled(Q<N> x,U n,U d,Q<N>& out) noexcept {
 Q<N> f{};return R::make(false,n,d,f)==R::STATE::EXACT&&R::product(x,f,out)==R::STATE::EXACT;
}
template<unsigned N>constexpr bool square_add(const Q<N>& a,const Q<N>& b,Q<N>& sum) noexcept {
 Q<N> d{};return R::difference(a,b,d)==R::STATE::EXACT&&
 R::product(d,d,d)==R::STATE::EXACT&&R::sum(sum,d,sum)==R::STATE::EXACT;
}
// Analyze paired tick differences, not a confidence interval for a ratio.
// Balanced nested random-effects model: build / process / iteration.
template<unsigned N>constexpr STATUS estimate(const C::PLAN& p,const C::SAMPLE* v,U count,
 DESIGN design,COMPONENTS<N>& out) noexcept {
 if(!design.independent_levels||!design.stationary_iterations||!design.paired_equivalence)return STATUS::HOLD;
 if(p.builds<2||p.runs<2||p.iterations<2)return STATUS::UNDEFINED;
 C::SUMMARY<N> summary{};auto status=C::summarize(p,v,count,summary);
 if(status!=STATUS::EXACT)return status;
 Q<N> grand{},ssb{},ssr{},ssi{},mb{},mr{},mi{},tmp{},diff{};
 if(R::difference(summary.baseline_mean,summary.candidate_mean,grand)!=R::STATE::EXACT)return STATUS::HOLD;
 const U stride=p.runs*p.iterations;
 for(U b=0;b<p.builds;++b){
  Q<N> bm{};
  for(U j=0;j<stride;++j){
   auto s=v[b*stride+j];
   if(R::make(s.baseline_ticks<s.candidate_ticks,
     s.baseline_ticks>=s.candidate_ticks?s.baseline_ticks-s.candidate_ticks:s.candidate_ticks-s.baseline_ticks,1,diff)!=R::STATE::EXACT||
     R::sum(bm,diff,bm)!=R::STATE::EXACT)return STATUS::HOLD;
  }
  if(!scaled(bm,1,stride,bm)||!square_add(bm,grand,ssb))return STATUS::HOLD;
  for(U r=0;r<p.runs;++r){
   Q<N> rm{};const U offset=b*stride+r*p.iterations;
   for(U i=0;i<p.iterations;++i){
    auto s=v[offset+i];
    if(R::make(s.baseline_ticks<s.candidate_ticks,
      s.baseline_ticks>=s.candidate_ticks?s.baseline_ticks-s.candidate_ticks:s.candidate_ticks-s.baseline_ticks,1,diff)!=R::STATE::EXACT||
      R::sum(rm,diff,rm)!=R::STATE::EXACT)return STATUS::HOLD;
   }
   if(!scaled(rm,1,p.iterations,rm)||!square_add(rm,bm,ssr))return STATUS::HOLD;
   for(U i=0;i<p.iterations;++i){
    auto s=v[offset+i];
    if(R::make(s.baseline_ticks<s.candidate_ticks,
      s.baseline_ticks>=s.candidate_ticks?s.baseline_ticks-s.candidate_ticks:s.candidate_ticks-s.baseline_ticks,1,diff)!=R::STATE::EXACT||
      !square_add(diff,rm,ssi))return STATUS::HOLD;
   }
  }
 }
 if(!scaled(ssb,stride,p.builds-1,mb)||
 !scaled(ssr,p.iterations,p.builds*(p.runs-1),mr)||
 !scaled(ssi,1,p.builds*p.runs*(p.iterations-1),mi))return STATUS::HOLD;
 COMPONENTS<N> c{};c.iteration=mi;
 if(R::difference(mb,mr,tmp)!=R::STATE::EXACT||!scaled(tmp,1,stride,c.build)||
 R::difference(mr,mi,tmp)!=R::STATE::EXACT||!scaled(tmp,1,p.iterations,c.run))return STATUS::HOLD;
 // Preserve raw negative method-of-moments estimates. Do not silently clamp.
 c.negative_estimate=c.build.negative||c.run.negative;
 if(c.negative_estimate){out=c;return STATUS::HOLD;}
 Q<N> a{},b{},d{};
 if(!scaled(c.build,1,p.builds,a)||!scaled(c.run,1,p.builds*p.runs,b)||
 !scaled(c.iteration,1,count,d)||R::sum(a,b,tmp)!=R::STATE::EXACT||
 R::sum(tmp,d,c.mean_variance)!=R::STATE::EXACT)return STATUS::HOLD;
 out=c;return STATUS::EXACT;
}
// Synthetic fixture: paired differences 0,2,4,6,8,10,12,14.
// MS_build=128, MS_run=16, MS_iteration=2.
// Components 28,7,2; variance of grand mean=16 tick^2.
inline bool regression() noexcept {
 bool ok=true;C::PLAN p{2,2,2,10,3,1,40};C::SAMPLE v[8]{};
 for(unsigned i=0;i<8;++i)v[i]={10+2*i,10,1000,true};
 COMPONENTS<2> c{};
 ok=ok&&estimate(p,v,8,{true,true,true},c)==STATUS::EXACT;
 ok=ok&&::GLONASS::FLAWLESS::equal(c.build,28,1)&&::GLONASS::FLAWLESS::equal(c.run,7,1)&&
 ::GLONASS::FLAWLESS::equal(c.iteration,2,1)&&::GLONASS::FLAWLESS::equal(c.mean_variance,16,1);
 ok=ok&&estimate(p,v,8,{true,false,true},c)==STATUS::HOLD;
 return ok;
}
inline constexpr bool NATIVE_QUALIFIED=false,CONFIDENCE_QUALIFIED=false,RELEASE_HOLD=true;
}
