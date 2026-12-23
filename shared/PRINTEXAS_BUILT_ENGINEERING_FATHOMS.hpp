// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_GOLDILOCKS_GRIDMAP.hpp"
#include "PRINTEXAS_VEC9A_TYPED.hpp"
namespace PRINTEXAS::BUILT_ENGINEERING_FATHOMS {
namespace G=GOLDILOCKS;namespace M=G::GRIDMAP;namespace T=G::TYPED;
using U=G::U;
// I precedes interpretation: require an explicit nonzero frame identity.
// Identity is an external binding, not a new coordinate or physical law.
struct FRAME {U i{};M::SHAPE shape{};};
constexpr bool valid(FRAME f) noexcept {
 return f.i&&M::valid(f.shape)&&f.shape.rows%2==0&&f.shape.columns%2==0;
}
struct HOUSE {U built{},garden{};};
struct MANSION {U house{},garden{};};
struct NESTED {HOUSE inside{};U outer_garden{};};
// Discrete exact allocation: reject indivisible totals rather than round.
constexpr bool house(U total,HOUSE& out) noexcept {
 if(!total||total%4)return false;
 const U q=total/4;out={3*q,q};return true;
}
constexpr bool mansion(U total,MANSION& out) noexcept {
 if(!total||total%4)return false;
 const U q=total/4;out={q,3*q};return true;
}
constexpr bool nested(U total,NESTED& out) noexcept {
 MANSION m{};HOUSE h{};
 if(!mansion(total,m)||!house(m.house,h))return false;
 out={h,m.garden};return true;
}
// Explicit row-major XY frame: x right, y up; doubled cell-centre
// coordinates avoid half-integers. Four quadrants are NOT X sectors.
// X diagonals use aspect-normalized coordinates, with ties retained.
enum class QUADRANT:unsigned {I=1,II,III,IV};
enum class SECTOR:unsigned {NORTH,EAST,SOUTH,WEST,DIAGONAL};
struct VIEW {
 U frame{};G::LEVEL level{};M::SHAPE shape{};unsigned canonical{};
 G::Vec9a source{};unsigned row{},column{};int x{},y{};
 QUADRANT quadrant{};SECTOR sector{};
};
constexpr bool same(const G::Vec9a& a,const G::Vec9a& b) noexcept {
 return a.room==b.room&&a.floor==b.floor&&a.wing==b.wing&&a.serial==b.serial&&
 a.source==b.source&&a.revision==b.revision&&a.length==b.length&&a.kind==b.kind&&a.seal==b.seal;
}
constexpr bool scan(FRAME f,G::LEVEL level,const G::Vec9a& source,VIEW& out) noexcept {
 unsigned index=0;
 if(!valid(f)||!G::ordinal(level,source,index))return false;
 const unsigned row=unsigned(source.room)/f.shape.columns,col=unsigned(source.room)%f.shape.columns;
 const int x=2*int(col)+1-int(f.shape.columns),y=int(f.shape.rows)-1-2*int(row);
 const QUADRANT q=y>0?(x>0?QUADRANT::I:QUADRANT::II):(x<0?QUADRANT::III:QUADRANT::IV);
 const unsigned ax=unsigned(x<0?-x:x)*f.shape.rows,ay=unsigned(y<0?-y:y)*f.shape.columns;
 const SECTOR s=ax==ay?SECTOR::DIAGONAL:ax>ay?(x>0?SECTOR::EAST:SECTOR::WEST):(y>0?SECTOR::NORTH:SECTOR::SOUTH);
 out={f.i,level,f.shape,index,source,row,col,x,y,q,s};return true;
}
constexpr bool validate(FRAME f,G::LEVEL level,const G::Vec9a& expected,const VIEW& v) noexcept {
 VIEW w{};return scan(f,level,expected,w)&&v.frame==w.frame&&v.level==w.level&&
 v.shape.rows==w.shape.rows&&v.shape.columns==w.shape.columns&&v.canonical==w.canonical&&
 same(v.source,expected)&&v.row==w.row&&v.column==w.column&&v.x==w.x&&v.y==w.y&&
 v.quadrant==w.quadrant&&v.sector==w.sector;
}
// Authenticate the original typed mapping, then bind the derived view
// to an independently expected source and frame. No journal wire change.
inline bool typed_scan(FRAME f,G::LEVEL level,const T::WIRE& wire,T::VERIFY verify,void* ctx,
 const G::Vec9a& expected,VIEW& out) noexcept {
 if(!valid(f))return false;
 T::RECORD r{};T::BINDING b{};G::Vec9a source{};
 if(!T::decode(wire,level,verify,ctx,r,b)||!T::project(level,r,b,verify,ctx,source)||
 !same(source,expected))return false;
 return scan(f,level,source,out);
}
inline constexpr bool RELEASE_HOLD=true;
}
