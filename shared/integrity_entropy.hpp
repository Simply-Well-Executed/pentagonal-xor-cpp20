/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_INTEGRITY_ENTROPY_HPP
#define SWE_INTEGRITY_ENTROPY_HPP
#include "INTEGRITY.hpp"
namespace swe::integrity_entropy {
namespace I=swe::integrity;
// Project-local observation, not Shannon or thermodynamic entropy.
struct REPORT {
    I::REPORT integrity{};
    unsigned reviewed{},passed{},failed{},held{},conflicted{};
};
constexpr unsigned COUNT(unsigned mask) noexcept {
    unsigned n=0;while(mask){n+=mask&1u;mask>>=1;}return n;
}
constexpr REPORT OBSERVE(const I::WITNESS& w) noexcept {
    const auto r=I::INSPECT(w);
    return {r,r.review.reviewed_count,COUNT(r.review.pass_mask),COUNT(r.review.fail_mask),
        COUNT(r.review.hold_mask),COUNT(r.review.conflict_mask)};
}
constexpr bool VERIFY() noexcept {
    auto w=I::FIXTURE();
    const auto a=OBSERVE(w);
    if(a.integrity.state!=I::STATE::INTACT||a.passed!=10)return false;
    w.discovery.receipts[0].key.scope=9;
    const auto b=OBSERVE(w);
    return b.integrity.state==I::STATE::HOLD&&b.conflicted==1&&b.held==1&&b.passed==9;
}
struct ORG final{};
struct INT final{static constexpr bool VERIFY() noexcept{return swe::integrity_entropy::VERIFY();}};
using LOCAL=SWE::nullRPC<ORG,REPORT,INT>;
static_assert(LOCAL::VERIFY());
}
#endif
