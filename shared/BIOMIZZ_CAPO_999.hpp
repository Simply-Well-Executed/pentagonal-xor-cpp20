// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOMIZZ_GIT_999.hpp"
// Research references (methodology only, no third-party code imported):
// Kalibera & Jones, ISMM 2013, doi:10.1145/2464157.2464160
// Blackburn et al., OOPSLA 2006, doi:10.1145/1167473.1167488
// Mytkowicz et al., ASPLOS 2009, doi:10.1145/1508244.1508275
namespace GLONASS::BIOMIZZ_CAPO_999 {
namespace G=::GLONASS::BIOMIZZ_GIT_999;
namespace R=::SWE::economics::INFINITI_RATIONAL;
using U=R::U;
enum class BUILD { SOURCE,COMPILER,FLAGS,OBJECT,LINK_ORDER,BINARY,MEMORY_LAYOUT,GIT_PLAN,PROVENANCE };
enum class EXECUTION { COLD_START,WARMUP,ITERATION,REPETITION,TINGS,REEL_TIME,MEMORY,SERIALIZATION,COMPLETION };
enum class REVIEW { MEAN,VARIANCE,STDDEV,CONFIDENCE,EFFECT_SIZE,SPEEDUP,EQUIVALENCE,HANGOVER,STATELESS };
enum class STATUS { EXACT,HOLD,UNDEFINED };
inline constexpr unsigned CONTRACT=1,MAX_SAMPLES=4096;
struct PLAN {U builds{},runs{},iterations{},build_cost{},run_cost{},iteration_cost{},budget{};};
struct ALLOCATION {U runs{},samples{},cost{};};
constexpr bool mul(U a,U b,U& out) noexcept {
 if(b&&a>~U(0)/b)return false;out=a*b;return true;
}
constexpr bool add(U a,U b,U& out) noexcept {
 if(a>~U(0)-b)return false;out=a+b;return true;
}
// Cost units are caller-selected but must be uniform and frozen. A plan
// is feasible, not statistically optimal; pilot variance analysis is separate.
constexpr STATUS budget(const PLAN& p,ALLOCATION& out) noexcept {
 if(!p.builds||!p.runs||!p.iterations)return STATUS::UNDEFINED;
 ALLOCATION a{};U x{},y{},z{};
 if(!mul(p.builds,p.runs,a.runs)||!mul(a.runs,p.iterations,a.samples)||
 a.samples>MAX_SAMPLES||!mul(p.builds,p.build_cost,x)||
 !mul(a.runs,p.run_cost,y)||!mul(a.samples,p.iteration_cost,z)||
 !add(x,y,a.cost)||!add(a.cost,z,a.cost)||a.cost>p.budget)return STATUS::HOLD;
 out=a;return STATUS::EXACT;
}
struct SAMPLE {U baseline_ticks{},candidate_ticks{},frequency{};bool equivalent=false;};
template<unsigned N>struct SUMMARY {R::RATIONAL<N> baseline_mean{},candidate_mean{},speedup{};U count{};};
// Fixed balanced design, canonical order build/run/iteration. All pairs must
// be present and use the same clock frequency. No confidence interval is
// inferred from pooled iterations; hierarchical uncertainty remains HOLD.
template<unsigned N>constexpr STATUS summarize(const PLAN& p,const SAMPLE* samples,U count,SUMMARY<N>& out) noexcept {
 ALLOCATION a{};auto s=budget(p,a);if(s!=STATUS::EXACT)return s;
 if(!samples||count!=a.samples)return STATUS::UNDEFINED;
 U old=0,now=0,f=samples[0].frequency;
 if(!f)return STATUS::UNDEFINED;
 for(U i=0;i<count;++i){
  const auto& v=samples[i];
  if(!v.equivalent||!v.baseline_ticks||!v.candidate_ticks||v.frequency!=f)return STATUS::UNDEFINED;
  if(!add(old,v.baseline_ticks,old)||!add(now,v.candidate_ticks,now))return STATUS::HOLD;
 }
 SUMMARY<N> r{};r.count=count;
 if(R::make(false,old,count,r.baseline_mean)!=R::STATE::EXACT||
 R::make(false,now,count,r.candidate_mean)!=R::STATE::EXACT||
 R::make(false,old,now,r.speedup)!=R::STATE::EXACT)return STATUS::HOLD;
 out=r;return STATUS::EXACT;
}
constexpr bool regression() noexcept {
 bool ok=true;PLAN p{2,2,2,10,3,1,40};ALLOCATION a{};
 ok=ok&&budget(p,a)==STATUS::EXACT&&a.samples==8&&a.cost==40;
 SAMPLE v[8]{};for(auto& x:v)x={20,10,1000,true};
 SUMMARY<2> s{};
 ok=ok&&summarize(p,v,8,s)==STATUS::EXACT&&s.count==8&&
 s.speedup.numerator.limb[0]==2&&s.speedup.denominator.limb[0]==1;
 v[0].equivalent=false;
 ok=ok&&summarize(p,v,8,s)==STATUS::UNDEFINED&&s.count==8;
 p.budget=39;ok=ok&&budget(p,a)==STATUS::HOLD&&a.cost==40;
 return ok;
}
static_assert(regression());
inline constexpr bool HIERARCHICAL_CONFIDENCE_QUALIFIED=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
