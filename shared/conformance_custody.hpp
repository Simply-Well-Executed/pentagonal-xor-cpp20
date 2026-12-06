/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_CONFORMANCE_CUSTODY_HPP
#define SWE_CONFORMANCE_CUSTODY_HPP
#include "nullrpc.hpp"
namespace swe::conformance_custody {
enum class STATE : unsigned char { HOLD, FAIL, PASS };
enum class OUTCOME : unsigned char { UNOBSERVED, SUCCESS, FAULT };
struct WITNESS {
    OUTCOME expected{OUTCOME::UNOBSERVED};
    OUTCOME observed{OUTCOME::UNOBSERVED};
    bool protocol_matched{};
};
constexpr bool KNOWN(OUTCOME o) noexcept {
    return o == OUTCOME::SUCCESS || o == OUTCOME::FAULT;
}
constexpr STATE INSPECT(WITNESS w) noexcept {
    if (!KNOWN(w.expected) || !KNOWN(w.observed) || !w.protocol_matched)
        return STATE::HOLD;
    return w.expected == w.observed ? STATE::PASS : STATE::FAIL;
}
static_assert(INSPECT({OUTCOME::UNOBSERVED,OUTCOME::UNOBSERVED,false}) == STATE::HOLD);
static_assert(INSPECT({OUTCOME::UNOBSERVED,OUTCOME::UNOBSERVED,true}) == STATE::HOLD);
static_assert(INSPECT({OUTCOME::UNOBSERVED,OUTCOME::SUCCESS,false}) == STATE::HOLD);
static_assert(INSPECT({OUTCOME::UNOBSERVED,OUTCOME::SUCCESS,true}) == STATE::HOLD);
static_assert(INSPECT({OUTCOME::UNOBSERVED,OUTCOME::FAULT,false}) == STATE::HOLD);
static_assert(INSPECT({OUTCOME::UNOBSERVED,OUTCOME::FAULT,true}) == STATE::HOLD);
static_assert(INSPECT({OUTCOME::SUCCESS,OUTCOME::UNOBSERVED,false}) == STATE::HOLD);
static_assert(INSPECT({OUTCOME::SUCCESS,OUTCOME::UNOBSERVED,true}) == STATE::HOLD);
static_assert(INSPECT({OUTCOME::SUCCESS,OUTCOME::SUCCESS,false}) == STATE::HOLD);
static_assert(INSPECT({OUTCOME::SUCCESS,OUTCOME::SUCCESS,true}) == STATE::PASS);
static_assert(INSPECT({OUTCOME::SUCCESS,OUTCOME::FAULT,false}) == STATE::HOLD);
static_assert(INSPECT({OUTCOME::SUCCESS,OUTCOME::FAULT,true}) == STATE::FAIL);
static_assert(INSPECT({OUTCOME::FAULT,OUTCOME::UNOBSERVED,false}) == STATE::HOLD);
static_assert(INSPECT({OUTCOME::FAULT,OUTCOME::UNOBSERVED,true}) == STATE::HOLD);
static_assert(INSPECT({OUTCOME::FAULT,OUTCOME::SUCCESS,false}) == STATE::HOLD);
static_assert(INSPECT({OUTCOME::FAULT,OUTCOME::SUCCESS,true}) == STATE::FAIL);
static_assert(INSPECT({OUTCOME::FAULT,OUTCOME::FAULT,false}) == STATE::HOLD);
static_assert(INSPECT({OUTCOME::FAULT,OUTCOME::FAULT,true}) == STATE::PASS);
static_assert(INSPECT({static_cast<OUTCOME>(255),OUTCOME::FAULT,true})==STATE::HOLD);
static_assert(INSPECT({OUTCOME::SUCCESS,static_cast<OUTCOME>(255),true})==STATE::HOLD);
// Local interface fixture only; not native/runtime isolation qualification.
struct LOCAL_ORG final {};
struct LOCAL_INT final {
    static constexpr bool VERIFY() noexcept { return INSPECT({})==STATE::HOLD && INSPECT({OUTCOME::FAULT,OUTCOME::FAULT,true})==STATE::PASS; }
};
using LOCAL=SWE::nullRPC<LOCAL_ORG,WITNESS,LOCAL_INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::conformance_custody
#endif
