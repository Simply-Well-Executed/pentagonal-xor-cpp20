/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "LEGAL_PROSPECTIVE_APPLYING.hpp"
#include "sociology/HUMANISM.hpp"
#include "INTEGRITY.hpp"
namespace SWE::LEGAL_COREAO {
using U64=unsigned long long;
namespace LP=::SWE::LEGAL_PROSPECTIVE;
namespace AP=LP::APPLYING;
namespace HU=::SWE::sociology::humanism;
namespace IN=::swe::integrity;
inline constexpr unsigned HALF=180,TURN=360,CORE_TOLERANCE=5,COUNT=9;
enum class EVIDENCE:unsigned char {UNKNOWN,NO,YES};
enum class STATE:unsigned char {INVALID,HOLD,CONTESTED,BLOCKED,REVIEW_READY};
struct KEY {U64 objective,issue,authority,scope,protocol,source_revision;};
constexpr bool VALID(KEY k) noexcept {return k.objective&&k.issue&&k.authority&&k.scope&&k.protocol&&k.source_revision;}
constexpr bool MATCH(KEY a,KEY b) noexcept {return VALID(a)&&VALID(b)&&a.objective==b.objective&&a.issue==b.issue&&a.authority==b.authority&&a.scope==b.scope&&a.protocol==b.protocol&&a.source_revision==b.source_revision;}
// Nine equal questions asked from each direction; no human worth score.
enum class AXIS:unsigned char {AUTHORITY,FACTS,APPLICABILITY,PROCEDURE,REMEDY,ACCESS,CONFLICT,ALTERNATIVE,CONSEQUENCE};
struct ITEM {EVIDENCE answer;U64 evidence;};
struct SIDE {KEY key;unsigned bearing;U64 author,receipt;ITEM item[COUNT];};
struct AIRGAP {HU::HUMANISM humanism;EVIDENCE consent,privacy,noncoercion,access,review_route;U64 receipt;};
struct CORE {unsigned bearing;U64 reviewer,receipt;KEY key;};
struct REPORT {unsigned unknown_mask,disagreement_mask,negative_mask,airgap_mask,angular_residual;STATE state;bool automatic_action;};
constexpr bool KNOWN(EVIDENCE e) noexcept {return e==EVIDENCE::NO||e==EVIDENCE::YES;}
constexpr bool VALID_ITEM(ITEM x) noexcept {return x.answer==EVIDENCE::UNKNOWN?x.evidence==0:KNOWN(x.answer)&&x.evidence!=0;}
constexpr unsigned DISTANCE(unsigned a,unsigned b) noexcept {if(a>=TURN||b>=TURN)return TURN;const unsigned d=a>b?a-b:b-a;return d>HALF?TURN-d:d;}
constexpr unsigned MIRROR(unsigned a) noexcept {return a<TURN?(a+HALF)%TURN:TURN;}
constexpr REPORT INSPECT(const SIDE& yin,const SIDE& yang,CORE core,AIRGAP air) noexcept {
 REPORT r{};
 if(!MATCH(yin.key,yang.key)||!MATCH(yin.key,core.key)||yin.bearing>=TURN||yang.bearing>=TURN||core.bearing>=TURN||
 !yin.author||!yang.author||!core.reviewer||yin.author==yang.author||core.reviewer==yin.author||core.reviewer==yang.author||
 !yin.receipt||!yang.receipt||!core.receipt||!air.receipt||yin.receipt==yang.receipt||core.receipt==yin.receipt||core.receipt==yang.receipt||
 air.receipt==core.receipt||air.receipt==yin.receipt||air.receipt==yang.receipt)return r;
 // CORE bearing is a declared independent bisector of the two nominal opposing axes.
 // Compare each side to its expected +/-90 degree bearing, not to an evidence score.
 const unsigned e1=DISTANCE(yin.bearing,(core.bearing+270)%TURN),e2=DISTANCE(yang.bearing,(core.bearing+90)%TURN);
 r.angular_residual=e1>e2?e1:e2;
 for(unsigned i=0;i<COUNT;++i){
  const auto a=yin.item[i],b=yang.item[i];if(!VALID_ITEM(a)||!VALID_ITEM(b))return {};
  const unsigned bit=1u<<i;
  if(!KNOWN(a.answer)||!KNOWN(b.answer))r.unknown_mask|=bit;
  else if(a.answer!=b.answer)r.disagreement_mask|=bit;
  if(a.answer==EVIDENCE::NO||b.answer==EVIDENCE::NO)r.negative_mask|=bit;
 }
 const EVIDENCE checks[]={air.consent,air.privacy,air.noncoercion,air.access,air.review_route};
 bool denied=!HU::QUALIFY(air.humanism),unknown=false;
 if(denied)r.airgap_mask|=1u;
 for(unsigned i=0;i<5;++i){
  if(checks[i]!=EVIDENCE::YES){r.airgap_mask|=1u<<(i+1);if(checks[i]==EVIDENCE::NO)denied=true;else if(checks[i]==EVIDENCE::UNKNOWN)unknown=true;else return {};}
 }
 r.state=denied?STATE::BLOCKED:unknown?STATE::HOLD:r.disagreement_mask||r.negative_mask?STATE::CONTESTED:
 r.unknown_mask||r.angular_residual>CORE_TOLERANCE?STATE::HOLD:STATE::REVIEW_READY;
 return r;
}
// Actual application and INTEGRITY source witnesses consumed, not fabricated summaries.
struct COMPOSITION {REPORT core;AP::WITNESS application;IN::REPORT integrity;STATE state;bool automatic_action;};
constexpr COMPOSITION COREAO(const SIDE& y,const SIDE& z,CORE c,AIRGAP h,const LP::STACK& stack,AP::APPLICATION a,const IN::WITNESS& w) noexcept {
 COMPOSITION r{INSPECT(y,z,c,h),AP::INSPECT(stack,a),IN::INSPECT(w),STATE::HOLD,false};
 if(r.core.state==STATE::INVALID||r.application.state==AP::STATE::INVALID){r.state=STATE::INVALID;return r;}
 if(r.core.state==STATE::BLOCKED||r.integrity.state==IN::STATE::BREACH){r.state=STATE::BLOCKED;return r;}
 if(r.core.state==STATE::CONTESTED){r.state=STATE::CONTESTED;return r;}
 // Explicit crosswalk: candidate=source revision; discovery=objective; baseline=authority.
 const auto k=w.observation_key;
 if(!LP::VALID(a.precedent)||!MATCH(y.key,c.key)||c.key.objective!=a.objective.identity||c.key.issue!=a.objective.issue||
 c.key.authority!=a.authority_receipt||c.key.scope!=a.objective.jurisdiction||
 k.discovery!=c.key.objective||k.baseline!=c.key.authority||k.candidate!=c.key.source_revision||k.scope!=c.key.scope)return r;
 // Protocol has no authenticated mapping in the current application or integrity types.
 // Preserve HOLD even when every local predicate agrees.
 return r;
}
inline constexpr bool HUMAN_WORTH_SCORED=false,NEUTRALITY_EQUALS_TRUTH=false,AUTOMATIC_ADJUDICATION=false,NATIVE_QUALIFIED=false;
constexpr KEY key() noexcept {return {1,2,4,8,11,12};}
constexpr SIDE side(bool yang=false) noexcept {SIDE s{key(),yang?180u:0u,yang?2u:1u,yang?22u:21u,{}};for(unsigned i=0;i<COUNT;++i)s.item[i]={EVIDENCE::YES,100u+i};return s;}
constexpr CORE center() noexcept {return {90,3,23,key()};}
constexpr AIRGAP safe() noexcept {return {{true,true,true,true},EVIDENCE::YES,EVIDENCE::YES,EVIDENCE::YES,EVIDENCE::YES,EVIDENCE::YES,24};}
constexpr bool C01() noexcept {for(unsigned a=0;a<TURN;++a)if(MIRROR(MIRROR(a))!=a||DISTANCE(a,MIRROR(a))!=180)return false;return true;}
constexpr bool C02() noexcept {return INSPECT(side(),side(true),center(),safe()).state==STATE::REVIEW_READY;}
constexpr bool C03() noexcept {auto z=side(true);z.bearing=185;auto a=INSPECT(side(),z,center(),safe());z.bearing=186;auto b=INSPECT(side(),z,center(),safe());return a.angular_residual==5&&a.state==STATE::REVIEW_READY&&b.state==STATE::HOLD;}
constexpr bool C04() noexcept {auto z=side(true);z.item[4]={EVIDENCE::NO,200};auto r=INSPECT(side(),z,center(),safe());return r.state==STATE::CONTESTED&&r.disagreement_mask==16&&r.negative_mask==16;}
constexpr bool C05() noexcept {auto z=side(true);z.item[0]={};return INSPECT(side(),z,center(),safe()).state==STATE::HOLD;}
constexpr bool C06() noexcept {auto h=safe();h.noncoercion=EVIDENCE::NO;return INSPECT(side(),side(true),center(),h).state==STATE::BLOCKED;}
constexpr bool C07() noexcept {auto h=safe();h.privacy=EVIDENCE::UNKNOWN;return INSPECT(side(),side(true),center(),h).state==STATE::HOLD;}
constexpr bool C08() noexcept {auto z=side(true);z.key.protocol=99;if(INSPECT(side(),z,center(),safe()).state!=STATE::INVALID)return false;z=side(true);z.author=1;return INSPECT(side(),z,center(),safe()).state==STATE::INVALID;}
constexpr bool C09() noexcept {auto s=AP::sample_stack();auto a=AP::sample();auto w=IN::FIXTURE();auto r=COREAO(side(),side(true),center(),safe(),s,a,w);return r.state==STATE::HOLD&&!r.automatic_action&&!HUMAN_WORTH_SCORED;}
static_assert(C01());static_assert(C02());static_assert(C03());
static_assert(C04());static_assert(C05());static_assert(C06());
static_assert(C07());static_assert(C08());static_assert(C09());
}
