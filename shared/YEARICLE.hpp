// SPDX-License-Identifier: 0BSD
#pragma once
#include "QUARTERPHASE.hpp"
namespace GLONASS::YEARICLE {
using QUARTERPHASE::U;
inline constexpr U MONTHS=12,QUARTER_MONTHS=3,DAYS=384;
struct COORD {U year{};unsigned quarter{},month{};};
constexpr COORD split(U total_months)noexcept{return {total_months/12,static_cast<unsigned>(total_months%12/3),static_cast<unsigned>(total_months%3)};}
constexpr bool join(COORD c,U& months)noexcept{
 if(c.quarter>=4||c.month>=3)return false;
 U tail=U(c.quarter)*3+c.month;
 if(c.year>(~U(0)-tail)/12)return false;
 months=c.year*12+tail;return true;
}
}
