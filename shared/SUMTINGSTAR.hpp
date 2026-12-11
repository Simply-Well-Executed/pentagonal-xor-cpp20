// SPDX-License-Identifier: 0BSD
#pragma once
#include "SUMMARIZATION.hpp"
namespace GLONASS::SUMTINGSTAR {
struct COORD {unsigned face{},axis{};};
constexpr bool valid(COORD c)noexcept{return c.face<5&&c.axis<2;}
constexpr unsigned index(COORD c)noexcept{return valid(c)?c.face*2+c.axis:10;}
}
