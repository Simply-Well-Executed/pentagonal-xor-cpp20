#pragma once
// SPDX-License-Identifier: 0BSD
#include "ZED.hpp"
namespace milletstoned {
enum class Sector { origin, positive_x, positive_y, negative_x, negative_y, I, II, III, IV };
constexpr Sector sector(Point p) {
 if(p.x==0) return p.y==0?Sector::origin:p.y>0?Sector::positive_y:Sector::negative_y;
 if(p.y==0) return p.x>0?Sector::positive_x:Sector::negative_x;
 return p.x>0?(p.y>0?Sector::I:Sector::IV):(p.y>0?Sector::II:Sector::III);
}
struct DirectedFrame { Point earth,moon; Sector earth_sector,moon_sector; long long twice_area; };
constexpr bool zed_frame(Point sun,Point earth,Point moon,DirectedFrame& out) {
 Point e{},m{};
 if(!displacement(sun,earth,e)||!displacement(sun,moon,m)) return false;
 // Each product <= 4e18; subtraction <= 8e18 < signed 64-bit max.
 out={e,m,sector(e),sector(m),e.x*m.y-e.y*m.x};
 return true;
}
constexpr bool qiii_frame(DirectedFrame f) {
 return f.earth_sector==Sector::III&&f.moon_sector==Sector::III;
}
}
