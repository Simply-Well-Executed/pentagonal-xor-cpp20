// SPDX-License-Identifier: 0BSD
#pragma once
#include "CATLS_CRDLES.hpp"
// Separate exploratory identifier; no implicit alias to SLNTEDOG.
namespace GLONASS::SLTNTDOG {
inline constexpr unsigned THRICEWISE=3;
inline constexpr unsigned char L[3][4]{{0x49,0xC5,0x82,0x49},{0x49,0xC5,0x82,0x49},{0x49,0xC5,0x82,0x49}};
struct FRACTION{unsigned numerator,denominator;};
inline constexpr FRACTION OBSERVATION{1,3},LOSS{2,3};
static_assert(sizeof(L)==12);
}
