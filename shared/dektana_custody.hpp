/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_DEKTANA_CUSTODY_HPP
#define SWE_DEKTANA_CUSTODY_HPP
#include "optimization_custody.hpp"
#include "conformance_observer.hpp"
#include "nullrpc.hpp"
namespace swe::dektana_custody {
namespace O=swe::optimization_custody;
namespace C=swe::conformance_custody;
using U64=unsigned long long;
enum class DOMAIN:unsigned { BOOLEAN, ARITHMETIC, CONSTANTS, MEMORY, REGISTERS, LOOPS, BRANCHES, DUPLICATION, DEPENDENCIES, CONSISTENCY };
inline constexpr unsigned COUNT=10;
struct KEY {
    U64 discovery{}, baseline{}, candidate{}, scope{};
    bool present{};
};
constexpr bool VALID(KEY k) noexcept {
    return k.present && k.discovery && k.baseline && k.candidate && k.scope;
}
constexpr bool MATCH(KEY a,KEY b) noexcept {
    return VALID(a)&&VALID(b)&&a.discovery==b.discovery&&a.baseline==b.baseline&&a.candidate==b.candidate&&a.scope==b.scope;
}
struct RECEIPT {
    KEY key{};
    DOMAIN domain{};
    bool present{};
    bool reviewed{};
    O::WITNESS optimization{};
    C::WITNESS conformance{};
};
struct CYCLE {
    KEY key{};
    RECEIPT receipts[COUNT]{};
};
struct SUMMARY {
    unsigned reviewed_mask{}, pass_mask{}, fail_mask{}, hold_mask{}, conflict_mask{};
    unsigned reviewed_count{};
    O::STATE state{O::STATE::HOLD};
};
constexpr CYCLE BEGIN(KEY key) noexcept { CYCLE c{}; c.key=key; return c; }
// New discovery only; prior cycle remains caller-owned and unchanged.
constexpr bool RESTART(const CYCLE& old,KEY next,CYCLE& out) noexcept {
    if(!VALID(old.key)||!VALID(next)||old.key.discovery==next.discovery||&old==&out) return false;
    out=BEGIN(next); return true;
}
constexpr SUMMARY INSPECT(const CYCLE& c) noexcept {
    SUMMARY s{};
    for(unsigned i=0;i<COUNT;++i) {
        const auto& r=c.receipts[i]; const unsigned bit=1u<<i;
        if(!VALID(c.key)||!r.present) {s.hold_mask|=bit;continue;}
        if(!MATCH(c.key,r.key)||static_cast<unsigned>(r.domain)!=i) {
            s.conflict_mask|=bit;s.hold_mask|=bit;continue;
        }
        if(!r.reviewed) {s.hold_mask|=bit;continue;}
        s.reviewed_mask|=bit;++s.reviewed_count;
        const auto fold=O::FOLD(r.optimization);
        const auto conformance=C::INSPECT(r.conformance);
        // Expected-negative PASS cannot turn a failed FOLD into a pass.
        if(fold==O::STATE::FAIL||conformance==C::STATE::FAIL) s.fail_mask|=bit;
        else if(fold==O::STATE::PASS&&conformance==C::STATE::PASS&&
            r.conformance.expected==C::OUTCOME::SUCCESS) s.pass_mask|=bit;
        else s.hold_mask|=bit;
    }
    if(s.fail_mask) s.state=O::STATE::FAIL;
    else if(s.pass_mask==1023u) s.state=O::STATE::PASS;
    return s;
}
constexpr bool FIXTURES() noexcept {
    constexpr KEY k{1,2,3,4,true};
    auto c=BEGIN(k);
    if(INSPECT(c).reviewed_count!=0||INSPECT(c).hold_mask!=1023u) return false;
    for(unsigned i=0;i<COUNT;++i)
        c.receipts[i]={k,static_cast<DOMAIN>(i),true,true,
            {O::STATE::PASS,O::STATE::PASS},{C::OUTCOME::SUCCESS,C::OUTCOME::SUCCESS,true}};
    if(INSPECT(c).state!=O::STATE::PASS||INSPECT(c).reviewed_count!=10) return false;
    auto altered=c; altered.receipts[0].key.discovery=9;
    if(INSPECT(altered).conflict_mask!=1||INSPECT(altered).state!=O::STATE::HOLD) return false;
    altered=c; altered.receipts[1].domain=DOMAIN::BOOLEAN;
    if(INSPECT(altered).conflict_mask!=2) return false;
    altered=c; altered.receipts[0].optimization.clean=O::STATE::FAIL;
    altered.receipts[0].conformance={C::OUTCOME::FAULT,C::OUTCOME::FAULT,true};
    if(INSPECT(altered).state!=O::STATE::FAIL) return false;
    altered=c; altered.receipts[0].conformance={C::OUTCOME::FAULT,C::OUTCOME::FAULT,true};
    if(INSPECT(altered).state!=O::STATE::HOLD) return false;
    CYCLE fresh{};
    if(!RESTART(c,{5,2,3,4,true},fresh)||INSPECT(fresh).reviewed_count!=0||INSPECT(c).reviewed_count!=10) return false;
    if(RESTART(c,k,fresh)||RESTART(c,{5,2,3,4,true},c)) return false;
    return true;
}
struct ORG final {};
struct INT final { static constexpr bool VERIFY() noexcept {return FIXTURES();} };
using LOCAL=SWE::nullRPC<ORG,CYCLE,INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::dektana_custody
#endif
