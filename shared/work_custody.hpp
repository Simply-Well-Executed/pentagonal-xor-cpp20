/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_WORK_CUSTODY_HPP
#define SWE_WORK_CUSTODY_HPP
#include "nullrpc.hpp"
#include "redux.hpp"
namespace swe::work_custody {
using U64 = unsigned long long;
enum class STATE : unsigned char { HOLD, UNDEFINED, UNCHANGED, REDUCED, EXPANDED, ELIMINATED };
struct SOURCE { U64 original{}; U64 remaining{}; bool present{}; };
constexpr STATE CLASSIFY(SOURCE s) noexcept {
    if (!s.present) return STATE::HOLD;
    if (!s.original) return STATE::UNDEFINED;
    if (!s.remaining) return STATE::ELIMINATED;
    if (s.remaining == s.original) return STATE::UNCHANGED;
    return s.remaining < s.original ? STATE::REDUCED : STATE::EXPANDED;
}
struct WITNESS {
    SOURCE source{};
    STATE state{STATE::HOLD};
    REDUX::Ratio reduction{REDUX::Status::invalid_input,false,0,0};
};
constexpr WITNESS INSPECT(SOURCE s) noexcept {
    const auto state = CLASSIFY(s);
    if (state == STATE::HOLD) return {s,state,{REDUX::Status::invalid_input,false,0,0}};
    return {s,state,REDUX::reduction(s.original,s.remaining)};
}
static_assert(CLASSIFY({}) == STATE::HOLD);
static_assert(CLASSIFY({100,50,false}) == STATE::HOLD);
static_assert(CLASSIFY({0,0,true}) == STATE::UNDEFINED);
static_assert(CLASSIFY({100,0,true}) == STATE::ELIMINATED);
static_assert(CLASSIFY({100,50,true}) == STATE::REDUCED);
static_assert(CLASSIFY({100,100,true}) == STATE::UNCHANGED);
static_assert(CLASSIFY({100,150,true}) == STATE::EXPANDED);
static_assert(INSPECT({}).reduction.status == REDUX::Status::invalid_input);
static_assert(INSPECT({0,0,true}).reduction.status == REDUX::Status::zero_baseline);
static_assert(INSPECT({100,150,true}).reduction.negative);
static_assert(INSPECT({100,50,true}).reduction.numerator == 1);
static_assert(INSPECT({100,50,true}).reduction.denominator == 2);
static_assert(INSPECT({100,0,true}).source.original == 100);
// Local interface fixture only; not native/runtime isolation qualification.
struct LOCAL_ORG final {};
struct LOCAL_INT final {
    static constexpr bool VERIFY() noexcept { return CLASSIFY({})==STATE::HOLD && CLASSIFY({100,0,true})==STATE::ELIMINATED; }
};
using LOCAL=SWE::nullRPC<LOCAL_ORG,WITNESS,LOCAL_INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::work_custody
#endif
