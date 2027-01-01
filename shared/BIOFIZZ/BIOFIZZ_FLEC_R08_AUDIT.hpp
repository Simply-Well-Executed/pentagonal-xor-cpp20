/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R07_AUDIT.hpp"
// R08 independent review sidecar. Caller identities/digests are claims, never authentication.
namespace GLONASS::BIOFIZZ::FLEC_R08::AUDIT {
namespace A=FLEC_R07::AUDIT;namespace N=FLEC_R07::NATIVE;using N::U;using N::DIGEST;
inline constexpr bool RELEASE_HOLD=true,LOT42_AUTHORIZED=false;
inline constexpr unsigned R06_DENOMINATOR=25,R07_DENOMINATOR=5,R08_DENOMINATOR=5;
struct REVIEW {
 U module{},revision{},producer{},reviewer{},receipt{};
 DIGEST manifest{},artifact{};
 bool observed{},agrees{};
};
enum :unsigned {ABSENT=1,IDENTITY_CONFLICT=2,DEPENDENT_REVIEWER=4,ARTIFACT_CONFLICT=8,DISAGREEMENT=16};
struct WITNESS {unsigned flags{};bool candidate{};};
constexpr bool compare(const REVIEW& producer,const REVIEW& independent,WITNESS& out) noexcept {
 if(!producer.module||!producer.revision||!producer.producer||!producer.receipt||
 !N::present(producer.manifest)||!N::present(producer.artifact))return false;
 unsigned flags=0;
 if(!producer.observed||!independent.observed||!independent.receipt||!independent.reviewer||
 !N::present(independent.manifest)||!N::present(independent.artifact))flags|=ABSENT;
 if(independent.observed){
  if(producer.module!=independent.module||producer.revision!=independent.revision||
   producer.producer!=independent.producer||!N::same(producer.manifest,independent.manifest))flags|=IDENTITY_CONFLICT;
  if(independent.reviewer==producer.producer||independent.receipt==producer.receipt)flags|=DEPENDENT_REVIEWER;
  if(!N::same(producer.artifact,independent.artifact))flags|=ARTIFACT_CONFLICT;
  if(!producer.agrees||!independent.agrees)flags|=DISAGREEMENT;
 }
 out={flags,flags==0};return true;
}
struct CHARTER {unsigned r06_accepted{},r07_accepted{},r08_accepted{};bool stop_ci02_001{true},wp09_independent{true},lot41_qualified{},lot42_authorized{},lot43_advanced{},lot44_approved{},hold{true};};
// No local synthetic or complete ledger can modify upstream release decisions.
constexpr bool frozen(const CHARTER& c) noexcept {
 return !c.r06_accepted&&!c.r07_accepted&&!c.r08_accepted&&c.stop_ci02_001&&c.wp09_independent&&
 !c.lot41_qualified&&!c.lot42_authorized&&!c.lot43_advanced&&!c.lot44_approved&&c.hold;
}
constexpr bool fixture() noexcept {
 DIGEST h{};h.byte[0]=1;
 REVIEW p{1,1,10,10,1,h,h,true,true},r{1,1,10,20,2,h,h,true,true};WITNESS w{};
 if(!compare(p,r,w)||!w.candidate||!frozen(CHARTER{}))return false;
 r.reviewer=10;if(!compare(p,r,w)||w.candidate||w.flags!=DEPENDENT_REVIEWER)return false;
 r.reviewer=20;r.artifact.byte[1]=1;
 return compare(p,r,w)&&!w.candidate&&w.flags==ARTIFACT_CONFLICT;
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::FLEC_R08::AUDIT
