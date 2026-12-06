/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_VISTA_SYMBOLIC_CUSTODY_HPP
#define SWE_VISTA_SYMBOLIC_CUSTODY_HPP
#include "nullrpc.hpp"
#include "symbolic_custody.hpp"
#include "NETWORK_PRIME.hpp"
namespace swe::vista_symbolic_custody {
namespace S = swe::symbolic_custody;
namespace N = SWE::NETWORK_PRIME;
enum class MODE : unsigned char { COORDINATE_ENDPOINT, WORD_ENDPOINT, COORDINATE_WALK };
struct SOURCE { unsigned value{}; unsigned level{}; MODE mode{MODE::COORDINATE_ENDPOINT}; bool inverse{}; bool present{}; };
struct WITNESS { SOURCE source{}; S::RECORD record{}; unsigned result{}; bool result_present{}; };
// Observe only; no walk is executed by this adapter. Native evidence remains separate.
constexpr WITNESS INSPECT(SOURCE s) noexcept {
    WITNESS w{}; w.source=s;
    w.record.family=S::FAMILY::VISTA;
    w.record.route_index=s.level; w.record.route_index_present=s.present;
    w.record.evidence.present=s.present;
    if (!s.present) return w;
    const bool word=s.mode==MODE::WORD_ENDPOINT;
    const bool walk=s.mode==MODE::COORDINATE_WALK;
    if (!word && !walk && s.mode!=MODE::COORDINATE_ENDPOINT) return w;
    w.record.route=s.level==0?S::ROUTE::RAW:walk?S::ROUTE::WALK:S::ROUTE::ENDPOINT;
    w.record.evidence.defined=s.value<(word?256u:4u) && (!walk||s.level<=5u);
    if (!w.record.evidence.defined || walk) return w;
    w.result=word?N::VISTA::WORD(s.value,s.level):N::VISTA::POWER(s.value,s.level);
    w.result_present=true;
    w.record.evidence.evaluated=true;
    // Independent exact verification is deliberately not asserted by evaluation.
    return w;
}
template<class T> constexpr S::OBSERVATION<T> RAW(T& source) noexcept {
    S::RECORD r{}; r.family=S::FAMILY::DENISTHEGRIPPER; r.route=S::ROUTE::RAW;
    r.route_index_present=true; r.evidence={true,true,true,false};
    return S::OBSERVE(N::DENISTHEGRIPPER(source),r);
}
template<class T> constexpr void RAW(const T&&) = delete;
constexpr bool ENDPOINT_FIXTURES() noexcept {
    constexpr unsigned levels[]{0,1,2,3,23,4,5};
    for(unsigned level:levels) {
        for(unsigned q=0;q<4;++q) {
            auto w=INSPECT({q,level,MODE::COORDINATE_ENDPOINT,false,true});
            if(!w.result_present || w.result!=(level?q^3u:q) ||
                S::INSPECT(w.record.evidence)!=S::STATE::HOLD) return false;
        }
        for(unsigned v=0;v<256;++v) {
            auto w=INSPECT({v,level,MODE::WORD_ENDPOINT,false,true});
            if(!w.result_present || w.result!=(level?v^255u:v)) return false;
        }
    }
    return true;
}
static_assert(ENDPOINT_FIXTURES());
static_assert(S::INSPECT(INSPECT({0,23,MODE::COORDINATE_WALK,false,true}).record.evidence)==S::STATE::INVALID);
static_assert(S::INSPECT(INSPECT({0,5,MODE::COORDINATE_WALK,true,true}).record.evidence)==S::STATE::SYMBOLIC);
static_assert(!INSPECT({0,0,MODE::COORDINATE_WALK,true,true}).result_present);
static_assert(!INSPECT({4,0,MODE::COORDINATE_ENDPOINT,false,true}).result_present);
static_assert(!INSPECT({256,0,MODE::WORD_ENDPOINT,false,true}).result_present);
static_assert(!INSPECT({}).result_present);
constexpr bool RAW_FIXTURE() noexcept {
    const unsigned a[3]{0,1,2}; auto w=RAW(a);
    return &w.source==&a && w.record.route==S::ROUTE::RAW && w.state()==S::STATE::HOLD;
}
static_assert(RAW_FIXTURE());
// Local interface fixture only; not native/runtime isolation qualification.
struct LOCAL_ORG final {};
struct LOCAL_INT final {
    static constexpr bool VERIFY() noexcept { return ENDPOINT_FIXTURES() && RAW_FIXTURE(); }
};
using LOCAL=SWE::nullRPC<LOCAL_ORG,WITNESS,LOCAL_INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::vista_symbolic_custody
#endif
