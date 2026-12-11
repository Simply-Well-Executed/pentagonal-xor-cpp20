// SPDX-License-Identifier: 0BSD
#pragma once
#include "YEARICLE.hpp"
namespace GLONASS::YURGUL {
using YEARICLE::U;
// Caller chooses years per group; no universal multiyear period assumed.
struct COORD {U group{},year{},span{};};
constexpr bool split(U years,U span,COORD&out)noexcept{
 if(!span)return false;out={years/span,years%span,span};return true;
}
constexpr bool join(COORD c,U&years)noexcept{
 if(!c.span||c.year>=c.span||c.group>(~U(0)-c.year)/c.span)return false;
 years=c.group*c.span+c.year;return true;
}
}
