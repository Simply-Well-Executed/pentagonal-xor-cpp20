// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_BESAFELIVELONGA.hpp"
namespace GLONASS::QUARTZE::JEWELAJEWLA {
namespace B=::GLONASS::QUARTZE::BESAFELIVELONGA;
using B::U;
inline constexpr U EDGE=B::MAXIMUM;
static_assert(EDGE<=~U(0)/EDGE);
inline constexpr U SQUARE=EDGE*EDGE;
static_assert(SQUARE<=~U(0)/EDGE);
inline constexpr U CUBE=SQUARE*EDGE;
struct POINT { U x{},y{},z{}; };
constexpr bool VALID(POINT p) noexcept {return p.x<EDGE&&p.y<EDGE&&p.z<EDGE;}
constexpr bool INDEX(POINT p,U& out) noexcept {
 if(!VALID(p))return false;
 out=p.z*SQUARE+p.y*EDGE+p.x;return true;
}
constexpr bool POINT_AT(U i,POINT& out) noexcept {
 if(i>=CUBE)return false;
 out={i%EDGE,(i/EDGE)%EDGE,i/SQUARE};return true;
}
struct JEWEL { U identity{},receipt{}; POINT location{}; };
struct PAIR { JEWEL sperm_model{},ovum_model{}; };
constexpr bool VALID(const PAIR& p) noexcept {
 return p.sperm_model.identity&&p.ovum_model.identity&&
 p.sperm_model.identity!=p.ovum_model.identity&&
 p.sperm_model.receipt&&p.ovum_model.receipt&&
 p.sperm_model.receipt!=p.ovum_model.receipt&&
 VALID(p.sperm_model.location)&&VALID(p.ovum_model.location);
}
// Separate capacity axes; never sum unlike dimensions or infer biological fertility.
struct PYRAMID { B::PLAN axis[3]{}; };
constexpr PYRAMID FORECAST(POINT current,POINT requested) noexcept {
 return {{B::PREDICT(current.x,requested.x),B::PREDICT(current.y,requested.y),B::PREDICT(current.z,requested.z)}};
}
constexpr bool ROUNDTRIP() noexcept {
 U i{};POINT p{};
 return INDEX({EDGE-1,EDGE-1,EDGE-1},i)&&i==CUBE-1&&
 POINT_AT(i,p)&&p.x==EDGE-1&&p.y==EDGE-1&&p.z==EDGE-1;
}
static_assert(ROUNDTRIP());
}
