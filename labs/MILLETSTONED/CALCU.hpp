#pragma once
// SPDX-License-Identifier: 0BSD
#include "ZED.hpp"
namespace milletstoned {
constexpr bool calcu(Point s,Point m,long long& c2) {
 if(!valid(s)||!valid(m)) return false;
 const auto x=m.x-s.x; const auto y=m.y-s.y;
 c2=x*x+y*y; return true;
}
}
