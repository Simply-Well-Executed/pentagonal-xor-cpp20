// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERTHREAD_08.hpp"
#include "SILVERTHREAD_07.hpp"
namespace JEWLIESTLONSTAR::SILVERTHREAD_08::REVISION_02 {
using namespace JEWLIESTLONSTAR::SILVERTHREAD_08;
struct SOURCE { U id,lineage,revision; };
struct MEASUREMENT { RECORD record; U source_revision; };
struct REPORT { U observations,lineages; bool metadata_candidate,joined; };
// Source registry is supplied by caller; labels and attestations are not authentication.
// One-to-one join in canonical serial order. No pooled people count or rate conversion.
template<unsigned N,unsigned M> constexpr REPORT JOIN(
 const MEASUREMENT (&m)[N], const SOURCE (&s)[M],
 const SILVERTHREAD_07::ROW (&rows)[N]) noexcept {
 REPORT out{};
 if constexpr(N<2||N>100||M<1||M>100)return out;
 for(unsigned i=0;i<M;++i){
  if(!s[i].id||!s[i].lineage||!s[i].revision)return out;
  for(unsigned j=0;j<i;++j)if(s[i].id==s[j].id)return out;
 }
 RECORD r[N]{};
 for(unsigned i=0;i<N;++i){
  r[i]=m[i].record;
  if(rows[i].datum_id<=0||rows[i].source_id<=0||
     static_cast<U>(rows[i].datum_id)!=r[i].datum||
     static_cast<U>(rows[i].source_id)!=r[i].source)return out;
  bool matched=false;
  for(unsigned j=0;j<M;++j)
   if(s[j].id==r[i].source&&s[j].lineage==r[i].lineage&&
      s[j].revision==m[i].source_revision)matched=true;
  if(!matched)return out;
  for(unsigned j=0;j<i;++j)
   if(r[i].source==r[j].source&&r[i].cohort==r[j].cohort&&
      r[i].protocol==r[j].protocol)return out;
 }
 const auto audit=REVIEW(r);
 const auto diagram=SILVERTHREAD_07::BUILD(rows);
 out.observations=audit.observations;out.lineages=audit.lineages;
 out.metadata_candidate=audit.status==STATUS::CANDIDATE;
 out.joined=diagram.valid&&out.metadata_candidate;
 return out;
}
constexpr bool fixtures() noexcept {
 MEASUREMENT m[9]{};SOURCE s[9]{};SILVERTHREAD_07::ROW r[9]{};
 for(unsigned i=0;i<9;++i){
  U id=i+1ULL;
  m[i]={{id,id,id,1,id,1,100,UNIT::PEOPLE,true,true,true},1};
  s[i]={id,id,1};r[i]={static_cast<I>(id),1,static_cast<I>(id)};
 }
 if(!JOIN(m,s,r).joined)return false;
 m[8].source_revision=2;if(JOIN(m,s,r).joined)return false;
 m[8].source_revision=1;r[8].source_id=1;if(JOIN(m,s,r).joined)return false;
 r[8].source_id=9;s[8].id=1;return !JOIN(m,s,r).joined;
}
static_assert(fixtures());
}
