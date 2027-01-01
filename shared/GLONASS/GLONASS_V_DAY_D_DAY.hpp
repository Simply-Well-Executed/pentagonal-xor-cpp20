// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_OCTOBER11_LADDERDI_R03.hpp"
namespace GLONASS::V_DAY_D_DAY {
namespace HISTORY=::GLONASS::OCTOBER11;
namespace LADDERDI=::GLONASS::OCTOBER11_LADDERDI_R03;
inline constexpr const auto& BOOKMARK=HISTORY::BOOKMARK;
inline constexpr char CURRENT_NAME[]="V-DAY!D-DAY";
inline constexpr unsigned NAMING_REVISION=3;
enum class STATE { UNKNOWN,CURRENT,RETIRED };
struct NAME {const char* text{};STATE state{};};
constexpr NAME current() noexcept {return {CURRENT_NAME,STATE::CURRENT};}
constexpr NAME historical(unsigned revision) noexcept {
 return revision==1||revision==2?NAME{"OCTOBER11",STATE::RETIRED}:NAME{};
}
static_assert(BOOKMARK==0b10111110);
}
