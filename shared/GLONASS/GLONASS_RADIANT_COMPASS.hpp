// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RADIANT_CALCI.hpp"
namespace GLONASS::RADIANT::COMPASS {
// Candidate planar coordinate frame only; not antenna polarization,
// RF quadrature, geographical bearing or a mapping to source triangles.
using I=long long;
using U=unsigned long long;
static_assert(sizeof(I)==8&&sizeof(U)==8);
inline constexpr I LIMIT=1000000000LL;
enum class Axis:unsigned {EW,NS};
enum class Direction:unsigned {EAST,NORTH,WEST,SOUTH};
enum class Turn:unsigned {ZERO,LEFT,HALF,RIGHT};
struct Vector {I east{},north{};};
struct Witness {U record{},source{},frame{};Vector original{},rotated{};Turn turn{};};
constexpr bool valid(Vector v) noexcept {
 return v.east>=-LIMIT&&v.east<=LIMIT&&v.north>=-LIMIT&&v.north<=LIMIT;
}
constexpr bool same(Vector a,Vector b) noexcept {
 return a.east==b.east&&a.north==b.north;
}
constexpr bool unit(Direction d,Vector& out) noexcept {
 switch(d){
 case Direction::EAST:out={1,0};return true;
 case Direction::NORTH:out={0,1};return true;
 case Direction::WEST:out={-1,0};return true;
 case Direction::SOUTH:out={0,-1};return true;
 }return false;
}
// Active counterclockwise rotation in east-right, north-up coordinates.
constexpr bool rotate(Vector v,Turn k,Vector& out) noexcept {
 if(!valid(v))return false;
 switch(k){
 case Turn::ZERO:out=v;return true;
 case Turn::LEFT:out={-v.north,v.east};return true;
 case Turn::HALF:out={-v.east,-v.north};return true;
 case Turn::RIGHT:out={v.north,-v.east};return true;
 }return false;
}
constexpr bool inverse(Turn k,Turn& out) noexcept {
 switch(k){
 case Turn::ZERO:out=Turn::ZERO;return true;
 case Turn::LEFT:out=Turn::RIGHT;return true;
 case Turn::HALF:out=Turn::HALF;return true;
 case Turn::RIGHT:out=Turn::LEFT;return true;
 }return false;
}
// Bounded dot and determinant: magnitude <=2*LIMIT^2 < signed 64-bit max.
struct Metric {I dot{},determinant{};};
constexpr bool metric(Vector a,Vector b,Metric& out) noexcept {
 if(!valid(a)||!valid(b))return false;
 out={a.east*b.east+a.north*b.north,a.east*b.north-a.north*b.east};
 return true;
}
constexpr bool witness(U record,U source,U frame,Vector v,Turn k,Witness& out) noexcept {
 Vector r{};
 if(!record||!source||!frame||!rotate(v,k,r))return false;
 out={record,source,frame,v,r,k};return true;
}
// Expected identities supplied independently by caller. Consistency only;
// not proof of source authenticity or independent evidence.
constexpr bool check(const Witness& w,U record,U source,U frame) noexcept {
 if(!record||!source||!frame||w.record!=record||w.source!=source||w.frame!=frame)return false;
 Vector r{},back{};Turn inv{};Metric a{},b{};
 return rotate(w.original,w.turn,r)&&same(r,w.rotated)&&
 inverse(w.turn,inv)&&rotate(w.rotated,inv,back)&&same(back,w.original)&&
 metric(w.original,w.original,a)&&metric(w.rotated,w.rotated,b)&&a.dot==b.dot;
}
constexpr bool regression() noexcept {
 Vector e{},n{},v{3,4},r{},sentinel{7,8};Metric m{};Witness w{};
 if(!unit(Direction::EAST,e)||!unit(Direction::NORTH,n)||
 !metric(e,n,m)||m.dot!=0||m.determinant!=1||
 !rotate(v,Turn::LEFT,r)||!same(r,{-4,3})||
 !rotate(r,Turn::RIGHT,r)||!same(r,v)||
 !witness(1,2,3,v,Turn::HALF,w)||!check(w,1,2,3)||
 check(w,1,3,2))return false;
 w.rotated.east=0;
 if(check(w,1,2,3)||rotate({LIMIT+1,0},Turn::LEFT,sentinel)||
 rotate(v,static_cast<Turn>(4),sentinel)||!same(sentinel,{7,8}))return false;
 return metric({LIMIT,LIMIT},{LIMIT,LIMIT},m)&&m.dot==2000000000000000000LL;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_MEASURED=false,RELEASE_HOLD=true;
}
