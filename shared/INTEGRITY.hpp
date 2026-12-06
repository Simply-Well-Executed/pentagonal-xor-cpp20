/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_INTEGRITY_HPP
#define SWE_INTEGRITY_HPP
#include "dektana_custody.hpp"
namespace swe::integrity {
namespace D=swe::dektana_custody;
namespace C=swe::conformance_custody;
namespace O=swe::optimization_custody;
enum class STATE:unsigned char { HOLD, BREACH, INTACT };
struct WITNESS {
    D::CYCLE discovery{};
    C::WITNESS conformance{};
    D::KEY observation_key{};
    D::U64 receipt{};
    bool scope_verified{};
};
struct REPORT {
    D::SUMMARY review{};
    C::STATE conformance{C::STATE::HOLD};
    STATE state{STATE::HOLD};
    bool scope_matched{};
};
constexpr STATE CLASSIFY(O::STATE d,C::STATE c,C::OUTCOME expected,bool bound) noexcept {
    if(!bound)return STATE::HOLD;
    if(d==O::STATE::FAIL||c==C::STATE::FAIL)return STATE::BREACH;
    if(d==O::STATE::PASS&&c==C::STATE::PASS&&expected==C::OUTCOME::SUCCESS)return STATE::INTACT;
    return STATE::HOLD;
}
constexpr REPORT INSPECT(const WITNESS& w) noexcept {
    REPORT r{};
    r.review=D::INSPECT(w.discovery);r.conformance=C::INSPECT(w.conformance);
    r.scope_matched=w.scope_verified&&w.receipt&&D::MATCH(w.discovery.key,w.observation_key);
    r.state=CLASSIFY(r.review.state,r.conformance,w.conformance.expected,r.scope_matched);
    return r;
}
// Optional composition for any caller-owned datum. No source mutation.
template<class T> struct THREAD {const T& source; WITNESS evidence; REPORT report;};
template<class T> constexpr THREAD<T> WEAVE(T& source,const WITNESS& w) noexcept {
    return {source,w,INSPECT(w)};
}
template<class T> constexpr void WEAVE(const T&&,const WITNESS&)=delete;
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::HOLD,C::OUTCOME::UNOBSERVED,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::HOLD,C::OUTCOME::UNOBSERVED,true)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::HOLD,C::OUTCOME::SUCCESS,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::HOLD,C::OUTCOME::SUCCESS,true)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::HOLD,C::OUTCOME::FAULT,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::HOLD,C::OUTCOME::FAULT,true)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::FAIL,C::OUTCOME::UNOBSERVED,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::FAIL,C::OUTCOME::UNOBSERVED,true)==STATE::BREACH);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::FAIL,C::OUTCOME::SUCCESS,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::FAIL,C::OUTCOME::SUCCESS,true)==STATE::BREACH);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::FAIL,C::OUTCOME::FAULT,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::FAIL,C::OUTCOME::FAULT,true)==STATE::BREACH);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::PASS,C::OUTCOME::UNOBSERVED,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::PASS,C::OUTCOME::UNOBSERVED,true)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::PASS,C::OUTCOME::SUCCESS,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::PASS,C::OUTCOME::SUCCESS,true)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::PASS,C::OUTCOME::FAULT,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::HOLD,C::STATE::PASS,C::OUTCOME::FAULT,true)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::HOLD,C::OUTCOME::UNOBSERVED,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::HOLD,C::OUTCOME::UNOBSERVED,true)==STATE::BREACH);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::HOLD,C::OUTCOME::SUCCESS,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::HOLD,C::OUTCOME::SUCCESS,true)==STATE::BREACH);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::HOLD,C::OUTCOME::FAULT,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::HOLD,C::OUTCOME::FAULT,true)==STATE::BREACH);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::FAIL,C::OUTCOME::UNOBSERVED,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::FAIL,C::OUTCOME::UNOBSERVED,true)==STATE::BREACH);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::FAIL,C::OUTCOME::SUCCESS,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::FAIL,C::OUTCOME::SUCCESS,true)==STATE::BREACH);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::FAIL,C::OUTCOME::FAULT,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::FAIL,C::OUTCOME::FAULT,true)==STATE::BREACH);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::PASS,C::OUTCOME::UNOBSERVED,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::PASS,C::OUTCOME::UNOBSERVED,true)==STATE::BREACH);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::PASS,C::OUTCOME::SUCCESS,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::PASS,C::OUTCOME::SUCCESS,true)==STATE::BREACH);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::PASS,C::OUTCOME::FAULT,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::FAIL,C::STATE::PASS,C::OUTCOME::FAULT,true)==STATE::BREACH);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::HOLD,C::OUTCOME::UNOBSERVED,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::HOLD,C::OUTCOME::UNOBSERVED,true)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::HOLD,C::OUTCOME::SUCCESS,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::HOLD,C::OUTCOME::SUCCESS,true)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::HOLD,C::OUTCOME::FAULT,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::HOLD,C::OUTCOME::FAULT,true)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::FAIL,C::OUTCOME::UNOBSERVED,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::FAIL,C::OUTCOME::UNOBSERVED,true)==STATE::BREACH);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::FAIL,C::OUTCOME::SUCCESS,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::FAIL,C::OUTCOME::SUCCESS,true)==STATE::BREACH);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::FAIL,C::OUTCOME::FAULT,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::FAIL,C::OUTCOME::FAULT,true)==STATE::BREACH);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::PASS,C::OUTCOME::UNOBSERVED,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::PASS,C::OUTCOME::UNOBSERVED,true)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::PASS,C::OUTCOME::SUCCESS,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::PASS,C::OUTCOME::SUCCESS,true)==STATE::INTACT);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::PASS,C::OUTCOME::FAULT,false)==STATE::HOLD);
static_assert(CLASSIFY(O::STATE::PASS,C::STATE::PASS,C::OUTCOME::FAULT,true)==STATE::HOLD);
constexpr WITNESS FIXTURE() noexcept {
    constexpr D::KEY k{1,2,3,4,true};
    WITNESS w{D::BEGIN(k),{C::OUTCOME::SUCCESS,C::OUTCOME::SUCCESS,true},k,5,true};
    for(unsigned i=0;i<D::COUNT;++i)w.discovery.receipts[i]={k,static_cast<D::DOMAIN>(i),true,true,{O::STATE::PASS,O::STATE::PASS},{C::OUTCOME::SUCCESS,C::OUTCOME::SUCCESS,true}};
    return w;
}
constexpr bool VERIFY() noexcept {
    if(INSPECT({}).state!=STATE::HOLD)return false;
    auto w=FIXTURE();
    if(INSPECT(w).state!=STATE::INTACT)return false;
    w.observation_key.scope=9;
    if(INSPECT(w).state!=STATE::HOLD)return false;
    w=FIXTURE();w.conformance={C::OUTCOME::FAULT,C::OUTCOME::FAULT,true};
    if(INSPECT(w).state!=STATE::HOLD)return false;
    w.discovery.receipts[0].optimization.clean=O::STATE::FAIL;
    if(INSPECT(w).state!=STATE::BREACH)return false;
    unsigned datum=9;auto t=WEAVE(datum,w);
    return &t.source==&datum&&t.report.state==STATE::BREACH;
}
struct ORG final{};
struct INT final{static constexpr bool VERIFY() noexcept{return swe::integrity::VERIFY();}};
using LOCAL=SWE::nullRPC<ORG,WITNESS,INT>;
static_assert(LOCAL::VERIFY());
}
#endif
