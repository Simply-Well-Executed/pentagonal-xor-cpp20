// SPDX-License-Identifier: 0BSD
#pragma once
namespace MAXIMUM_NUANCE_SS99 {
using U=unsigned long long;
enum class STATE {OBSERVED,CORROBORATED,INFERRED,DISPUTED,UNKNOWN};
struct EVIDENCE {
 U source_id,claim_id;
 STATE state;
 bool provenance,context,independent,contradiction_preserved;
};
constexpr bool NICE(EVIDENCE e) noexcept {
 return e.source_id&&e.claim_id&&e.provenance&&e.context;
}
constexpr bool KIND(EVIDENCE e) noexcept {return NICE(e)&&e.contradiction_preserved;}
constexpr bool QUALIFIED(EVIDENCE e) noexcept {
 return KIND(e)&&e.independent&&e.state==STATE::CORROBORATED;
}
// Source identifiers and lineage are supplied by the reviewer, not inferred.
// Multiple publishers repeating one upstream source count as one lineage.
enum class POSITION {SUPPORT,CONTRADICT,UNCERTAIN};
struct RECORD {EVIDENCE evidence;U lineage;POSITION position;};
struct REVIEW {U support,contradict,uncertain,unqualified;bool valid;};
template<unsigned N> constexpr REVIEW MEDIA_DIET(const RECORD (&r)[N],U claim) noexcept {
 if(!claim)return {};
 REVIEW out{0,0,0,0,true};
 for(unsigned i=0;i<N;++i){
  const auto e=r[i].evidence;
  if(e.claim_id!=claim)continue;
  if(!NICE(e)||!r[i].lineage||!e.contradiction_preserved){++out.unqualified;continue;}
  // Aggregate each lineage once, retaining any contradiction.
  bool seen=false;
  for(unsigned j=0;j<i;++j)if(r[j].evidence.claim_id==claim&&KIND(r[j].evidence)&&r[j].lineage==r[i].lineage)seen=true;
  if(seen)continue;
  bool support=false,contradict=false,uncertain=false;
  for(unsigned j=i;j<N;++j){
   const auto v=r[j].evidence;
   if(v.claim_id!=claim||!KIND(v)||r[j].lineage!=r[i].lineage)continue;
   if(r[j].position==POSITION::CONTRADICT)contradict=true;
   else if(r[j].position==POSITION::SUPPORT&&QUALIFIED(v))support=true;
   else uncertain=true;
  }
  if(contradict)++out.contradict;
  else if(support)++out.support;
  else ++out.uncertain;
  // A mixed lineage is not additional independent support.
  (void)uncertain;
 }
 return out;
}
struct VIEW {bool observation,framing,context,unknown_retained;};
constexpr bool MEDIA_VIEWING_EYE(VIEW v) noexcept {
 return v.observation&&v.framing&&v.context&&v.unknown_retained;
}
enum class STATUS {HOLD,REVIEW_CONFLICT,REVIEWABLE};
// No attribution of intent or coordination from a discrepancy alone.
constexpr STATUS CONSPIRAEYE(REVIEW r) noexcept {
 if(!r.valid)return STATUS::HOLD;
 if(r.contradict)return STATUS::REVIEW_CONFLICT;
 return r.support>=2&&r.unqualified==0?STATUS::REVIEWABLE:STATUS::HOLD;
}
constexpr bool fixtures() noexcept {
 constexpr RECORD r[]={
 {{1,9,STATE::CORROBORATED,true,true,true,true},10,POSITION::SUPPORT},
 {{2,9,STATE::CORROBORATED,true,true,true,true},10,POSITION::SUPPORT},
 {{3,9,STATE::CORROBORATED,true,true,true,true},11,POSITION::SUPPORT},
 {{4,9,STATE::DISPUTED,true,true,false,true},12,POSITION::CONTRADICT}};
 auto v=MEDIA_DIET(r,9);
 return v.support==2&&v.contradict==1&&CONSPIRAEYE(v)==STATUS::REVIEW_CONFLICT
 &&!QUALIFIED({1,9,STATE::UNKNOWN,true,true,true,true})
 &&!MEDIA_VIEWING_EYE({true,true,true,false});
}
static_assert(fixtures());
inline constexpr bool AUTOMATIC_TRUTH_CLAIM=false;
inline constexpr bool AUTOMATIC_INTENT_INFERENCE=false;
}
