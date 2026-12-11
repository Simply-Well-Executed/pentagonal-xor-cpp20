// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_DISCIPLINE_RESOLUTION_R01.hpp"
// Exploratory offline evidence grouping; never statistical independence certification.
namespace GLONASS::STUDY_INDEPENDENCE {
namespace D=::GLONASS::DISCIPLINE_RESOLUTION;
namespace E=D::E; namespace R=D::R;
using REF=R::REF;
inline constexpr unsigned CAPACITY=32, MAX_DATASETS=9;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
enum class RESULT { HOLD, INVALID, CONFLICT, REVIEWABLE };
enum class RELATION { UNKNOWN, SHARED, DISJOINT };
struct STUDY {
 REF publication{},study{},analysis{},claim{},protocol{},scope{},lineage{};
 unsigned count{};REF dataset[MAX_DATASETS]{};
};
constexpr bool valid(const STUDY& s) noexcept {
 if(!R::valid(s.publication)||!R::valid(s.study)||!R::valid(s.analysis)||
 !R::valid(s.claim)||!R::valid(s.protocol)||!R::valid(s.scope)||!R::valid(s.lineage)||
 !s.count||s.count>MAX_DATASETS)return false;
 for(unsigned i=0;i<s.count;++i){
  if(!R::valid(s.dataset[i]))return false;
  for(unsigned j=0;j<i;++j)if(R::same(s.dataset[i],s.dataset[j]))return false;
 }
 return true;
}
// Stable catalog+record identity across revisions; different catalog IDs alone prove nothing.
constexpr bool entity(REF a,REF b) noexcept {return R::valid(a)&&R::valid(b)&&a.catalog==b.catalog&&a.record==b.record;}
constexpr bool same(const STUDY& a,const STUDY& b) noexcept {
 if(!valid(a)||!valid(b)||a.count!=b.count||!R::same(a.publication,b.publication)||
 !R::same(a.study,b.study)||!R::same(a.analysis,b.analysis)||!R::same(a.claim,b.claim)||
 !R::same(a.protocol,b.protocol)||!R::same(a.scope,b.scope)||!R::same(a.lineage,b.lineage))return false;
 for(unsigned i=0;i<a.count;++i)if(!R::same(a.dataset[i],b.dataset[i]))return false;
 return true;
}
constexpr bool known_shared(const STUDY& a,const STUDY& b) noexcept {
 if(entity(a.study,b.study)||entity(a.analysis,b.analysis)||entity(a.lineage,b.lineage))return true;
 for(unsigned i=0;i<a.count;++i)for(unsigned j=0;j<b.count;++j)
  if(entity(a.dataset[i],b.dataset[j]))return true;
 return false;
}
// External pair assessment must cover all datasets and ancestry, shared participants,
// controls, sampling frames, reused measurements, derivative data and other dependencies.
// DISJOINT means reviewed absence of identified overlap in scope, not probabilistic independence.
struct PAIR {REF left{},right{},claim{},protocol{},scope{},evidence{},review{};RELATION relation{RELATION::UNKNOWN};};
struct INPUT {REF claim{},protocol{},scope{},manifest{};unsigned count{};STUDY row[CAPACITY]{};};
struct REPORT {
 unsigned publications{},studies{},datasets{},analyses{},rows{},pairs{},shared{},disjoint{},unknown{},groups{};
 unsigned group[CAPACITY]{};
 bool groups_complete{};
 RESULT result{RESULT::HOLD};
 D::SCIENCE scientific_validity{D::SCIENCE::UNASSESSED};
};
constexpr unsigned root(const unsigned (&p)[CAPACITY],unsigned i) noexcept {
 while(p[i]!=i)i=p[i];return i;
}
constexpr void join(unsigned (&p)[CAPACITY],unsigned i,unsigned j) noexcept {
 i=root(p,i);j=root(p,j);if(i!=j){if(i<j)p[j]=i;else p[i]=j;}
}
// Resolver returns MATCH only for externally authenticated and fully reconciled lineage.
// Pair resolver likewise must resolve the evidence, reviewer, authority and scope externally.
// Input must be an externally frozen complete claim-specific manifest, not selected favorable papers.
template<class StudyResolver,class PairResolver>
constexpr RESULT audit(const INPUT& input,const INPUT& expected,StudyResolver& sr,PairResolver& pr,REPORT& out) noexcept {
 if(!R::valid(input.claim)||!R::valid(input.protocol)||!R::valid(input.scope)||!R::valid(input.manifest)||
 !R::same(input.claim,expected.claim)||!R::same(input.protocol,expected.protocol)||
 !R::same(input.scope,expected.scope)||!R::same(input.manifest,expected.manifest)||
 !input.count||input.count>CAPACITY||input.count!=expected.count)return RESULT::INVALID;
 REPORT r{};r.rows=input.count;unsigned p[CAPACITY]{};
 REF datasets[CAPACITY*MAX_DATASETS]{};bool unresolved=false;
 for(unsigned i=0;i<input.count;++i){
  const auto& s=input.row[i];p[i]=i;
  if(!same(s,expected.row[i])||!R::same(s.claim,input.claim)||!R::same(s.protocol,input.protocol)||!R::same(s.scope,input.scope))return RESULT::INVALID;
  auto status=sr(s);
  if(!D::known(status)||status==D::STATE::CONFLICT)return RESULT::CONFLICT;
  if(status!=D::STATE::MATCH)unresolved=true;
  bool pub=true,study=true,analysis=true;
  for(unsigned j=0;j<i;++j){
   const auto& t=input.row[j];
   if(R::same(s.publication,t.publication)&&R::same(s.analysis,t.analysis))return RESULT::INVALID;
   if(entity(s.publication,t.publication))pub=false;
   if(entity(s.study,t.study))study=false;
   if(entity(s.analysis,t.analysis))analysis=false;
  }
  r.publications+=pub;r.studies+=study;r.analyses+=analysis;
  for(unsigned k=0;k<s.count;++k){
   bool fresh=true;
   for(unsigned j=0;j<r.datasets;++j)if(entity(datasets[j],s.dataset[k]))fresh=false;
   if(fresh)datasets[r.datasets++]=s.dataset[k];
  }
 }
 for(unsigned i=0;i<input.count;++i)for(unsigned j=i+1;j<input.count;++j){
  ++r.pairs;const auto& a=input.row[i];const auto& b=input.row[j];PAIR w{};
  auto status=pr(a,b,w);
  if(!D::known(status)||status==D::STATE::CONFLICT)return RESULT::CONFLICT;
  RELATION rel=known_shared(a,b)?RELATION::SHARED:RELATION::UNKNOWN;
  if(status==D::STATE::MATCH){
   if(!R::same(w.left,a.analysis)||!R::same(w.right,b.analysis)||
    !R::same(w.claim,input.claim)||!R::same(w.protocol,input.protocol)||!R::same(w.scope,input.scope)||
    !R::valid(w.evidence)||!R::valid(w.review))return RESULT::CONFLICT;
   if(w.relation!=RELATION::SHARED&&w.relation!=RELATION::DISJOINT&&w.relation!=RELATION::UNKNOWN)return RESULT::CONFLICT;
   if(rel==RELATION::SHARED&&w.relation==RELATION::DISJOINT)return RESULT::CONFLICT;
   if(w.relation!=RELATION::UNKNOWN)rel=w.relation;
  }
  if(rel==RELATION::SHARED){++r.shared;join(p,i,j);}
  else if(rel==RELATION::DISJOINT)++r.disjoint;
  else ++r.unknown;
 }
 // A-C may be disjoint even when A-B and B-C share different observations.
 // Connected components deliberately conservatively group all linked rows.
 for(unsigned i=0;i<input.count;++i){r.group[i]=root(p,i);if(r.group[i]==i)++r.groups;}
 r.groups_complete=!unresolved&&!r.unknown;
 r.result=r.groups_complete?RESULT::REVIEWABLE:RESULT::HOLD;
 out=r;return r.result;
}
// B08 replication gate (cell 25): group target only, never overrides other JEMERALD gates.
// A prior report is diagnostic, not a transferable admission token.
constexpr RESULT replication(const REPORT& r,unsigned target) noexcept {
 if(!target||target>CAPACITY)return RESULT::INVALID;
 if(r.result==RESULT::INVALID||r.result==RESULT::CONFLICT)return r.result;
 return r.result==RESULT::REVIEWABLE&&r.groups_complete&&r.groups>=target?RESULT::REVIEWABLE:RESULT::HOLD;
}
constexpr bool fixtures() noexcept {
 INPUT in{};in.claim={1,1,1};in.protocol={2,1,1};in.scope={3,1,1};in.manifest={4,1,1};in.count=3;
 for(unsigned i=0;i<3;++i){
  auto& s=in.row[i];s.publication={5,i+1,1};s.study={6,i+1,1};s.analysis={7,i+1,1};
  s.claim=in.claim;s.protocol=in.protocol;s.scope=in.scope;s.lineage={8,i+1,1};
  s.count=1;s.dataset[0]={9,i+1,1};
 }
 in.row[1].dataset[0]={9,1,2}; // revised dataset, same underlying identity
 auto sr=[](const STUDY&) constexpr noexcept {return D::STATE::MATCH;};
 auto pr=[](const STUDY& a,const STUDY& b,PAIR& w) constexpr noexcept {
  w={a.analysis,b.analysis,a.claim,a.protocol,a.scope,{10,1,1},{11,1,1},
     known_shared(a,b)?RELATION::SHARED:RELATION::DISJOINT};return D::STATE::MATCH;
 };
 REPORT r{};
 if(audit(in,in,sr,pr,r)!=RESULT::REVIEWABLE||r.publications!=3||r.datasets!=2||
 r.groups!=2||r.shared!=1||r.disjoint!=2||replication(r,3)!=RESULT::HOLD||
 replication(r,2)!=RESULT::REVIEWABLE)return false;
 auto missing=[](const STUDY&,const STUDY&,PAIR&) constexpr noexcept {return D::STATE::MISSING;};
 if(audit(in,in,sr,missing,r)!=RESULT::HOLD||r.unknown!=2||r.groups_complete)return false;
 auto bad=[](const STUDY& a,const STUDY& b,PAIR& w) constexpr noexcept {
  w={a.analysis,b.analysis,a.claim,a.protocol,a.scope,{10,1,1},{11,1,1},RELATION::DISJOINT};return D::STATE::MATCH;
 };
 return audit(in,in,sr,bad,r)==RESULT::CONFLICT&&r.result==RESULT::HOLD;
}
// Synthetic fixtures only; no participant identifiers, native execution or external source ingestion.
}
