// SPDX-License-Identifier: 0BSD
#pragma once
#include "RAINBONE_M6_M7.hpp"
#include "VERTEX_SENSITIVITY_EXT.hpp"
namespace RAINBONE_PRACTUM {
constexpr bool fixtures() noexcept {
 return RAINBONE::fixtures()&&RAINBONE_M6_M7::fixtures()&&VERTEX_SENSITIVITY_EXT::fixtures();
}
static_assert(fixtures());
inline constexpr unsigned forecast_days=7,window_rows=9,window_cols=9;
inline constexpr bool weatherbug_live=false,windy_live=false,native_verified=false,skill_verified=false;
}
