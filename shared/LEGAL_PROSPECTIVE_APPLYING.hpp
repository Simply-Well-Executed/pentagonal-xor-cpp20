/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "LEGAL_PROSPECTIVE.hpp"
namespace SWE::LEGAL_PROSPECTIVE::APPLYING {
inline constexpr unsigned DIMENSIONS=5;
static_assert(EQ::ordinary(DIMENSIONS));
// Optional author-selected mnemonic display only; no anatomical or legal inference.
inline constexpr const char* MNEMONIC[5]={"NIGHTMARES","SAFE","DICK","VAGINA","PUSSY"};
inline constexpr const char* CANONICAL[5]={"OBSERVATION","INTERPRETATION","FOLD","DEFENDING","APPLYING"};
constexpr const char* LABEL(unsigned d,bool opt_in=false) noexcept {
 return d>=1&&d<=5?(opt_in?MNEMONIC[d-1]:CANONICAL[d-1]):nullptr;
}
enum class STATE:unsigned char {INVALID,HOLD,REVIEW_READY};
struct OBJECTIVE {U64 identity,issue,remedy,jurisdiction,procedural_route;};
struct APPLICATION {
 OBJECTIVE objective;COORDINATE precedent;
 U64 facts_receipt,authority_receipt,applicability_receipt,procedure_receipt,review_receipt;
 bool standing_qualified,authority_controlling,facts_supported,remedy_available,procedure_qualified;
};
struct WITNESS {STATE state;unsigned missing_mask;bool automatic_judgment;};
constexpr WITNESS INSPECT(const STACK& corpus,APPLICATION x) noexcept {
 if(!VALID(x.precedent)||!x.objective.identity||!x.objective.issue||!x.objective.remedy||!x.objective.jurisdiction||!x.objective.procedural_route)return {};
 if(::SWE::LEGAL_PROSPECTIVE::INSPECT(corpus).state==::SWE::LEGAL_PROSPECTIVE::STATE::INVALID)return {};
 const auto p=AT(corpus,x.precedent);
 unsigned missing=0;
 if(!QUALIFIED(*p))missing|=1u;
 if(!x.facts_receipt||!x.facts_supported)missing|=2u;
 if(!x.authority_receipt||!x.authority_controlling||x.authority_receipt!=p->applicable_authority)missing|=4u;
 if(!x.applicability_receipt||x.objective.issue!=p->question)missing|=8u;
 if(!x.standing_qualified)missing|=16u;
 if(!x.remedy_available)missing|=32u;
 if(!x.procedure_receipt||!x.procedure_qualified)missing|=64u;
 if(!x.review_receipt||x.review_receipt==p->provenance_receipt||x.review_receipt==p->review_receipt||
 x.review_receipt==x.facts_receipt||x.review_receipt==x.authority_receipt||
 x.review_receipt==x.applicability_receipt||x.review_receipt==x.procedure_receipt)missing|=128u;
 return {missing?STATE::HOLD:STATE::REVIEW_READY,missing,false};
}
inline constexpr bool STUDY_EQUALS_PRACTICE=false,APPLICANT_EQUALS_AGENCY=false,LEGAL_ARGUMENT_EQUALS_JUDGMENT=false,AUTOMATIC_ADJUDICATION=false,NATIVE_QUALIFIED=false;
constexpr STACK sample_stack() noexcept {STACK s{};s.volumes[0].planes[0]={2,3,4,5,6,true};return s;}
constexpr APPLICATION sample() noexcept {return {{1,2,7,8,9},{0,0},10,4,11,12,13,true,true,true,true,true};}
constexpr bool V01() noexcept {return DIMENSIONS==5&&::SWE::LEGAL_PROSPECTIVE::DIMENSIONS==4&&EQ::ordinary(DIMENSIONS);}
constexpr bool V02() noexcept {auto s=sample_stack();auto w=INSPECT(s,sample());return w.state==STATE::REVIEW_READY&&!w.missing_mask&&!w.automatic_judgment;}
constexpr bool V03() noexcept {STACK s{};auto w=INSPECT(s,sample());return w.state==STATE::HOLD&&(w.missing_mask&1);}
constexpr bool V04() noexcept {auto s=sample_stack();auto a=sample();a.authority_receipt=99;return INSPECT(s,a).missing_mask==4;}
constexpr bool V05() noexcept {auto s=sample_stack();auto a=sample();a.objective.issue=99;return INSPECT(s,a).missing_mask==8;}
constexpr bool V06() noexcept {auto s=sample_stack();auto a=sample();a.review_receipt=a.facts_receipt;return INSPECT(s,a).missing_mask==128;}
constexpr bool V07() noexcept {auto s=sample_stack();auto a=sample();a.standing_qualified=false;a.remedy_available=false;a.procedure_qualified=false;return INSPECT(s,a).missing_mask==112;}
constexpr bool V08() noexcept {auto s=sample_stack();auto a=sample();a.precedent={9,0};return INSPECT(s,a).state==STATE::INVALID;}
constexpr bool V09() noexcept {return LABEL(1,true)[0]=='N'&&LABEL(2,true)[0]=='S'&&LABEL(3,true)[0]=='D'&&LABEL(4,true)[0]=='V'&&LABEL(5,true)[0]=='P'&&LABEL(5)[0]=='A'&&!LABEL(0)&&!LABEL(6)&&!AUTOMATIC_ADJUDICATION;}
static_assert(V01());static_assert(V02());static_assert(V03());
static_assert(V04());static_assert(V05());static_assert(V06());
static_assert(V07());static_assert(V08());static_assert(V09());
}
