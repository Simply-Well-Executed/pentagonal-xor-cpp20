// SPDX-License-Identifier: 0BSD
#pragma once
namespace JEWLIESTLONSTAR::SILVERTHREAD_08 {
using U=unsigned long long;
enum class STATUS { UNKNOWN, HOLD, CANDIDATE };
enum class UNIT { UNKNOWN, PEOPLE, DOSES, EVENTS, PERSON_TIME };
struct RECORD {
 U source, lineage, cohort, protocol, datum, cases, denominator;
 UNIT unit;
 bool source_verified, definition_matched, window_matched;
};
struct AUDIT { U observations, lineages; STATUS status; };
// Metadata admission only; caller attestations are not authenticated evidence.
// No pooled participant count inferred; overlap review remains separate.
template<unsigned N> constexpr AUDIT REVIEW(const RECORD (&r)[N]) noexcept {
 AUDIT a{N,0,STATUS::HOLD};
 if constexpr(N<1||N>100)return a;
 for(unsigned i=0;i<N;++i){
  const auto& x=r[i];
  if(!x.source||!x.lineage||!x.cohort||!x.protocol||!x.datum||
     !x.denominator||x.unit==UNIT::UNKNOWN||!x.source_verified||
     !x.definition_matched||!x.window_matched)return a;
  if(x.unit!=UNIT::PEOPLE&&x.unit!=UNIT::DOSES&&
     x.unit!=UNIT::EVENTS&&x.unit!=UNIT::PERSON_TIME)return a;
  if(x.protocol!=r[0].protocol||x.unit!=r[0].unit)return a;
  bool first=true;
  for(unsigned j=0;j<i;++j){
   if(x.datum==r[j].datum)return a;
   if(x.lineage==r[j].lineage)first=false;
  }
  if(first)++a.lineages;
 }
 if(N>=9&&a.lineages>=9)a.status=STATUS::CANDIDATE;
 return a;
}
constexpr bool fixtures() noexcept {
 RECORD r[9]{};
 for(unsigned i=0;i<9;++i)r[i]={i+1ULL,i+1ULL,i+1ULL,1,i+1ULL,1,100,UNIT::PEOPLE,true,true,true};
 if(REVIEW(r).status!=STATUS::CANDIDATE)return false;
 r[8].lineage=1;if(REVIEW(r).status!=STATUS::HOLD)return false;
 r[8].lineage=9;r[8].datum=1;if(REVIEW(r).status!=STATUS::HOLD)return false;
 r[8].datum=9;r[8].denominator=0;if(REVIEW(r).status!=STATUS::HOLD)return false;
 r[8].denominator=100;r[8].unit=UNIT::DOSES;
 return REVIEW(r).status==STATUS::HOLD;
}
static_assert(fixtures());
}
