/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OPTIMIZATION_CUSTODY_HPP
#define SWE_OPTIMIZATION_CUSTODY_HPP
#include "nullrpc.hpp"
namespace swe::optimization_custody {
enum class STATE : unsigned char { HOLD, FAIL, PASS };
struct WITNESS {
    STATE clean{STATE::HOLD};
    STATE neat{STATE::HOLD};
};
// Classification of supplied evidence only; not a proof or release grant.
constexpr STATE FOLD(WITNESS w) noexcept {
    if (w.clean == STATE::FAIL) return STATE::FAIL;
    if (w.clean != STATE::PASS) return STATE::HOLD;
    if (w.neat == STATE::FAIL) return STATE::FAIL;
    if (w.neat == STATE::PASS) return STATE::PASS;
    return STATE::HOLD;
}
static_assert(FOLD({}) == STATE::HOLD);
static_assert(FOLD({STATE::HOLD,STATE::FAIL}) == STATE::HOLD);
static_assert(FOLD({STATE::HOLD,STATE::PASS}) == STATE::HOLD);
static_assert(FOLD({STATE::FAIL,STATE::HOLD}) == STATE::FAIL);
static_assert(FOLD({STATE::FAIL,STATE::FAIL}) == STATE::FAIL);
static_assert(FOLD({STATE::FAIL,STATE::PASS}) == STATE::FAIL);
static_assert(FOLD({STATE::PASS,STATE::HOLD}) == STATE::HOLD);
static_assert(FOLD({STATE::PASS,STATE::FAIL}) == STATE::FAIL);
static_assert(FOLD({STATE::PASS,STATE::PASS}) == STATE::PASS);
static_assert(FOLD({static_cast<STATE>(255),STATE::PASS}) == STATE::HOLD);
static_assert(FOLD({STATE::PASS,static_cast<STATE>(255)}) == STATE::HOLD);
// Local interface fixture only; not native/runtime isolation qualification.
struct LOCAL_ORG final {};
struct LOCAL_INT final {
    static constexpr bool VERIFY() noexcept { return FOLD({STATE::HOLD,STATE::PASS})==STATE::HOLD && FOLD({STATE::PASS,STATE::PASS})==STATE::PASS; }
};
using LOCAL=SWE::nullRPC<LOCAL_ORG,WITNESS,LOCAL_INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::optimization_custody
#endif
