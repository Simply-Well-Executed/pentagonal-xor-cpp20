// SPDX-License-Identifier: 0BSD
#pragma once
#include "SUMTINGSTAR.hpp"
namespace GLONASS::SUMDINGTINGSTAR {
// Four triangular lateral faces and square summarization base.
struct EDGE {unsigned a,b;};
inline constexpr EDGE edges[]{{0,1},{1,2},{2,3},{3,0},{0,4},{1,4},{2,4},{3,4}};
constexpr bool adjacent(unsigned a,unsigned b)noexcept{
 for(auto e:edges)if((a==e.a&&b==e.b)||(a==e.b&&b==e.a))return true;return false;
}
}
