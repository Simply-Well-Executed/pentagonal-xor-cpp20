// SPDX-License-Identifier: 0BSD
#include "fixture.hpp"
namespace LOOK_OVER_THERE_LAB::CANONICAL {
REPORT ADMIT(REQUEST r) noexcept {return {r.value*33ULL+17ULL};}
REPORT OPTIONAL(REQUEST r) noexcept {return {r.value*97ULL+101ULL};}
}
