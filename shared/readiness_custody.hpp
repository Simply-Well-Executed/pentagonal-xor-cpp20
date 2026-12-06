/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_READINESS_CUSTODY_HPP
#define SWE_READINESS_CUSTODY_HPP
#include "SCAFFOLD.hpp"
#include "queue_custody.hpp"
#include "THREAD_TOPOLOGY.hpp"
#include "dektana_custody.hpp"
namespace swe::readiness_custody {
namespace S=SWE::scaffold;
namespace Q=swe::queue_custody;
namespace T=SWE::THREAD_TOPOLOGY;
namespace D=swe::dektana_custody;
namespace O=swe::optimization_custody;
using U64=unsigned long long;
enum class STATE:unsigned char { HOLD, BLOCKED, CONFLICT, READY };
struct SOURCE {
    D::KEY key{};
    U64 ticket{},workload{},protocol{},receipt{};
    S::TOPIC topic{S::TOPIC::COUNT};
    U64 demonstrated{};
    unsigned route_index{T::VISTA};
    bool present{};
    bool dependency_reviewed{};
};
struct WITNESS {
    SOURCE source{};
    U64 required{},missing{};
    T::VECTOR forward{},reverse{};
    STATE readiness{STATE::HOLD};
    O::STATE optimization{O::STATE::HOLD};
    bool fifo_head{};
    bool queued{};
};
template<unsigned N> constexpr WITNESS INSPECT(const SOURCE& s,const Q::QUEUE<N>& q,const D::CYCLE& cycle) noexcept {
    WITNESS w{};w.source=s;
    w.optimization=D::INSPECT(cycle).state;
    if(!s.present||!D::VALID(s.key)||!s.ticket||!s.workload||!s.protocol||!s.receipt||
       !S::BIT(s.topic)||s.demonstrated>>S::COUNT||s.route_index>=T::VISTA)return w;
    w.required=S::CLOSURE(s.topic);w.missing=w.required&~s.demonstrated;
    w.forward=T::THEADER::route(s.route_index);
    w.reverse=T::DESCHEDULER::route(T::VISTA-1-s.route_index);
    for(unsigned i=0;i<q.WAITING().size;++i)if(q.WAITING().waiting[i].id==s.ticket){w.queued=true;w.fifo_head=i==0;break;}
    if(!D::MATCH(s.key,cycle.key)||s.workload!=s.key.candidate||s.protocol!=s.key.scope||
       !T::same(w.forward,w.reverse)){w.readiness=STATE::CONFLICT;return w;}
    // Readiness is a dependency predicate, not arrival order or FOLD status.
    if(!s.dependency_reviewed)return w;
    w.readiness=w.missing?STATE::BLOCKED:STATE::READY;
    return w;
}
enum class ADMISSION:unsigned char { HOLD, BLOCKED, CONFLICT, READY_BEHIND_HEAD, ELIGIBLE };
constexpr ADMISSION GATE(const WITNESS& w) noexcept {
    if(w.readiness==STATE::CONFLICT)return ADMISSION::CONFLICT;
    if(w.readiness==STATE::BLOCKED)return ADMISSION::BLOCKED;
    if(w.readiness!=STATE::READY||!w.queued)return ADMISSION::HOLD;
    return w.fifo_head?ADMISSION::ELIGIBLE:ADMISSION::READY_BEHIND_HEAD;
}
// Separate policy for an optimization-qualified workload. No execution implied.
constexpr ADMISSION QUALIFIED_GATE(const WITNESS& w) noexcept {
    const auto g=GATE(w);
    if(g!=ADMISSION::ELIGIBLE)return g;
    if(w.optimization==O::STATE::FAIL)return ADMISSION::CONFLICT;
    return w.optimization==O::STATE::PASS?g:ADMISSION::HOLD;
}
// Reinspect current queue immediately before submit. Caller serializes access.
// Ordinary admission does not require completed optimization review.
template<unsigned N> constexpr Q::RESULT ADMIT(Q::QUEUE<N>& q,const SOURCE& s,const D::CYCLE& cycle,
 const Q::EVENT& e,const Q::ENVELOPE& shell,swe::alonz::Witness jig,bool require_optimization) noexcept {
    const auto w=INSPECT(s,q,cycle);
    const auto g=require_optimization?QUALIFIED_GATE(w):GATE(w);
    if(g==ADMISSION::CONFLICT)return Q::RESULT::CONFLICT;
    if(g!=ADMISSION::ELIGIBLE)return Q::RESULT::HOLD;
    if(e.phase!=Q::PHASE::ADMITTED||e.ticket!=s.ticket||e.workload!=s.workload||
       e.fingerprint.continuity.protocol!=s.protocol)return Q::RESULT::CONFLICT;
    return q.SUBMIT(e,shell,jig);
}
constexpr bool VERIFY() noexcept {
    constexpr D::KEY k{1,2,9,4,true};
    auto cycle=D::BEGIN(k);
    Q::QUEUE<8> q;
    constexpr swe::alonz::Witness jig{swe::alonz::JigEvidence::IndependentlyVerified,true};
    auto a=Q::FIXTURE(1,1,Q::PHASE::WAITING),b=Q::FIXTURE(2,2,Q::PHASE::WAITING);
    if(q.SUBMIT(a,Q::ENCODE(a),jig)!=Q::RESULT::ACCEPTED||q.SUBMIT(b,Q::ENCODE(b),jig)!=Q::RESULT::ACCEPTED)return false;
    SOURCE first{k,1,9,4,11,S::TOPIC::BASICS,0,0,true,true};
    SOURCE second{k,2,9,4,12,S::TOPIC::PURPOSE,0,728,true,true};
    auto w=INSPECT(first,q,cycle);
    if(w.readiness!=STATE::BLOCKED||!w.fifo_head||w.missing!=S::BIT(S::TOPIC::PURPOSE))return false;
    if(GATE(INSPECT(second,q,cycle))!=ADMISSION::READY_BEHIND_HEAD)return false;
    auto e=Q::FIXTURE(1,3,Q::PHASE::ADMITTED);
    if(ADMIT(q,first,cycle,e,Q::ENCODE(e),jig,false)!=Q::RESULT::HOLD||q.SIZE()!=2)return false;
    first.demonstrated=S::BIT(S::TOPIC::PURPOSE);
    w=INSPECT(first,q,cycle);
    if(GATE(w)!=ADMISSION::ELIGIBLE||QUALIFIED_GATE(w)!=ADMISSION::HOLD)return false;
    auto stale=first;stale.key.discovery=99;
    if(GATE(INSPECT(stale,q,cycle))!=ADMISSION::CONFLICT)return false;
    if(ADMIT(q,first,cycle,e,Q::ENCODE(e),jig,false)!=Q::RESULT::ACCEPTED)return false;
    if(GATE(INSPECT(second,q,cycle))!=ADMISSION::ELIGIBLE)return false;
    for(unsigned i=0;i<D::COUNT;++i)cycle.receipts[i]={k,static_cast<D::DOMAIN>(i),true,true,
      {O::STATE::PASS,O::STATE::PASS},{D::C::OUTCOME::SUCCESS,D::C::OUTCOME::SUCCESS,true}};
    return QUALIFIED_GATE(INSPECT(second,q,cycle))==ADMISSION::ELIGIBLE;
}
struct ORG final{};
struct INT final{static constexpr bool VERIFY() noexcept{return swe::readiness_custody::VERIFY();}};
using LOCAL=SWE::nullRPC<ORG,WITNESS,INT>;
static_assert(LOCAL::VERIFY());
}
#endif
