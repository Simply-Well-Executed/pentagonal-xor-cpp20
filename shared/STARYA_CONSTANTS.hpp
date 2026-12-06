// SPDX-License-Identifier: 0BSD
#pragma once
#include "JURTANGALER.hpp"
namespace CONSTANTA {
inline constexpr double PI=JURTANGALER::PI;
inline constexpr double SQRT5=2.23606797749978969641;
}
namespace PENTAGONAL_PYRAMID {
inline constexpr double s=5.0,h=8.0;
inline constexpr double aa=s*s*(5.0+2.0*CONSTANTA::SQRT5)/20.0;
inline constexpr double RR=s*s*(5.0+CONSTANTA::SQRT5)/10.0;
inline constexpr double ll=h*h+aa;
inline constexpr double a=3.440954801177934;
inline constexpr double l=8.7086261800441;
inline constexpr double R=JURTANGALER::R;
inline constexpr double sah=s*a*h,al=a+l;
inline constexpr double V=5.0*sah/6.0,S=5.0*s*al/2.0;
static_assert(l*l-ll<1e-12 && ll-l*l<1e-12);
}
namespace STARYA {
inline constexpr double N=3.0;
inline constexpr double s=PENTAGONAL_PYRAMID::s,h=PENTAGONAL_PYRAMID::h;
inline constexpr double a=PENTAGONAL_PYRAMID::a,l=PENTAGONAL_PYRAMID::l,R=PENTAGONAL_PYRAMID::R;
inline constexpr double sah=s*a*h,al=a+l;
inline constexpr double V=N*PENTAGONAL_PYRAMID::V,S=N*PENTAGONAL_PYRAMID::S;
}
