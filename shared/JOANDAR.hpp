// SPDX-License-Identifier: 0BSD
#pragma once
// JOANDAR: isolated optimizer-review snapshot. Do not include alongside originals.
// Original namespaces and bodies retained verbatim; unused local includes removed.
// Source commit: d7d0cd59af58427118ffcab105daf690f1456adc

// BEGIN shared/REELNATIVE_HELICAL_INTERPREDICT.hpp
// Git blob: 123529b44f451326196f6a1ab15626ded1a002b2
namespace HELICAL_TDM {
using U=unsigned long long;
inline constexpr U MAX=~0ULL;
struct SLOT {U channel,local;bool valid;};
struct INDEX {U value;bool valid;};
constexpr SLOT YIN(U index,U channels) noexcept {
 return channels?SLOT{index%channels,index/channels,true}:SLOT{};
}
constexpr INDEX YAN(SLOT s,U channels) noexcept {
 if(!s.valid||!channels||s.channel>=channels||s.local>(MAX-s.channel)/channels)return {};
 return {s.local*channels+s.channel,true};
}
struct RATIO {U primary,period;};
constexpr bool VALID(RATIO r) noexcept {return r.period&&r.primary<=r.period;}
constexpr bool PRIMARY(U index,RATIO r) noexcept {return VALID(r)&&index%r.period<r.primary;}
// Synthetic phase allocation, not VHS mechanics or an H.264 slice parser.
constexpr bool fixtures() noexcept {
 U primary=0;
 for(U i=0;i<128;++i){
  auto r=YAN(YIN(i,16),16);
  if(!r.valid||r.value!=i)return false;
  if(PRIMARY(i,{5,8}))++primary;
 }
 return primary==80&&!YAN({0,MAX,true},16).valid&&!YIN(0,0).valid;
}
static_assert(fixtures());
}
namespace REELNATIVE_INTERPREDICT {
using U=unsigned long long;
enum class TYPE {I,P,B};
struct PICTURE {U id;TYPE type;U reference_a,reference_b;};
// Reference IDs must be present earlier in decoding order. Presentation
// order may differ. This is a deliberately restricted synthetic dependency
// model, not the complete H.264 reference-picture rules.
template<unsigned N> constexpr bool VALID(const PICTURE (&p)[N]) noexcept {
 for(unsigned i=0;i<N;++i){
  if(!p[i].id)return false;
  bool a=false,b=false;
  for(unsigned j=0;j<i;++j){
   if(p[j].id==p[i].id)return false;
   a=a||p[j].id==p[i].reference_a;
   b=b||p[j].id==p[i].reference_b;
  }
  switch(p[i].type){
   case TYPE::I:if(p[i].reference_a||p[i].reference_b)return false;break;
   case TYPE::P:if(!a||p[i].reference_b)return false;break;
   case TYPE::B:if(!a||!b||p[i].reference_a==p[i].reference_b)return false;break;
   default:return false;
  }
 }
 return true;
}
struct SAMPLE {unsigned value;bool valid;};
constexpr SAMPLE RECONSTRUCT(unsigned reference,int residual) noexcept {
 if(reference>255||residual < -255||residual>255)return {};
 int v=int(reference)+residual;
 return v>=0&&v<=255?SAMPLE{unsigned(v),true}:SAMPLE{};
}
struct RESIDUAL {int value;bool valid;};
constexpr RESIDUAL DIFFERENCE(unsigned source,unsigned reference) noexcept {
 if(source>255||reference>255)return {};
 return {int(source)-int(reference),true};
}
constexpr bool fixtures() noexcept {
 constexpr PICTURE good[]={{1,TYPE::I,0,0},{3,TYPE::P,1,0},{2,TYPE::B,1,3}};
 constexpr PICTURE bad[]={{1,TYPE::I,0,0},{2,TYPE::B,1,3}};
 if(!VALID(good)||VALID(bad))return false;
 for(unsigned a=0;a<256;++a)for(unsigned b=0;b<256;++b){
  auto d=DIFFERENCE(a,b);auto r=RECONSTRUCT(b,d.value);
  if(!d.valid||!r.valid||r.value!=a)return false;
 }
 return !RECONSTRUCT(255,1).valid;
}
static_assert(fixtures());
}
// END shared/REELNATIVE_HELICAL_INTERPREDICT.hpp

// BEGIN shared/REELNATIVE_OPTICAL.hpp
// Git blob: f3dc7ee600bcec501b6af810fbf73f38f54d6fca
namespace REELNATIVE_OPTICAL {
using U=unsigned long long;
inline constexpr U MAX=~0ULL;
// Project-local grid arithmetic. No claim of equipment support or ITU conformance.
enum class DOMAIN {CWDM_WAVELENGTH_PM,DWDM_FREQUENCY_HZ};
struct GRID {DOMAIN domain;U first,spacing,count;};
struct CHANNEL {DOMAIN domain;U coordinate;bool valid;};
constexpr bool VALID(GRID g) noexcept {
 return (g.domain==DOMAIN::CWDM_WAVELENGTH_PM||g.domain==DOMAIN::DWDM_FREQUENCY_HZ)
  &&g.first&&g.spacing&&g.count&&(g.count-1)<=(MAX-g.first)/g.spacing;
}
constexpr CHANNEL YAN(GRID g,U index) noexcept {
 if(!VALID(g)||index>=g.count)return {};
 return {g.domain,g.first+index*g.spacing,true};
}
struct INDEX {U value;bool valid;};
constexpr INDEX YIN(GRID g,CHANNEL c) noexcept {
 if(!VALID(g)||!c.valid||c.domain!=g.domain||c.coordinate<g.first)return {};
 U delta=c.coordinate-g.first;
 if(delta%g.spacing||delta/g.spacing>=g.count)return {};
 return {delta/g.spacing,true};
}
// Illustrative grids, not provisioned capacity or a certified equipment plan.
inline constexpr GRID CWDM{DOMAIN::CWDM_WAVELENGTH_PM,1271000,20000,18};
inline constexpr GRID DWDM{DOMAIN::DWDM_FREQUENCY_HZ,191300000000000ULL,50000000000ULL,80};
constexpr bool ROUNDTRIP(GRID g) noexcept {
 if(!VALID(g)||g.count>1024)return false;
 for(U i=0;i<g.count;++i){auto r=YIN(g,YAN(g,i));if(!r.valid||r.value!=i)return false;}
 return !YAN(g,g.count).valid;
}
static_assert(ROUNDTRIP(CWDM)&&ROUNDTRIP(DWDM));
static_assert(!VALID({DOMAIN::DWDM_FREQUENCY_HZ,MAX,1,2}));
static_assert(!YIN(CWDM,{DOMAIN::DWDM_FREQUENCY_HZ,1271000,true}).valid);
}
// END shared/REELNATIVE_OPTICAL.hpp

// BEGIN shared/MAXIMUM_NUANCE_SS99.hpp
// Git blob: 950ad385bcb6fc02a171e197a76f3a96f395612a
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
// END shared/MAXIMUM_NUANCE_SS99.hpp
