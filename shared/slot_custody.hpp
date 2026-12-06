/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_SLOT_CUSTODY_HPP
#define SWE_SLOT_CUSTODY_HPP
#include "nullrpc.hpp"

namespace swe::slot_custody {
enum class STATE : unsigned char {
    RESERVED, PROPOSED, QUALIFIED, RETIRED
};

struct SLOT {
    unsigned char identity;
    STATE state;
    bool occupied;
    bool authorized;
};

inline constexpr unsigned capacity = 9u;
inline constexpr SLOT schema[capacity] = {
    {1u, STATE::PROPOSED, false, false},
    {2u, STATE::PROPOSED, false, false},
    {3u, STATE::PROPOSED, false, false},
    {4u, STATE::PROPOSED, false, false},
    {5u, STATE::PROPOSED, false, false},
    {6u, STATE::PROPOSED, false, false},
    {7u, STATE::RESERVED, false, false},
    {8u, STATE::RESERVED, false, false},
    {9u, STATE::RESERVED, false, false}
};

// The fixture contains no observed live payloads or grants.
// This predicate checks a record, never grants authority.
[[nodiscard]] constexpr bool eligible(const SLOT& slot) noexcept {
    return slot.identity >= 1u && slot.identity <= 6u &&
           slot.state == STATE::QUALIFIED &&
           slot.occupied && slot.authorized;
}

[[nodiscard]] constexpr bool valid_schema() noexcept {
    for (unsigned i = 0u; i < capacity; ++i) {
        if (schema[i].identity != i + 1u ||
            schema[i].occupied || schema[i].authorized ||
            eligible(schema[i])) return false;
        if (schema[i].state != (i < 6u ? STATE::PROPOSED :
                                         STATE::RESERVED)) return false;
    }
    return true;
}

inline constexpr SLOT reserved = schema[6];
static_assert(capacity == 9u);
static_assert(valid_schema());
static_assert(reserved.identity == 7u);
static_assert(!reserved.occupied && !reserved.authorized);
static_assert(!eligible({7u, STATE::QUALIFIED, true, true}));
static_assert(!eligible({8u, STATE::QUALIFIED, true, true}));
static_assert(!eligible({9u, STATE::QUALIFIED, true, true}));
static_assert(!eligible({0u, STATE::QUALIFIED, true, true}));
static_assert(!eligible({10u, STATE::QUALIFIED, true, true}));
static_assert(!eligible({1u, STATE::RETIRED, true, true}));
static_assert(!eligible({1u, STATE::RESERVED, true, true}));
static_assert(!eligible({1u, STATE::PROPOSED, true, true}));
static_assert(!eligible({1u, STATE::QUALIFIED, true, false}));
static_assert(!eligible({1u, STATE::QUALIFIED, false, true}));
static_assert(eligible({1u, STATE::QUALIFIED, true, true}));
// The positive control is synthetic, not a real authorization.
// Local interface fixture only; not native/runtime isolation qualification.
struct LOCAL_ORG final {};
struct LOCAL_INT final {
    static constexpr bool VERIFY() noexcept { return valid_schema() && !eligible({7u,STATE::QUALIFIED,true,true}); }
};
using LOCAL=SWE::nullRPC<LOCAL_ORG,SLOT,LOCAL_INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::slot_custody
#endif
