// SPDX-License-Identifier: 0BSD
#pragma once
namespace HEXACORE {
struct Vertex{int x,y_sqrt3;}; // Cartesian (x/2, y_sqrt3*sqrt(3)/2)
inline constexpr Vertex vertices[6]{{2,0},{1,1},{-1,1},{-2,0},{-1,-1},{1,-1}};
struct Edge{unsigned a,b;};
inline constexpr Edge outline[6]{{0,1},{1,2},{2,3},{3,4},{4,5},{5,0}};
struct Triangle{unsigned a,b,c;};
inline constexpr Triangle fill[4]{{0,1,2},{0,2,3},{0,3,4},{0,4,5}};
struct RGBA{unsigned char r,g,b,a;};
inline constexpr RGBA blue_fill{56,189,248,18},blue_outline{56,189,248,255};
}
