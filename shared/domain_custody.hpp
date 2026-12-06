/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_DOMAIN_CUSTODY_HPP
#define SWE_DOMAIN_CUSTODY_HPP
#include "nullrpc.hpp"
namespace swe::domain_custody {
enum class STATE : unsigned char { HOLD, INVALID_SOURCE, INVALID_CANDIDATE, ADMISSIBLE };
enum class RELATION : unsigned char { HOLD, BOTH_REJECT, EXPANSION, CONTRACTION, BOTH_ADMIT };
struct WITNESS {
    bool present{};
    bool source_admissible{};
    bool candidate_admissible{};
    bool source_observed{};
    bool candidate_observed{};
};
constexpr RELATION GLINT(WITNESS w) noexcept {
    if (!w.present || !w.source_observed || !w.candidate_observed)
        return RELATION::HOLD;
    if (w.source_admissible)
        return w.candidate_admissible ? RELATION::BOTH_ADMIT : RELATION::CONTRACTION;
    return w.candidate_admissible ? RELATION::EXPANSION : RELATION::BOTH_REJECT;
}
constexpr STATE INSPECT(WITNESS w) noexcept {
    const auto r = GLINT(w);
    if (r == RELATION::HOLD) return STATE::HOLD;
    if (!w.source_admissible) return STATE::INVALID_SOURCE;
    if (!w.candidate_admissible) return STATE::INVALID_CANDIDATE;
    return STATE::ADMISSIBLE;
}
// Exhaustive finite Boolean fixtures, not exhaustive mathematical inputs.
static_assert(INSPECT({false,false,false,false,false}) == STATE::HOLD && GLINT({false,false,false,false,false}) == RELATION::HOLD);
static_assert(INSPECT({true,false,false,false,false}) == STATE::HOLD && GLINT({true,false,false,false,false}) == RELATION::HOLD);
static_assert(INSPECT({false,true,false,false,false}) == STATE::HOLD && GLINT({false,true,false,false,false}) == RELATION::HOLD);
static_assert(INSPECT({true,true,false,false,false}) == STATE::HOLD && GLINT({true,true,false,false,false}) == RELATION::HOLD);
static_assert(INSPECT({false,false,true,false,false}) == STATE::HOLD && GLINT({false,false,true,false,false}) == RELATION::HOLD);
static_assert(INSPECT({true,false,true,false,false}) == STATE::HOLD && GLINT({true,false,true,false,false}) == RELATION::HOLD);
static_assert(INSPECT({false,true,true,false,false}) == STATE::HOLD && GLINT({false,true,true,false,false}) == RELATION::HOLD);
static_assert(INSPECT({true,true,true,false,false}) == STATE::HOLD && GLINT({true,true,true,false,false}) == RELATION::HOLD);
static_assert(INSPECT({false,false,false,true,false}) == STATE::HOLD && GLINT({false,false,false,true,false}) == RELATION::HOLD);
static_assert(INSPECT({true,false,false,true,false}) == STATE::HOLD && GLINT({true,false,false,true,false}) == RELATION::HOLD);
static_assert(INSPECT({false,true,false,true,false}) == STATE::HOLD && GLINT({false,true,false,true,false}) == RELATION::HOLD);
static_assert(INSPECT({true,true,false,true,false}) == STATE::HOLD && GLINT({true,true,false,true,false}) == RELATION::HOLD);
static_assert(INSPECT({false,false,true,true,false}) == STATE::HOLD && GLINT({false,false,true,true,false}) == RELATION::HOLD);
static_assert(INSPECT({true,false,true,true,false}) == STATE::HOLD && GLINT({true,false,true,true,false}) == RELATION::HOLD);
static_assert(INSPECT({false,true,true,true,false}) == STATE::HOLD && GLINT({false,true,true,true,false}) == RELATION::HOLD);
static_assert(INSPECT({true,true,true,true,false}) == STATE::HOLD && GLINT({true,true,true,true,false}) == RELATION::HOLD);
static_assert(INSPECT({false,false,false,false,true}) == STATE::HOLD && GLINT({false,false,false,false,true}) == RELATION::HOLD);
static_assert(INSPECT({true,false,false,false,true}) == STATE::HOLD && GLINT({true,false,false,false,true}) == RELATION::HOLD);
static_assert(INSPECT({false,true,false,false,true}) == STATE::HOLD && GLINT({false,true,false,false,true}) == RELATION::HOLD);
static_assert(INSPECT({true,true,false,false,true}) == STATE::HOLD && GLINT({true,true,false,false,true}) == RELATION::HOLD);
static_assert(INSPECT({false,false,true,false,true}) == STATE::HOLD && GLINT({false,false,true,false,true}) == RELATION::HOLD);
static_assert(INSPECT({true,false,true,false,true}) == STATE::HOLD && GLINT({true,false,true,false,true}) == RELATION::HOLD);
static_assert(INSPECT({false,true,true,false,true}) == STATE::HOLD && GLINT({false,true,true,false,true}) == RELATION::HOLD);
static_assert(INSPECT({true,true,true,false,true}) == STATE::HOLD && GLINT({true,true,true,false,true}) == RELATION::HOLD);
static_assert(INSPECT({false,false,false,true,true}) == STATE::HOLD && GLINT({false,false,false,true,true}) == RELATION::HOLD);
static_assert(INSPECT({true,false,false,true,true}) == STATE::INVALID_SOURCE && GLINT({true,false,false,true,true}) == RELATION::BOTH_REJECT);
static_assert(INSPECT({false,true,false,true,true}) == STATE::HOLD && GLINT({false,true,false,true,true}) == RELATION::HOLD);
static_assert(INSPECT({true,true,false,true,true}) == STATE::INVALID_CANDIDATE && GLINT({true,true,false,true,true}) == RELATION::CONTRACTION);
static_assert(INSPECT({false,false,true,true,true}) == STATE::HOLD && GLINT({false,false,true,true,true}) == RELATION::HOLD);
static_assert(INSPECT({true,false,true,true,true}) == STATE::INVALID_SOURCE && GLINT({true,false,true,true,true}) == RELATION::EXPANSION);
static_assert(INSPECT({false,true,true,true,true}) == STATE::HOLD && GLINT({false,true,true,true,true}) == RELATION::HOLD);
static_assert(INSPECT({true,true,true,true,true}) == STATE::ADMISSIBLE && GLINT({true,true,true,true,true}) == RELATION::BOTH_ADMIT);
// Local interface fixture only; not native/runtime isolation qualification.
struct LOCAL_ORG final {};
struct LOCAL_INT final {
    static constexpr bool VERIFY() noexcept { return GLINT({true,false,true,true,true})==RELATION::EXPANSION && GLINT({})==RELATION::HOLD; }
};
using LOCAL=SWE::nullRPC<LOCAL_ORG,WITNESS,LOCAL_INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::domain_custody
#endif
