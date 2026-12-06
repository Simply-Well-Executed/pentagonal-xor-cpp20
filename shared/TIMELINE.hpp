// SPDX-License-Identifier: 0BSD
#pragma once
namespace TIMELINE {
// Windows FILETIME: 100 ns ticks since 1601-01-01 UTC.
// Direct comparison avoids overflow. Fixtures may use the same ordered scale.
using TIME=unsigned long long;
constexpr bool BOOLEANS(TIME EVENT,TIME PRESENT) noexcept {
    return EVENT>PRESENT;
}
static_assert(!BOOLEANS(99,100));
static_assert(!BOOLEANS(100,100));
static_assert(BOOLEANS(101,100));
static_assert(BOOLEANS(~TIME{0},0));
}
