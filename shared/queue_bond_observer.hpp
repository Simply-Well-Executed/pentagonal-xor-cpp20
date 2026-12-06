/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_QUEUE_BOND_OBSERVER_HPP
#define SWE_QUEUE_BOND_OBSERVER_HPP
#include "queue_custody.hpp"
#include "loiag_custody.hpp"
namespace swe::queue_bond_observer {
namespace Q=swe::queue_custody;
namespace A=swe::atomic_bond_custody;
namespace L=swe::loiag_custody;
namespace O=swe::optimization_custody;
struct RECEIPT { Q::U64 ticket{},workload{}; A::FINGERPRINT fingerprint{}; bool admitted{}; bool exact_admission{}; };
// Pure inspection, never invokes a workload or consumes a scheduler token.
template<unsigned N> constexpr RECEIPT INSPECT(const Q::QUEUE<N>& q,Q::U64 ticket,Q::U64 workload,const A::FINGERPRINT& f) noexcept {
    RECEIPT r{ticket,workload,f,q.ADMITTED(ticket,workload),false};
    if(!r.admitted)return r;
    for(unsigned i=q.SIZE();i>0;--i){const auto& e=*q.AT(i-1);
        if(e.ticket==ticket){r.exact_admission=A::EXACT(e.fingerprint,f);break;}}
    return r;
}
template<unsigned N> constexpr O::STATE LOIAG(const Q::QUEUE<N>& q,Q::U64 ticket,const L::WITNESS& w) noexcept {
    const auto r=INSPECT(q,ticket,w.key.candidate,w.fingerprint);
    if(!r.admitted)return O::STATE::HOLD;
    if(!r.exact_admission)return O::STATE::FAIL;
    return L::INSPECT(w);
}
constexpr bool VERIFY() noexcept {
    Q::QUEUE<4> q;
    auto w=L::FIXTURE();
    if(LOIAG(q,1,w)!=O::STATE::HOLD)return false;
    constexpr swe::alonz::Witness jig{swe::alonz::JigEvidence::IndependentlyVerified,true};
    Q::EVENT enter{w.fingerprint,1,1,w.key.candidate,Q::PHASE::WAITING,true};
    enter.fingerprint.identity.sequence=1;
    Q::EVENT admit{w.fingerprint,1,2,w.key.candidate,Q::PHASE::ADMITTED,true};
    if(q.SUBMIT(enter,Q::ENCODE(enter),jig)!=Q::RESULT::ACCEPTED)return false;
    if(LOIAG(q,1,w)!=O::STATE::HOLD)return false;
    if(q.SUBMIT(admit,Q::ENCODE(admit),jig)!=Q::RESULT::ACCEPTED)return false;
    return LOIAG(q,1,w)==O::STATE::PASS;
}
struct ORG final{};
struct INT final{static constexpr bool VERIFY() noexcept{return swe::queue_bond_observer::VERIFY();}};
using LOCAL=SWE::nullRPC<ORG,RECEIPT,INT>;
static_assert(LOCAL::VERIFY());
}
#endif
