/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_SYMBOLIC_CUSTODY_HPP
#define SWE_SYMBOLIC_CUSTODY_HPP
#include "nullrpc.hpp"
namespace swe::symbolic_custody {
using U64 = unsigned long long;
enum class STATE : unsigned char { HOLD, INVALID, SYMBOLIC, EXACT, CONTRADICTED };
struct WITNESS {
    bool present{};
    bool defined{};
    bool evaluated{};
    bool exact_verified{};
};
constexpr STATE INSPECT(WITNESS w) noexcept {
    if (!w.present) return STATE::HOLD;
    if ((w.exact_verified && (!w.defined || !w.evaluated)) ||
        (w.evaluated && !w.defined)) return STATE::CONTRADICTED;
    if (!w.defined) return STATE::INVALID;
    if (!w.evaluated) return STATE::SYMBOLIC;
    return w.exact_verified ? STATE::EXACT : STATE::HOLD;
}
// Route labels are distinct from expression degree and result state.
enum class FAMILY : unsigned char {
    UNSPECIFIED, VISTA, DENISTHEGRIPPER, SEAL, POLYNOMIAL,
    GAMMAGAMMA, LONGA, JEWEL, OTHER
};
enum class ROUTE : unsigned char { UNSPECIFIED, RAW, ENDPOINT, WALK, REPRESENTATION, EVALUATION };
struct RECORD {
    FAMILY family{FAMILY::UNSPECIFIED};
    ROUTE route{ROUTE::UNSPECIFIED};
    U64 route_index{};
    bool route_index_present{};
    U64 degree{};
    bool degree_present{};
    WITNESS evidence{};
};
// Caller-owned payload: no copy, normalization, interpretation or execution.
// The observer does not infer identity, completeness or exactness from type.
template<class T> struct OBSERVATION {
    const T& source;
    RECORD record;
    constexpr STATE state() const noexcept { return INSPECT(record.evidence); }
};
template<class T> constexpr OBSERVATION<T> OBSERVE(T& source, RECORD record) noexcept {
    return {source,record};
}
template<class T> constexpr void OBSERVE(const T&&, RECORD) = delete;
static_assert(INSPECT({false,false,false,false}) == STATE::HOLD);
static_assert(INSPECT({true,false,false,false}) == STATE::INVALID);
static_assert(INSPECT({false,true,false,false}) == STATE::HOLD);
static_assert(INSPECT({true,true,false,false}) == STATE::SYMBOLIC);
static_assert(INSPECT({false,false,true,false}) == STATE::HOLD);
static_assert(INSPECT({true,false,true,false}) == STATE::CONTRADICTED);
static_assert(INSPECT({false,true,true,false}) == STATE::HOLD);
static_assert(INSPECT({true,true,true,false}) == STATE::HOLD);
static_assert(INSPECT({false,false,false,true}) == STATE::HOLD);
static_assert(INSPECT({true,false,false,true}) == STATE::CONTRADICTED);
static_assert(INSPECT({false,true,false,true}) == STATE::HOLD);
static_assert(INSPECT({true,true,false,true}) == STATE::CONTRADICTED);
static_assert(INSPECT({false,false,true,true}) == STATE::HOLD);
static_assert(INSPECT({true,false,true,true}) == STATE::CONTRADICTED);
static_assert(INSPECT({false,true,true,true}) == STATE::HOLD);
static_assert(INSPECT({true,true,true,true}) == STATE::EXACT);
constexpr bool BORROW_FIXTURE() noexcept {
    unsigned source[3]{0,1,2};
    RECORD record{};
    record.degree=3; record.degree_present=true;
    const auto w=OBSERVE(source,record);
    return &w.source==&source && w.state()==STATE::HOLD && w.record.degree==3;
}
static_assert(BORROW_FIXTURE());
// Local interface fixture only; not native/runtime isolation qualification.
struct LOCAL_ORG final {};
struct LOCAL_INT final {
    static constexpr bool VERIFY() noexcept { return BORROW_FIXTURE() && INSPECT({true,true,false,true})==STATE::CONTRADICTED; }
};
using LOCAL=SWE::nullRPC<LOCAL_ORG,RECORD,LOCAL_INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::symbolic_custody
#endif
