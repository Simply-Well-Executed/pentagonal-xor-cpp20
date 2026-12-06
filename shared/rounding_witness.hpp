/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_ROUNDING_WITNESS_HPP
#define SWE_ROUNDING_WITNESS_HPP
#include "nullrpc.hpp"
#include "precision_rounding_policy_001.hpp"

namespace swe::rounding_witness {
namespace P = swe::precision_rounding_policy_001;
using U64 = P::u64;
struct SOURCE {
    U64 head;
    U64 tail;
    U64 denominator;
};
constexpr bool VALID(SOURCE s) noexcept {
    return s.denominator != 0ULL && s.tail < s.denominator;
}
enum class STATUS : unsigned char { HOLD, INVALID, OVERFLOW, PASS };
struct WITNESS {
    SOURCE source;
    STATUS status;
    U64 rounded;
    bool rounded_up;
    bool residual_above_exact;
    U64 residual_magnitude;
};
// PASS means the bounded arithmetic witness is valid, not release approval.
// Invalid input and overflow retain exact source; zero result is not evidence.
constexpr WITNESS ROUND(SOURCE s) noexcept {
    WITNESS w{s, STATUS::HOLD, 0ULL, false, false, 0ULL};
    if (!VALID(s)) { w.status = STATUS::INVALID; return w; }
    const bool up = P::nearest_odd_up(s.head, s.tail, s.denominator);
    if (up && s.head == ~0ULL) { w.status = STATUS::OVERFLOW; return w; }
    w.status = STATUS::PASS;
    w.rounded = s.head + (up ? 1ULL : 0ULL);
    w.rounded_up = up;
    w.residual_above_exact = up;
    w.residual_magnitude = up ? s.denominator - s.tail : s.tail;
    return w;
}
static_assert(ROUND({4, 1, 2}).rounded == 5);
static_assert(ROUND({5, 1, 2}).rounded == 5);
static_assert(ROUND({4, 1, 3}).rounded == 4);
static_assert(ROUND({4, 2, 3}).rounded == 5);
static_assert(ROUND({0, 0, 1}).status == STATUS::PASS);
static_assert(ROUND({0, 0, 0}).status == STATUS::INVALID);
static_assert(ROUND({1, 2, 2}).status == STATUS::INVALID);
static_assert(ROUND({~0ULL, 2, 3}).status == STATUS::OVERFLOW);
static_assert(ROUND({~0ULL, 1, 2}).status == STATUS::PASS);
static_assert(ROUND({4, 1, 2}).source.tail == 1);
static_assert(ROUND({4, 1, 2}).residual_above_exact);
static_assert(!ROUND({5, 1, 2}).residual_above_exact);
static_assert(ROUND({5, 1, 2}).residual_magnitude == 1);
// Local interface fixture only; not native/runtime isolation qualification.
struct LOCAL_ORG final {};
struct LOCAL_INT final {
    static constexpr bool VERIFY() noexcept { return ROUND({4,1,2}).rounded==5 && ROUND({5,1,2}).rounded==5 && ROUND({0,0,0}).status==STATUS::INVALID; }
};
using LOCAL=SWE::nullRPC<LOCAL_ORG,WITNESS,LOCAL_INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::rounding_witness
#endif
