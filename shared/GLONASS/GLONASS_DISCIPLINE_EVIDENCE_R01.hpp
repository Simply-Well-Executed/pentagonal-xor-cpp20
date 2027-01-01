// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_DISCIPLINE_REGISTRY_R01.hpp"
// Exploratory evidence-reference reconciliation; not scientific certification.
namespace GLONASS::DISCIPLINE_EVIDENCE {
namespace R=::GLONASS::DISCIPLINE_REGISTRY;
using U=R::U;
inline constexpr unsigned FACETS=9,BATTERIES=3,GATES=9,CELLS=36;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
enum class STATE:unsigned { MISSING,VERIFIED,CONTRADICTED,NOT_APPLICABLE };
enum class RESULT:unsigned { HOLD,INVALID,CONTRADICTED,REVIEWABLE };
enum class FACET:unsigned { DATUM,COORDINATE,IDENTITY,DIFFERENCE,VARIANCE,QUANTILE,OUTLIER,PROVENANCE,UNCERTAINTY };
enum class BATTERY:unsigned { FORMAL,EMPIRICAL,APPLICATION };
enum class FORMAL:unsigned { AXIOMS,DEFINITIONS,LOGIC,OPERATORS,ARITHMETIC,GEOMETRY,INVARIANTS,PROOF,PROVENANCE };
enum class EMPIRICAL:unsigned { OBSERVATION,SAMPLING,INSTRUMENTATION,EXPERIMENT,MEASUREMENT,DISTRIBUTION,COUNTEREVIDENCE,REPLICATION,UNCERTAINTY };
enum class APPLICATION:unsigned { REQUIREMENTS,CONSTRAINTS,DESIGN,IMPLEMENTATION,VERIFICATION,INTEGRATION,FAILURE_ANALYSIS,QUALIFICATION,SAFETY };
constexpr bool empty(R::REF r) noexcept {return !r.catalog&&!r.record&&!r.revision;}
struct POLICY {
 R::REF record{},protocol{},scope{};
 bool applicable[CELLS]{};
 R::REF rationale[CELLS]{}; // mandatory for exclusions, no implicit waiver
};
constexpr bool valid(const POLICY& p,const R::NODE& n) noexcept {
 if(!R::same(p.record,n.identity)||!R::valid(p.protocol)||!R::valid(p.scope))return false;
 // Source, definition/coordinate context, identity, provenance, uncertainty always reviewed.
 if(!p.applicable[0]||!p.applicable[1]||!p.applicable[2]||!p.applicable[7]||!p.applicable[8])return false;
 // Formal/categorical registry representation has no numerical observations.
 // Numerical difference, variance, quantiles and numeric outlier gates are excluded.
 if(n.kind!=R::KIND::quantitative)
  for(unsigned i=3;i<=6;++i)if(p.applicable[i])return false;
 for(unsigned i=0;i<CELLS;++i){
  if(p.applicable[i]){if(!empty(p.rationale[i]))return false;}
  else if(!R::valid(p.rationale[i]))return false;
 }
 return true;
}
struct CELL {
 STATE state{STATE::MISSING};
 R::REF evidence{},review{},reason{};
};
struct RECORD {
 R::NODE node{};
 R::REF protocol{},scope{};
 CELL cell[CELLS]{};
};
struct REPORT {
 unsigned verified{},missing{},contradicted{},excluded{};
 unsigned battery_verified[BATTERIES]{};
 RESULT result{RESULT::HOLD};
};
// Caller must provide independently resolved policy and authoritative assessment.
// This predicate only reconciles metadata; it cannot authenticate reviews or prove truth.
constexpr REPORT assess(const RECORD& r,const R::NODE& expected,const POLICY& p) noexcept {
 REPORT out{};
 if(!R::same(r.node,expected)||!valid(p,expected)||
    !R::same(r.protocol,p.protocol)||!R::same(r.scope,p.scope)){
  out.result=RESULT::INVALID;return out;
 }
 bool invalid=false;
 for(unsigned i=0;i<CELLS;++i){
  const auto& c=r.cell[i];
  switch(c.state){
   case STATE::MISSING:
    if(!empty(c.evidence)||!empty(c.review)||!empty(c.reason))invalid=true;
    ++out.missing;break;
   case STATE::VERIFIED:
    if(!p.applicable[i]||!R::valid(c.evidence)||!R::valid(c.review)||!empty(c.reason))invalid=true;
    ++out.verified;
    if(i>=FACETS)++out.battery_verified[(i-FACETS)/GATES];
    break;
   case STATE::CONTRADICTED:
    if(!R::valid(c.evidence)||!R::valid(c.review)||!R::valid(c.reason))invalid=true;
    ++out.contradicted;break;
   case STATE::NOT_APPLICABLE:
    if(p.applicable[i]||!empty(c.evidence)||!R::valid(c.review)||!R::same(c.reason,p.rationale[i]))invalid=true;
    ++out.excluded;break;
   default:invalid=true;break;
  }
 }
 out.result=invalid?RESULT::INVALID:out.contradicted?RESULT::CONTRADICTED:
 out.missing?RESULT::HOLD:RESULT::REVIEWABLE;
 return out;
}
struct BATCH {unsigned count{};RECORD record[R::CAPACITY]{};};
struct POLICIES {unsigned count{};POLICY policy[R::CAPACITY]{};};
struct LEDGER {unsigned count{},reviewable{},held{},contradicted{},invalid{};REPORT report[R::CAPACITY]{};RESULT result{RESULT::HOLD};};
// Exact ordered coverage of every active registry record, including roots.
// Missing whole records are structural INVALID, never silently dropped.
constexpr RESULT audit(const R::REGISTRY& registry,const BATCH& batch,const POLICIES& policy,LEDGER& out) noexcept {
 if(!R::valid(registry)||batch.count!=registry.count||policy.count!=registry.count)return RESULT::INVALID;
 LEDGER l{};l.count=registry.count;
 for(unsigned i=0;i<l.count;++i){
  auto& q=l.report[i];q=assess(batch.record[i],registry.node[i],policy.policy[i]);
  switch(q.result){
   case RESULT::REVIEWABLE:++l.reviewable;break;
   case RESULT::HOLD:++l.held;break;
   case RESULT::CONTRADICTED:++l.contradicted;break;
   default:++l.invalid;break;
  }
 }
 l.result=l.invalid?RESULT::INVALID:l.contradicted?RESULT::CONTRADICTED:l.held?RESULT::HOLD:RESULT::REVIEWABLE;
 out=l;return l.result;
}
// Synthetic fixture references are NOT published sources or authenticated reviewers.
constexpr bool fixtures() noexcept {
 R::REGISTRY registry{};registry.catalog=1;registry.revision=1;registry.count=3;
 registry.node[0]={{1,1,1},{2,1,1},{3,1,1},0,R::FAMILY::physics,R::KIND::formal,{},0};
 registry.node[1]={{1,2,1},{2,2,1},{3,2,1},1,R::FAMILY::physics,R::KIND::quantitative,{{4,1,1},{5,1,1},{1,0,0,0,0,0,0}},1};
 registry.node[2]={{1,3,1},{2,3,1},{3,3,1},1,R::FAMILY::physics,R::KIND::categorical,{},12};
 BATCH b{};POLICIES p{};b.count=p.count=3;LEDGER l{};
 for(unsigned j=0;j<3;++j){
  auto& a=p.policy[j];auto& r=b.record[j];
  r.node=registry.node[j];a.record=r.node.identity;
  a.protocol=r.protocol={6,1,1};a.scope=r.scope={7,1,1};
  for(unsigned i=0;i<CELLS;++i){
   a.applicable[i]=(j==1||i<3||i>6);
   if(!a.applicable[i])a.rationale[i]={8,i+1,1};
  }
 }
 if(audit(registry,b,p,l)!=RESULT::HOLD||l.held!=3)return false;
 for(unsigned j=0;j<3;++j)for(unsigned i=0;i<CELLS;++i){
  auto& c=b.record[j].cell[i];const auto& a=p.policy[j];
  c=a.applicable[i]?CELL{STATE::VERIFIED,{9,i+1,1},{10,j+1,1},{}}:
    CELL{STATE::NOT_APPLICABLE,{}, {10,j+1,1},a.rationale[i]};
 }
 if(audit(registry,b,p,l)!=RESULT::REVIEWABLE||l.reviewable!=3||
    l.report[1].verified!=36||l.report[0].excluded!=4)return false;
 auto saved=b.record[1].cell[4];
 b.record[1].cell[4]={STATE::CONTRADICTED,{9,5,1},{10,2,1},{11,1,1}};
 if(audit(registry,b,p,l)!=RESULT::CONTRADICTED||l.contradicted!=1)return false;
 b.record[1].cell[4]={STATE::NOT_APPLICABLE,{}, {10,2,1},{8,5,1}};
 if(audit(registry,b,p,l)!=RESULT::INVALID)return false;
 b.record[1].cell[4]=saved;
 ++b.record[1].node.unit.definition.record;
 if(audit(registry,b,p,l)!=RESULT::INVALID)return false;
 b.record[1].node=registry.node[1];
 b.count=2;
 return audit(registry,b,p,l)==RESULT::INVALID&&l.count==3;
}
// Callable fixture authored, not executed. No release or scientific truth gate.
}
