// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOMIZZ_STATELESS.hpp"
namespace GLONASS::BIOMIZZ_GIT_999 {
namespace S=::GLONASS::BIOMIZZ_STATELESS;
using U=S::U;
inline constexpr unsigned VERSION=1, DOMAINS=3, STATIONS=9;
enum class THEORY { BOOLEAN,NUMBER,NUMERICAL,ALGEBRA,EXPONENT,ORDER,GRAMMAR,GRAPH,CONSERVATION };
enum class METHOD { FOLD,PROPAGATE,COMMON_EXPRESSION,STRENGTH_REDUCTION,PARTIAL_EVALUATION,MEMOIZE,DEAD_CODE,TOPOLOGICAL_SORT,LINK_TIME };
enum class VALIDATION { FORMAL,REGRESSION,DIFFERENTIAL,COMPLEXITY,BENCHMARK,TRANSACTION,REPRODUCIBILITY,PROVENANCE,ACCOUNTING };
enum class STATE { HOLD,FAIL,PASS,UNDEFINED };
struct WITNESS {bool value=true,present=false;U source{};};
struct TOPOLOGY {WITNESS theory[9]{},method[9]{},validation[9]{};};
constexpr STATE assess(const TOPOLOGY& t) noexcept {
 bool ok=true,complete=true;
 for(unsigned i=0;i<9;++i){
  const WITNESS w[]={t.theory[i],t.method[i],t.validation[i]};
  for(auto x:w){bool present=x.present&&x.source!=0;complete=complete&&present;
   if(present)ok=ok&&x.value;}
 }
 return !ok?STATE::FAIL:complete?STATE::PASS:STATE::HOLD;
}
// All costs use the same frozen logical counting contract and workload scope.
// IDs are references only; caller must authenticate evidence and equivalence.
struct PLAN {U baseline_record{},candidate_record{},scope{},contract{},hangover{},preparation{},reuse{},executions{};};
struct COST {U original{},optimized{},savings{},overrun{};bool profitable=false;};
constexpr STATE cost(const PLAN& p,COST& out) noexcept {
 if(!p.baseline_record||!p.candidate_record||p.baseline_record==p.candidate_record||
 !p.scope||!p.contract||!p.executions)return STATE::UNDEFINED;
 constexpr U max=~U(0);
 if(p.hangover>max/p.executions||p.reuse>max/p.executions)return STATE::HOLD;
 U original=p.hangover*p.executions, repeated=p.reuse*p.executions;
 if(p.preparation>max-repeated)return STATE::HOLD;
 U optimized=p.preparation+repeated;
 COST c{original,optimized,0,0,original>optimized};
 if(c.profitable)c.savings=original-optimized;else c.overrun=optimized-original;
 out=c;return STATE::PASS; // arithmetic only, not qualification
}
constexpr STATE reconcile(const PLAN& p,const TOPOLOGY& t,COST& out) noexcept {
 auto s=assess(t);if(s!=STATE::PASS)return s;
 return cost(p,out);
}
constexpr bool regression() noexcept {
 bool ok=true;TOPOLOGY t{};COST c{};PLAN p{1,2,1,1,22,12,10,1};
 ok=ok&&reconcile(p,t,c)==STATE::HOLD;
 for(unsigned i=0;i<9;++i)t.theory[i]=t.method[i]=t.validation[i]={true,true,i+1};
 ok=ok&&reconcile(p,t,c)==STATE::PASS&&c.original==22&&c.optimized==22&&!c.profitable;
 p.executions=10;
 ok=ok&&reconcile(p,t,c)==STATE::PASS&&c.original==220&&c.optimized==112&&c.savings==108;
 t.validation[8].value=false;
 ok=ok&&reconcile(p,t,c)==STATE::FAIL&&c.savings==108;
 t.validation[8].value=true;p.executions=~U(0);
 ok=ok&&reconcile(p,t,c)==STATE::HOLD&&c.savings==108;
 return ok;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
