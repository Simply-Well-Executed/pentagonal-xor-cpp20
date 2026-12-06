/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_QUOTIENT_CUSTODY_HPP
#define SWE_QUOTIENT_CUSTODY_HPP
#include "nullrpc.hpp"
#include "LCD.hpp"
namespace swe::quotient_custody {
using U64 = unsigned long long;
enum class STATE : unsigned char { HOLD, VALID, ZERO_DENOMINATOR, INDETERMINATE };
struct SOURCE { U64 numerator{}; U64 denominator{}; bool present{}; };
constexpr STATE CLASSIFY(SOURCE s) noexcept {
    if (!s.present) return STATE::HOLD;
    if (s.denominator != 0ULL) return STATE::VALID;
    return s.numerator == 0ULL ? STATE::INDETERMINATE : STATE::ZERO_DENOMINATOR;
}
struct WITNESS { SOURCE source{}; STATE state{STATE::HOLD}; L reduced{}; };
constexpr WITNESS INSPECT(SOURCE s) noexcept {
    const auto state = CLASSIFY(s);
    return {s, state, state == STATE::VALID ? LCD(s.numerator,s.denominator) : L{}};
}
static_assert(CLASSIFY({}) == STATE::HOLD);
static_assert(CLASSIFY({5,2,false}) == STATE::HOLD);
static_assert(CLASSIFY({0,5,true}) == STATE::VALID);
static_assert(CLASSIFY({5,0,true}) == STATE::ZERO_DENOMINATOR);
static_assert(CLASSIFY({0,0,true}) == STATE::INDETERMINATE);
static_assert(INSPECT({0,5,true}).reduced.c == 1);
static_assert(INSPECT({15,10,true}).reduced.a == 3);
static_assert(INSPECT({15,10,true}).reduced.c == 2);
static_assert(INSPECT({15,10,true}).source.denominator == 10);
static_assert(INSPECT({5,0,true}).source.numerator == 5);
// Local interface fixture only; not native/runtime isolation qualification.
struct LOCAL_ORG final {};
struct LOCAL_INT final {
    static constexpr bool VERIFY() noexcept { return CLASSIFY({})==STATE::HOLD && CLASSIFY({0,5,true})==STATE::VALID && CLASSIFY({0,0,true})==STATE::INDETERMINATE; }
};
using LOCAL=SWE::nullRPC<LOCAL_ORG,WITNESS,LOCAL_INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::quotient_custody
#endif
