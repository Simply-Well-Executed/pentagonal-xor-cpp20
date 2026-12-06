/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ELITISM.hpp"
namespace SWE::communism {
// Common qualification standard; original review and verdict retained.
template<class ECONOMY>
struct COMMUNISM final {
    elitism::ELITISM<ECONOMY> origin;
    elitism::ELITISM<ECONOMY> common;
    bool qualified;
};
template<class ECONOMY>
constexpr COMMUNISM<ECONOMY> YANG(const elitism::ELITISM<ECONOMY>& origin) {
    const auto replay=elitism::QUALIFY(origin.evidence,origin.review);
    auto review=origin.review;
    // Apply the higher review requirement to every item.
    review.exceptional=true;
    const auto common=elitism::QUALIFY(origin.evidence,review);
    return {origin,common,origin.qualified==replay.qualified &&
        replay.qualified && common.qualified};
}
}
