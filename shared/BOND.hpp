// SPDX-License-Identifier: 0BSD
#pragma once
namespace swe {
constexpr bool BiPi(unsigned long long a, unsigned long long b) noexcept { return a == b; }
struct BOND final {
    static constexpr bool ALARM(unsigned long long original, unsigned long long observed) noexcept {
        return !BiPi(original, observed);
    }
};
static_assert(BiPi(7,7));
static_assert(!BOND::ALARM(7,7));
static_assert(BOND::ALARM(7,8));
}
