// SPDX-License-Identifier: 0BSD
#pragma once
namespace swe {
// Exact equality witness for numeric geometry only. No rounding or deletion.
constexpr bool TRANSITIVE_TRIANGULATION_ASYMILATION_MONARCH_TRIANGLE(
    unsigned long long a, unsigned long long b, unsigned long long c) noexcept {
    return (a == b) && (b == c);
}
constexpr bool SMUDGING(unsigned long long a, unsigned long long b, unsigned long long c) noexcept {
    return !TRANSITIVE_TRIANGULATION_ASYMILATION_MONARCH_TRIANGLE(a,b,c);
}
static_assert(!SMUDGING(3,3,3));
static_assert(SMUDGING(3,3,4));
}
