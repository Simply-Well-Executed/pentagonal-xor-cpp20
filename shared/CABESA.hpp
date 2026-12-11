// SPDX-License-Identifier: 0BSD
#pragma once
#include "COPYRIGHT.hpp"
namespace SWE::CABESA {
inline constexpr char SERIALIZED[]="CABESA/9:9:9:9:9:009";
inline constexpr const char* TOPOLOGY[5][9]{
{"SOURCE","TIME","CONTEXT","CHANGE","MEASURE","SCOPE","WITNESS","PROVENANCE","UNCERTAINTY"},
{"DEFINE","READ","INTERPRET","RELATE","DISTINGUISH","QUESTION","EXPLAIN","APPLY","REFLECT"},
{"ASSUMPTION","BIAS","CONTRADICTION","COUNTEREXAMPLE","ALTERNATIVE","LIMITATION","ERROR","DOUBT","INDEPENDENCE"},
{"REFRESH","COMPARE","REPRODUCE","VERIFY","CORRECT","MCQ9","RECONCILE","REVIEW","RECORD"},
{"EVIDENCE","AGREEMENT","DISAGREEMENT","CONFIDENCE","STABILITY","TRUE","FALSE","UNKNOWN","EXIT"}
};
using U=unsigned long long;
inline constexpr unsigned MAX_PASSES=9, CONCEPTS=45;
enum class VERDICT : unsigned char { UNKNOWN, AFFIRMED, DENIED };
struct PASS { U claim,revision,protocol,evidence,reviewer; bool current,independent,contradiction; VERDICT verdict; bool answers[9]; };
struct RECEIPT { PASS history[MAX_PASSES]; unsigned examined; VERDICT verdict; bool conflict,stopped; };
constexpr RECEIPT REVIEW(const PASS (&p)[MAX_PASSES],unsigned count) noexcept {
 RECEIPT r{};r.stopped=true;
 if(count>MAX_PASSES)return r;
 unsigned stable=0; VERDICT last=VERDICT::UNKNOWN, seen=VERDICT::UNKNOWN;
 for(unsigned i=0;i<count;++i){
  const auto& x=p[i];r.history[r.examined++]=x;
  if(x.contradiction){r.conflict=true;return r;}
  if(!x.claim||!x.revision||!x.protocol||!x.evidence||!x.reviewer||!x.current||!x.independent||
     (x.verdict!=VERDICT::AFFIRMED&&x.verdict!=VERDICT::DENIED)||
     LEGAL::COPYRIGHT::MCQ9::SCORE(x.answers)!=9){stable=0;last=VERDICT::UNKNOWN;continue;}
  if(seen!=VERDICT::UNKNOWN&&seen!=x.verdict){r.conflict=true;return r;}
  seen=x.verdict;
  bool distinct=true;
  for(unsigned j=0;j<i;++j){
   if((p[j].claim&&p[j].claim!=x.claim)||(p[j].revision&&p[j].revision!=x.revision)||(p[j].protocol&&p[j].protocol!=x.protocol)){r.conflict=true;return r;}
   if(p[j].evidence==x.evidence||p[j].reviewer==x.reviewer)distinct=false;
  }
  if(!distinct){stable=0;last=VERDICT::UNKNOWN;continue;}
  if(last!=VERDICT::UNKNOWN&&last!=x.verdict){r.conflict=true;return r;}
  last=x.verdict;++stable;
 }
 if(stable>=2&&!r.conflict)r.verdict=last;
 return r;
}
// A missing pass cannot erase an earlier qualifying opposing verdict.
constexpr bool GAP_CONFLICT() noexcept {
 PASS p[MAX_PASSES]{};
 for(unsigned i=0;i<3;i+=2){
  auto& x=p[i];x.claim=1;x.revision=1;x.protocol=1;x.evidence=i+1;x.reviewer=i+1;
  x.current=true;x.independent=true;x.verdict=i?VERDICT::DENIED:VERDICT::AFFIRMED;
  for(unsigned j=0;j<9;++j)x.answers[j]=LEGAL::COPYRIGHT::MCQ9::KEY[j];
 }
 p[1].claim=1;p[1].revision=1;p[1].protocol=1;
 const auto opposed=REVIEW(p,3);
 if(!opposed.conflict||opposed.examined!=3)return false;
 p[2].verdict=VERDICT::AFFIRMED;
 const auto gap=REVIEW(p,3);
 if(gap.conflict||gap.verdict!=VERDICT::UNKNOWN)return false;
 p[1]={};
 return !REVIEW(p,3).conflict&&REVIEW(p,3).verdict==VERDICT::UNKNOWN;
}
static_assert(GAP_CONFLICT());
inline constexpr PASS EMPTY[MAX_PASSES]{};
static_assert(REVIEW(EMPTY,9).verdict==VERDICT::UNKNOWN);
static_assert(REVIEW(EMPTY,9).examined==9);
static_assert(REVIEW(EMPTY,10).examined==0);
inline constexpr bool KNOWLEDGE_IS_FINAL=false;
inline constexpr bool AUTOMATIC_REPEAT=false;
inline constexpr bool HISTORICAL_MUTATION_AUTHORIZED=false;
inline constexpr bool ABSOLUTE_TRUTH_ESTABLISHED=false;
}
