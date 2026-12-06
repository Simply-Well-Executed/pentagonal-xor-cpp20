/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "LEGAL_COREAO.hpp"
namespace SWE::HARMONOUS {
namespace LC=::SWE::LEGAL_COREAO;
using U64=LC::U64;
enum class POLE:unsigned char {YIN,YANG,INVALID};
constexpr POLE MIRROR(POLE p) noexcept {
 return p==POLE::YIN?POLE::YANG:p==POLE::YANG?POLE::YIN:POLE::INVALID;
}
enum class SKILL:unsigned char {COREAO,UZUMAKI};
enum class PHASE:unsigned char {UNINITIALIZED,CORE,REVIEW,INVALID};
struct CONDITION {bool conflicting_evidence,disputed_interpretation,unresolved_assumption,competing_authority;};
constexpr SKILL SELECT(CONDITION x) noexcept {
 return x.conflicting_evidence||x.disputed_interpretation||x.unresolved_assumption||x.competing_authority?SKILL::UZUMAKI:SKILL::COREAO;
}
struct SESSION {LC::KEY key;PHASE phase;U64 fold_receipt,activation_receipt,last_review;};
constexpr SESSION FOLD(SESSION s,LC::KEY k,U64 receipt) noexcept {
 if(s.phase!=PHASE::UNINITIALIZED||s.fold_receipt||s.activation_receipt||s.last_review||!LC::VALID(k)||!receipt)return s;
 return {k,PHASE::CORE,receipt,0,0};
}
constexpr SESSION ACTIVATE(SESSION s,LC::KEY k,CONDITION x,U64 receipt) noexcept {
 if(s.phase!=PHASE::CORE||!LC::MATCH(s.key,k)||!s.fold_receipt||s.activation_receipt||!receipt||receipt==s.fold_receipt||receipt==s.last_review||SELECT(x)!=SKILL::UZUMAKI)return s;
 s.phase=PHASE::REVIEW;s.activation_receipt=receipt;return s;
}
struct SAFEGUARD {LC::KEY key;LC::AIRGAP air;};
struct RESULT {SESSION session;LC::REPORT report;bool accepted;};
constexpr RESULT REVIEW(SESSION s,const LC::SIDE& y,const LC::SIDE& z,LC::CORE c,SAFEGUARD h) noexcept {
 if((s.phase!=PHASE::CORE&&s.phase!=PHASE::REVIEW)||!s.fold_receipt||
 !LC::MATCH(s.key,y.key)||!LC::MATCH(s.key,z.key)||!LC::MATCH(s.key,c.key)||!LC::MATCH(s.key,h.key)||
 !c.receipt||c.receipt==s.fold_receipt||c.receipt==s.activation_receipt||c.receipt==s.last_review)return {s,{},false};
 auto r=LC::INSPECT(y,z,c,h.air);
 if(r.state==LC::STATE::INVALID)return {s,r,false};
 s.phase=PHASE::CORE;s.activation_receipt=0;s.last_review=c.receipt;
 return {s,r,true};
}
// Nine symbolic review functions, not nine mandatory folds or a biological cycle.
enum class AXIS:unsigned char {YIN,YANG,FOLD,CORE,AIRGAP,DEKTANA,INTEGRITY,JUSTICE,UZUMAKI};
inline constexpr AXIS INVENTORY[]={AXIS::YIN,AXIS::YANG,AXIS::FOLD,AXIS::CORE,AXIS::AIRGAP,AXIS::DEKTANA,AXIS::INTEGRITY,AXIS::JUSTICE,AXIS::UZUMAKI};
inline constexpr bool GENDER_LOCKED_POLES=false,INHERENT_EVIL=false,LABEL_EQUALS_EVIDENCE=false,ASSUMED_CONSENT=false,HUMAN_WORTH_RANKING=false,AUTOMATIC_JUDGMENT=false,NATIVE_QUALIFIED=false;
constexpr SESSION fixture() noexcept {return FOLD({},LC::key(),90);}
constexpr SAFEGUARD safe() noexcept {return {LC::key(),LC::safe()};}
constexpr bool H01() noexcept {return MIRROR(MIRROR(POLE::YIN))==POLE::YIN&&MIRROR(POLE::INVALID)==POLE::INVALID;}
constexpr bool H02() noexcept {return fixture().phase==PHASE::CORE&&FOLD(fixture(),LC::key(),91).fold_receipt==90;}
constexpr bool H03() noexcept {for(unsigned i=0;i<16;++i)if(SELECT({bool(i&1),bool(i&2),bool(i&4),bool(i&8)})!=(i?SKILL::UZUMAKI:SKILL::COREAO))return false;return true;}
constexpr bool H04() noexcept {return ACTIVATE(fixture(),LC::key(),{},91).phase==PHASE::CORE;}
constexpr bool H05() noexcept {auto s=ACTIVATE(fixture(),LC::key(),{true,false,false,false},91);auto r=REVIEW(s,LC::side(),LC::side(true),LC::center(),safe());return r.accepted&&r.session.phase==PHASE::CORE&&!r.session.activation_receipt&&r.session.fold_receipt==90;}
constexpr bool H06() noexcept {auto h=safe();h.key.protocol++;return !REVIEW(fixture(),LC::side(),LC::side(true),LC::center(),h).accepted;}
constexpr bool H07() noexcept {auto h=safe();h.air.consent=LC::EVIDENCE::NO;auto r=REVIEW(fixture(),LC::side(),LC::side(true),LC::center(),h);return r.accepted&&r.report.state==LC::STATE::BLOCKED&&!r.report.automatic_action;}
constexpr bool H08() noexcept {auto z=LC::side(true);z.item[0]={LC::EVIDENCE::NO,200};auto r=REVIEW(fixture(),LC::side(),z,LC::center(),safe());return r.accepted&&r.report.disagreement_mask==1&&r.report.state==LC::STATE::CONTESTED;}
constexpr bool H09() noexcept {auto r=REVIEW(fixture(),LC::side(),LC::side(true),LC::center(),safe());return !REVIEW(r.session,LC::side(),LC::side(true),LC::center(),safe()).accepted&&!AUTOMATIC_JUDGMENT&&!HUMAN_WORTH_RANKING;}
static_assert(H01());static_assert(H02());static_assert(H03());
static_assert(H04());static_assert(H05());static_assert(H06());
static_assert(H07());static_assert(H08());static_assert(H09());
}
