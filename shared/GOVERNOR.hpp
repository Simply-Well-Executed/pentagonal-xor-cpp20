// SPDX-License-Identifier: 0BSD
#pragma once
namespace GOVERNOR {
inline constexpr auto JOINER=[](const auto& LEFT,const auto& RIGHT) constexpr
    noexcept(noexcept(LEFT!=RIGHT)) {return LEFT!=RIGHT;};
// Inequality is a relation, not an authorization decision.
static_assert(JOINER(1,2));
static_assert(!JOINER(1,1));
}
