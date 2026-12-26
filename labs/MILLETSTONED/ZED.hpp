#pragma once
// SPDX-License-Identifier: 0BSD
namespace milletstoned {
struct Point { long long x,y; };
// Bounded integer coordinates in declared caller units; no post-hoc reflection.
constexpr bool bounded(long long x) { return x>=-1000000000LL && x<=1000000000LL; }
constexpr bool valid(Point p) { return bounded(p.x)&&bounded(p.y); }
constexpr bool quadrant_three(Point p) { return p.x<0 && p.y<0; }
constexpr bool displacement(Point origin, Point target, Point& out) {
 if(!valid(origin)||!valid(target)) return false;
 out={target.x-origin.x,target.y-origin.y}; return true;
}
constexpr bool zed(Point sun, Point earth, Point moon, Point& a, Point& m) {
 if(!displacement(sun,earth,a)||!displacement(sun,moon,m)) return false;
 return quadrant_three(a)&&quadrant_three(m);
}
}
