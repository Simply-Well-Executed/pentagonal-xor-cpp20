#pragma once
// SPDX-License-Identifier: 0BSD
#include "ZED_R02.hpp"
namespace milletstoned::lot15 {
// User-defined semantic scope, NOT derived from Cartesian sign.
enum class PhysicsScope { on_planet=1, of_planet=2, of_system=3, of_galaxies=4 };
struct ScopedFrame { DirectedFrame geometry; PhysicsScope scope; };
constexpr bool scoped_frame(Point sun,Point earth,Point moon,PhysicsScope scope,ScopedFrame& out){
 const auto n=static_cast<int>(scope);if(n<1||n>4)return false;
 DirectedFrame f{};if(!zed_frame(sun,earth,moon,f))return false;
 out={f,scope};return true;
}
}
