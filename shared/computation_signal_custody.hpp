/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_COMPUTATION_SIGNAL_CUSTODY_HPP
#define SWE_COMPUTATION_SIGNAL_CUSTODY_HPP
#include "SIGNAL.hpp"
#include "readiness_custody.hpp"
#include "integrity_entropy.hpp"
namespace swe::computation_signal_custody {
namespace R=swe::readiness_custody;
namespace J=SWE::JSTAR::SIGNAL;
namespace Q=swe::queue_custody;
enum class PREVIEW:unsigned char { UNKNOWN, BLOCKED, CONFLICT, READY };
enum class INDICATION:unsigned char { HOLD, BLOCKED, CONFLICT, WAITING, ELIGIBLE };
struct WITNESS {
    R::WITNESS source{};
    J::EVIDENCE evidence{};
    J::STATE evidence_state{J::STATE::HOLD};
    PREVIEW preview{};
    INDICATION indication{};
    bool qualification_required{};
};
constexpr PREVIEW PREVIEW_OF(R::STATE s) noexcept {
    switch(s) {
        case R::STATE::BLOCKED:return PREVIEW::BLOCKED;
        case R::STATE::CONFLICT:return PREVIEW::CONFLICT;
        case R::STATE::READY:return PREVIEW::READY;
        default:return PREVIEW::UNKNOWN;
    }
}
// Pure software presentation, never an execution grant or physical control.
constexpr INDICATION INDICATE(R::ADMISSION a,J::STATE e) noexcept {
    if(a==R::ADMISSION::CONFLICT||e==J::STATE::CONFLICT)return INDICATION::CONFLICT;
    if(a==R::ADMISSION::BLOCKED)return INDICATION::BLOCKED;
    if(e!=J::STATE::REVIEWABLE)return INDICATION::HOLD;
    switch(a) {
        case R::ADMISSION::READY_BEHIND_HEAD:return INDICATION::WAITING;
        case R::ADMISSION::ELIGIBLE:return INDICATION::ELIGIBLE;
        default:return INDICATION::HOLD;
    }
}
template<unsigned N> constexpr WITNESS OBSERVE(const R::SOURCE& s,const Q::QUEUE<N>& q,
 const R::D::CYCLE& cycle,J::EVIDENCE e,bool require_optimization) noexcept {
    WITNESS w{};w.source=R::INSPECT(s,q,cycle);w.evidence=e;
    w.qualification_required=require_optimization;
    w.preview=PREVIEW_OF(w.source.readiness);
    w.evidence_state=J::COREAO(e);
    if(e.source_id!=s.receipt||e.protocol_id!=s.protocol)w.evidence_state=J::STATE::HOLD;
    w.indication=INDICATE(require_optimization?R::QUALIFIED_GATE(w.source):R::GATE(w.source),w.evidence_state);
    return w;
}
static_assert(INDICATE(R::ADMISSION::HOLD,J::STATE::UNKNOWN)==INDICATION::HOLD);
static_assert(INDICATE(R::ADMISSION::HOLD,J::STATE::INVALID)==INDICATION::HOLD);
static_assert(INDICATE(R::ADMISSION::HOLD,J::STATE::HOLD)==INDICATION::HOLD);
static_assert(INDICATE(R::ADMISSION::HOLD,J::STATE::CONFLICT)==INDICATION::CONFLICT);
static_assert(INDICATE(R::ADMISSION::HOLD,J::STATE::REVIEWABLE)==INDICATION::HOLD);
static_assert(INDICATE(R::ADMISSION::BLOCKED,J::STATE::UNKNOWN)==INDICATION::BLOCKED);
static_assert(INDICATE(R::ADMISSION::BLOCKED,J::STATE::INVALID)==INDICATION::BLOCKED);
static_assert(INDICATE(R::ADMISSION::BLOCKED,J::STATE::HOLD)==INDICATION::BLOCKED);
static_assert(INDICATE(R::ADMISSION::BLOCKED,J::STATE::CONFLICT)==INDICATION::CONFLICT);
static_assert(INDICATE(R::ADMISSION::BLOCKED,J::STATE::REVIEWABLE)==INDICATION::BLOCKED);
static_assert(INDICATE(R::ADMISSION::CONFLICT,J::STATE::UNKNOWN)==INDICATION::CONFLICT);
static_assert(INDICATE(R::ADMISSION::CONFLICT,J::STATE::INVALID)==INDICATION::CONFLICT);
static_assert(INDICATE(R::ADMISSION::CONFLICT,J::STATE::HOLD)==INDICATION::CONFLICT);
static_assert(INDICATE(R::ADMISSION::CONFLICT,J::STATE::CONFLICT)==INDICATION::CONFLICT);
static_assert(INDICATE(R::ADMISSION::CONFLICT,J::STATE::REVIEWABLE)==INDICATION::CONFLICT);
static_assert(INDICATE(R::ADMISSION::READY_BEHIND_HEAD,J::STATE::UNKNOWN)==INDICATION::HOLD);
static_assert(INDICATE(R::ADMISSION::READY_BEHIND_HEAD,J::STATE::INVALID)==INDICATION::HOLD);
static_assert(INDICATE(R::ADMISSION::READY_BEHIND_HEAD,J::STATE::HOLD)==INDICATION::HOLD);
static_assert(INDICATE(R::ADMISSION::READY_BEHIND_HEAD,J::STATE::CONFLICT)==INDICATION::CONFLICT);
static_assert(INDICATE(R::ADMISSION::READY_BEHIND_HEAD,J::STATE::REVIEWABLE)==INDICATION::WAITING);
static_assert(INDICATE(R::ADMISSION::ELIGIBLE,J::STATE::UNKNOWN)==INDICATION::HOLD);
static_assert(INDICATE(R::ADMISSION::ELIGIBLE,J::STATE::INVALID)==INDICATION::HOLD);
static_assert(INDICATE(R::ADMISSION::ELIGIBLE,J::STATE::HOLD)==INDICATION::HOLD);
static_assert(INDICATE(R::ADMISSION::ELIGIBLE,J::STATE::CONFLICT)==INDICATION::CONFLICT);
static_assert(INDICATE(R::ADMISSION::ELIGIBLE,J::STATE::REVIEWABLE)==INDICATION::ELIGIBLE);
static_assert(INDICATE(static_cast<R::ADMISSION>(255),J::STATE::REVIEWABLE)==INDICATION::HOLD);
static_assert(INDICATE(R::ADMISSION::ELIGIBLE,static_cast<J::STATE>(255))==INDICATION::HOLD);
constexpr bool VERIFY() noexcept {
    Q::QUEUE<4> q;
    constexpr R::D::KEY k{1,2,9,4,true};
    auto cycle=R::D::BEGIN(k);
    constexpr swe::alonz::Witness jig{swe::alonz::JigEvidence::IndependentlyVerified,true};
    auto a=Q::FIXTURE(1,1,Q::PHASE::WAITING);
    if(q.SUBMIT(a,Q::ENCODE(a),jig)!=Q::RESULT::ACCEPTED)return false;
    R::SOURCE s{k,1,9,4,11,R::S::TOPIC::PURPOSE,0,0,true,true};
    J::EVIDENCE e{11,4,true,true,true,true,true,true,false};
    auto w=OBSERVE(s,q,cycle,e,false);
    if(w.preview!=PREVIEW::READY||w.indication!=INDICATION::ELIGIBLE)return false;
    if(OBSERVE(s,q,cycle,e,true).indication!=INDICATION::HOLD)return false;
    e.source_id=12;
    return OBSERVE(s,q,cycle,e,false).indication==INDICATION::HOLD && q.SIZE()==1;
}
// Explicit composition of supplied SCAFFOLD review and DEKTANA evidence.
// This observer neither dispatches work nor authenticates supplied receipts.
struct COMPOSITION {
    WITNESS signal{};
    R::S::SCAFFOLD scaffold{};
    R::D::SUMMARY dektana{};
    R::D::C::WITNESS conformance{};
    bool scope_matched{};
};
template<unsigned N> constexpr COMPOSITION IMP(const R::SOURCE& s,const Q::QUEUE<N>& q,
 const R::D::CYCLE& cycle,const R::S::MODULE& module,J::EVIDENCE e,
 bool require_optimization,R::D::C::OUTCOME expected,bool protocol_matched) noexcept {
    COMPOSITION c{};
    c.signal=OBSERVE(s,q,cycle,e,require_optimization);
    c.scaffold=R::S::REVIEW(module,s.demonstrated);
    c.dektana=R::D::INSPECT(cycle);
    c.scope_matched=module.topic==s.topic&&module.claim_id==s.receipt&&
        module.revision_id==s.key.candidate&&module.protocol_id==s.protocol&&
        R::D::MATCH(s.key,cycle.key);
    using A=R::D::C::OUTCOME;
    c.conformance={expected,A::UNOBSERVED,protocol_matched&&c.scope_matched};
    if(!c.scope_matched){c.signal.indication=INDICATION::HOLD;return c;}
    if(c.scaffold.status==R::S::STATUS::CONFLICT)c.signal.indication=INDICATION::CONFLICT;
    else if(c.signal.indication!=INDICATION::CONFLICT&&
        c.scaffold.status!=R::S::STATUS::INDEPENDENT_PRACTICE&&
        c.signal.indication!=INDICATION::BLOCKED)c.signal.indication=INDICATION::HOLD;
    if(c.signal.indication==INDICATION::CONFLICT||c.signal.indication==INDICATION::BLOCKED)
        c.conformance.observed=A::FAULT;
    else if(c.signal.indication==INDICATION::ELIGIBLE)c.conformance.observed=A::SUCCESS;
    return c;
}
constexpr bool IMP_FIXTURE() noexcept {
    Q::QUEUE<2> q;
    constexpr R::D::KEY k{1,2,9,4,true};
    auto cycle=R::D::BEGIN(k);
    R::SOURCE s{k,1,9,4,11,R::S::TOPIC::PURPOSE,0,0,true,true};
    R::S::MODULE m{};
    J::EVIDENCE e{11,4,true,true,true,true,true,true,false};
    auto c=IMP(s,q,cycle,m,e,true,R::D::C::OUTCOME::SUCCESS,true);
    return !c.scope_matched&&c.signal.indication==INDICATION::HOLD&&
        R::D::C::INSPECT(c.conformance)==R::D::C::STATE::HOLD&&q.SIZE()==0;
}
static_assert(IMP_FIXTURE());
// Scope-bound silver thread; does not upgrade the indication.
constexpr auto INTEGRITY(const COMPOSITION& c,const swe::integrity::WITNESS& w) noexcept {
    auto evidence=w;
    evidence.scope_verified=evidence.scope_verified&&c.scope_matched&&
        swe::dektana_custody::MATCH(c.signal.source.source.key,w.observation_key)&&
        c.signal.source.source.receipt==w.receipt&&
        c.conformance.expected==w.conformance.expected&&c.conformance.observed==w.conformance.observed&&
        c.conformance.protocol_matched==w.conformance.protocol_matched;
    return swe::integrity_entropy::OBSERVE(evidence);
}
struct ORG final {};
struct INT final {static constexpr bool VERIFY() noexcept{return swe::computation_signal_custody::VERIFY()&&IMP_FIXTURE();}};
using LOCAL=SWE::nullRPC<ORG,WITNESS,INT>;
static_assert(LOCAL::VERIFY());
}
#endif
