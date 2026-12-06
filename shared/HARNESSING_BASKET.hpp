// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOND.hpp"
namespace swe {
struct HARNESSING_BASKET final {
    static constexpr bool ALARM(unsigned long long original, unsigned long long observed) noexcept {
        return BOND::ALARM(original, observed);
    }
};
static_assert(!HARNESSING_BASKET::ALARM(0,0));
static_assert(HARNESSING_BASKET::ALARM(0,~0ULL));
}
