/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_LOIAG_ROUTE_OBSERVER_HPP
#define SWE_LOIAG_ROUTE_OBSERVER_HPP
#include "loiag_custody.hpp"
#include "ICOR.hpp"
#include "THREAD_TOPOLOGY.hpp"
#include "NETWORK_PRIME.hpp"
#include "ACCESSIBLE_PUNNET.hpp"
#include "bitflying_c_abi_001.h"
namespace swe::loiag_route_observer {
namespace L=swe::loiag_custody;
namespace O=swe::optimization_custody;
namespace T=SWE::THREAD_TOPOLOGY;
namespace I=SWE::icor;
namespace N=SWE::NETWORK_PRIME;
namespace P=SWE::ACCESSIBLE_PUNNET;
struct THREAD_REPORT {
    unsigned canonical_cells{},forward_visits{},reverse_visits{};
    bool mapping_verified{};
    T::STATE source_state{T::STATE::UNKNOWN};
};
constexpr THREAD_REPORT THREAD(const T::TOPOLOGY& source) noexcept {
    return {T::VISTA,T::VISTA,T::VISTA,T::verify_routes(),source.evaluate()};
}
struct ROUTE_REPORT { I::TRACE source; unsigned edges{}; bool valid{}; };
constexpr ROUTE_REPORT ROUTE(I::TRACE t) noexcept {
    return {t,I::EDGES(t),I::VERIFY(t)};
}
// Report only: no traversal deduplicated, no scheduler or network invoked.
struct DANCE_REPORT { N::COMMON_TIME::POLYDANCING source; bool valid{}; };
constexpr DANCE_REPORT DANCE(N::COMMON_TIME::POLYDANCING p) noexcept {
    return {p,N::COMMON_TIME::PING(p)};
}
struct BIT_REPORT { bf_word source; bf_word candidate; bool present{},equal{}; };
inline BIT_REPORT BIT(bf_word source,bf_word candidate,bool present) noexcept {
    return {source,candidate,present,present&&bf_equal(source,candidate)!=0};
}
struct PUNNET_REPORT { P::Four source; unsigned occurrences{},classes{}; bool valid{}; };
constexpr PUNNET_REPORT PUNNET(P::Four f) noexcept {
    PUNNET_REPORT out{f,4,0,false}; unsigned seen=0;
    for(const auto& c:f.cell) {
        const unsigned a=static_cast<unsigned>(c.left.allele),b=static_cast<unsigned>(c.right.allele);
        if(a>1||b>1) return out;
        seen|=1u<<(a+b);
    }
    for(unsigned i=0;i<3;++i) if(seen&(1u<<i)) ++out.classes;
    out.valid=true;return out;
}
// Explicitly bind each local review to its LOIAG evidence. Counts alone
// never establish safe consolidation or justify removing a required visit.
constexpr O::STATE QUALIFY(const L::WITNESS& w,bool observed,bool invariant) noexcept {
    if(!observed) return O::STATE::HOLD;
    if(!invariant) return O::STATE::FAIL;
    return L::INSPECT(w);
}
constexpr bool VERIFY() noexcept {
    const auto t=THREAD(T::TOPOLOGY{});
    const auto r=ROUTE(I::BUILD());
    const auto p=PUNNET(P::EXAMPLE);
    auto bad=I::BUILD();bad.leg[4].count=0;
    return t.canonical_cells==729&&t.forward_visits==729&&t.reverse_visits==729&&t.mapping_verified&&
        t.source_state==T::STATE::UNKNOWN&&r.valid&&r.edges==8&&!ROUTE(bad).valid&&
        !I::REPEATED_PASS_MAY_BE_DEDUPLICATED&&p.valid&&p.occurrences==4&&p.classes==3&&
        !DANCE({}).valid&&QUALIFY(L::FIXTURE(),false,true)==O::STATE::HOLD&&
        QUALIFY(L::FIXTURE(),true,false)==O::STATE::FAIL;
}
struct ORG final {};
struct INT final {static constexpr bool VERIFY() noexcept {return swe::loiag_route_observer::VERIFY();}};
using LOCAL=SWE::nullRPC<ORG,THREAD_REPORT,INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::loiag_route_observer
#endif
