#pragma once
// SPDX-License-Identifier: 0BSD
#include "ZED.hpp"
namespace milletstoned {
// Squared distances in integer coordinate units; input points bounded by ZED.
constexpr bool calci(Point s,Point e,Point m,long long& c2) {
 Point a{},b{}; if(!displacement(s,e,a)||!displacement(e,m,b)) return false;
 // Each component <= 2e9; summed displacement <= 2e9 by construction.
 // Dot-product expansion evaluated per axis to avoid intermediate overflow.
 const auto x=a.x+b.x; const auto y=a.y+b.y;
 c2=x*x+y*y; return true;
}
// Analytic witnesses (radians): c'=ab sin(theta)/c;
// c''=ab cos(theta)/c - (ab sin(theta))^2/c^3.
// General irrational trigonometric evaluation is not exact rational arithmetic.
}
