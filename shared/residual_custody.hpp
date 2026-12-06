/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_RESIDUAL_CUSTODY_HPP
#define SWE_RESIDUAL_CUSTODY_HPP
#include "nullrpc.hpp"
namespace swe::residual_custody {
using U64 = unsigned long long;
enum class STATE : unsigned char { HOLD, INVALID, FAIL, PASS };
struct WITNESS {
    bool present{};
    bool admissible{};
    U64 maximum{};
    U64 tolerance{};
    bool tolerance_present{};
    bool comparable{};
};
// Structural classification only. Caller establishes exact units, frozen
// comparison protocol, complete residual coverage and independent provenance.
constexpr STATE INSPECT(WITNESS w) noexcept {
    if (!w.present) return STATE::HOLD;
    if (!w.admissible) return STATE::INVALID;
    if (!w.tolerance_present || !w.comparable) return STATE::HOLD;
    return w.maximum <= w.tolerance ? STATE::PASS : STATE::FAIL;
}
static_assert(INSPECT({}) == STATE::HOLD);
static_assert(INSPECT({false,true,0,0,true,true}) == STATE::HOLD);
static_assert(INSPECT({true,false,0,0,true,true}) == STATE::INVALID);
static_assert(INSPECT({true,true,0,0,false,true}) == STATE::HOLD);
static_assert(INSPECT({true,true,0,0,true,false}) == STATE::HOLD);
static_assert(INSPECT({true,true,0,0,true,true}) == STATE::PASS);
static_assert(INSPECT({true,true,2,1,true,true}) == STATE::FAIL);
static_assert(INSPECT({true,true,1,1,true,true}) == STATE::PASS);
static_assert(INSPECT({true,true,1,2,true,true}) == STATE::PASS);
static_assert(INSPECT({true,true,~0ULL,~0ULL,true,true}) == STATE::PASS);
static_assert(INSPECT({true,true,~0ULL,0,true,true}) == STATE::FAIL);
// Local interface fixture only; not native/runtime isolation qualification.
struct LOCAL_ORG final {};
struct LOCAL_INT final {
    static constexpr bool VERIFY() noexcept { return INSPECT({})==STATE::HOLD && INSPECT({true,false,0,0,true,true})==STATE::INVALID; }
};
using LOCAL=SWE::nullRPC<LOCAL_ORG,WITNESS,LOCAL_INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::residual_custody
#endif
