/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_CONFORMANCE_OBSERVER_HPP
#define SWE_CONFORMANCE_OBSERVER_HPP
#include "nullrpc.hpp"
#include "conformance_custody.hpp"
#include "symbolic_custody.hpp"
#include "optimization_custody.hpp"
#include "domain_custody.hpp"
#include "residual_custody.hpp"
namespace swe::conformance_observer {
namespace C=swe::conformance_custody;
namespace S=swe::symbolic_custody;
namespace O=swe::optimization_custody;
namespace D=swe::domain_custody;
namespace R=swe::residual_custody;
// These outcomes refer to the named custody criterion, NOT process exit.
constexpr C::OUTCOME OUTCOME(S::STATE s) noexcept {
    if(s==S::STATE::EXACT) return C::OUTCOME::SUCCESS;
    if(s==S::STATE::INVALID || s==S::STATE::CONTRADICTED) return C::OUTCOME::FAULT;
    return C::OUTCOME::UNOBSERVED;
}
constexpr C::OUTCOME OUTCOME(O::STATE s) noexcept {
    if(s==O::STATE::PASS) return C::OUTCOME::SUCCESS;
    if(s==O::STATE::FAIL) return C::OUTCOME::FAULT;
    return C::OUTCOME::UNOBSERVED;
}
constexpr C::OUTCOME OUTCOME(D::RELATION s) noexcept {
    // Criterion is matching domain decision, not permission to evaluate.
    if(s==D::RELATION::BOTH_ADMIT || s==D::RELATION::BOTH_REJECT) return C::OUTCOME::SUCCESS;
    if(s==D::RELATION::EXPANSION || s==D::RELATION::CONTRACTION) return C::OUTCOME::FAULT;
    return C::OUTCOME::UNOBSERVED;
}
constexpr C::OUTCOME OUTCOME(R::STATE s) noexcept {
    if(s==R::STATE::PASS) return C::OUTCOME::SUCCESS;
    if(s==R::STATE::FAIL || s==R::STATE::INVALID) return C::OUTCOME::FAULT;
    return C::OUTCOME::UNOBSERVED;
}
template<class Source,class Classification> struct RECORD {
    Source source;
    Classification classification;
    C::WITNESS conformance;
    constexpr C::STATE state() const noexcept { return C::INSPECT(conformance); }
};
template<class Source,class Classification>
constexpr RECORD<Source,Classification> BIND(Source source,Classification classification,
 C::OUTCOME expected,bool protocol_matched) noexcept {
    return {source,classification,{expected,OUTCOME(classification),protocol_matched}};
}
constexpr auto OBSERVE(S::WITNESS w,C::OUTCOME e,bool p) noexcept { return BIND(w,S::INSPECT(w),e,p); }
constexpr auto OBSERVE(O::WITNESS w,C::OUTCOME e,bool p) noexcept { return BIND(w,O::FOLD(w),e,p); }
constexpr auto OBSERVE(D::WITNESS w,C::OUTCOME e,bool p) noexcept { return BIND(w,D::GLINT(w),e,p); }
constexpr auto OBSERVE(R::WITNESS w,C::OUTCOME e,bool p) noexcept { return BIND(w,R::INSPECT(w),e,p); }
// Preserve the symbolic borrowed payload, route and source metadata.
template<class T> struct SYMBOLIC_RECORD {
    S::OBSERVATION<T> observation;
    RECORD<S::WITNESS,S::STATE> criterion;
};
template<class T> constexpr SYMBOLIC_RECORD<T> OBSERVE(S::OBSERVATION<T> w,C::OUTCOME e,bool p) noexcept {
    return {w,OBSERVE(w.record.evidence,e,p)};
}
static_assert(OBSERVE(S::WITNESS{},C::OUTCOME::SUCCESS,true).state()==C::STATE::HOLD);
static_assert(OBSERVE(S::WITNESS{true,true,false,false},C::OUTCOME::SUCCESS,true).state()==C::STATE::HOLD);
static_assert(OBSERVE(S::WITNESS{true,true,true,true},C::OUTCOME::SUCCESS,true).state()==C::STATE::PASS);
static_assert(OBSERVE(O::WITNESS{O::STATE::FAIL,O::STATE::PASS},C::OUTCOME::FAULT,true).state()==C::STATE::PASS);
static_assert(OBSERVE(O::WITNESS{O::STATE::FAIL,O::STATE::PASS},C::OUTCOME::FAULT,true).classification==O::STATE::FAIL);
static_assert(OBSERVE(D::WITNESS{true,false,false,true,true},C::OUTCOME::SUCCESS,true).classification==D::RELATION::BOTH_REJECT);
static_assert(OBSERVE(D::WITNESS{true,false,true,true,true},C::OUTCOME::FAULT,true).state()==C::STATE::PASS);
static_assert(OBSERVE(D::WITNESS{true,false,true,true,true},C::OUTCOME::FAULT,true).classification==D::RELATION::EXPANSION);
static_assert(OBSERVE(R::WITNESS{true,true,2,1,true,true},C::OUTCOME::FAULT,true).state()==C::STATE::PASS);
static_assert(OBSERVE(R::WITNESS{true,true,2,1,true,true},C::OUTCOME::FAULT,true).classification==R::STATE::FAIL);
static_assert(OBSERVE(R::WITNESS{true,true,0,0,true,true},C::OUTCOME::SUCCESS,false).state()==C::STATE::HOLD);
static_assert(OUTCOME(static_cast<S::STATE>(255))==C::OUTCOME::UNOBSERVED);
static_assert(OUTCOME(static_cast<O::STATE>(255))==C::OUTCOME::UNOBSERVED);
static_assert(OUTCOME(static_cast<D::RELATION>(255))==C::OUTCOME::UNOBSERVED);
static_assert(OUTCOME(static_cast<R::STATE>(255))==C::OUTCOME::UNOBSERVED);
constexpr bool BORROW_FIXTURE() noexcept {
    unsigned payload[3]{0,1,2};
    S::RECORD r{}; r.evidence={true,true,true,true};
    auto w=OBSERVE(S::OBSERVE(payload,r),C::OUTCOME::SUCCESS,true);
    return &w.observation.source==&payload && w.criterion.state()==C::STATE::PASS;
}
static_assert(BORROW_FIXTURE());
// Local interface fixture only; not native/runtime isolation qualification.
struct LOCAL_ORG final {};
struct LOCAL_INT final {
    static constexpr bool VERIFY() noexcept { return BORROW_FIXTURE() && OBSERVE(O::WITNESS{O::STATE::FAIL,O::STATE::PASS},C::OUTCOME::FAULT,true).classification==O::STATE::FAIL; }
};
using LOCAL=SWE::nullRPC<LOCAL_ORG,RECORD<S::WITNESS,S::STATE>,LOCAL_INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::conformance_observer
#endif
