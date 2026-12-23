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
// Exact physical-shape candidate, independent of rectangular storage.
// Coordinates (x,y) denote (x,sqrt(3)*y) in a common planar frame.
// Opposed equilateral triangles share only their complete boundary edge.
namespace FLAT_GEOMETRY {
using S=long long;
inline constexpr S LIMIT=1000000;
struct POINT {S x{},y{};};
struct PAIR {POINT a{},b{},c{},d{};};
constexpr bool bounded(POINT p) noexcept {
 return p.x>=-LIMIT&&p.x<=LIMIT&&p.y>=-LIMIT&&p.y<=LIMIT;
}
constexpr S distance2(POINT a,POINT b) noexcept {
 const S x=a.x-b.x,y=a.y-b.y;return x*x+3*y*y;
}
constexpr S cross(POINT a,POINT b,POINT c) noexcept {
 return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
}
// Exact metric and opposite open half-planes, no epsilon. Bounds checked
// before any subtraction/product. Caller supplies a single common frame.
constexpr bool valid(PAIR p) noexcept {
 if(!bounded(p.a)||!bounded(p.b)||!bounded(p.c)||!bounded(p.d))return false;
 const S e=distance2(p.a,p.b);
 if(!e||distance2(p.a,p.c)!=e||distance2(p.b,p.c)!=e||
    distance2(p.a,p.d)!=e||distance2(p.b,p.d)!=e)return false;
 const S c=cross(p.a,p.b,p.c),d=cross(p.a,p.b,p.d);
 return (c>0&&d<0)||(c<0&&d>0);
}
// Canonical horizontal common edge, half-side s. Exact bounding-box
// height/width=sqrt(3); each triangle has area sqrt(3)*s*s.
constexpr bool make(S s,PAIR& out) noexcept {
 if(s<=0||s>LIMIT)return false;
 PAIR p{{-s,0},{s,0},{0,s},{0,-s}};
 if(!valid(p))return false;out=p;return true;
}
enum class HALF:unsigned {UPPER,LOWER,EDGE};
struct CELL {
 VIEW logical{};S half_side{},x_numerator{},y_numerator{};
 unsigned denominator{};HALF half{};
};
// Affine embedding of logical cell centres into the rhombus, without
// changing room/floor/wing or any other source field. Coordinates
// represent (x_num/den, sqrt(3)*y_num/den), NOT a rectangular footprint.
// One logical cell centre per room; no claim of triangular cell shapes.
constexpr bool locate(FRAME f,G::LEVEL level,const G::Vec9a& source,S s,CELL& out) noexcept {
 PAIR p{};VIEW v{};
 if(!make(s,p)||!scan(f,level,source,v))return false;
 const S u=S(2*v.column+1)*f.shape.rows;
 const S w=S(2*v.row+1)*f.shape.columns;
 const unsigned den=2*f.shape.rows*f.shape.columns;
 const S x=s*(u+w-den),y=s*(u-w);
 // Exact interior witness |x|+|y| < s in normalized coordinates.
 const S ax=x<0?-x:x,ay=y<0?-y:y;
 if(ax+ay>=s*den)return false;
 out={v,s,x,y,den,y>0?HALF::UPPER:y<0?HALF::LOWER:HALF::EDGE};
 return true;
}
constexpr bool validate(FRAME f,G::LEVEL level,const G::Vec9a& source,S s,const CELL& c) noexcept {
 CELL w{};return locate(f,level,source,s,w)&&
 PRINTEXAS::BUILT_ENGINEERING_FATHOMS::validate(f,level,source,c.logical)&&c.half_side==w.half_side&&
 c.x_numerator==w.x_numerator&&c.y_numerator==w.y_numerator&&
 c.denominator==w.denominator&&c.half==w.half;
}
}
// Successor: exact equal-area square presentation of a complete HOUSE.
// Two source rhombi per square; 8x8 macro squares = 128 complete FLATs.
// Source equilateral geometry stays authoritative. Destination is an
// area-preserving affine deformation, NOT an isometric rhombus tiling.
// One macro-square side L=2*s*3^(1/4); lengths below are fractions of L.
namespace SQUARE_HOUSE {
namespace E=FLAT_GEOMETRY;
inline constexpr unsigned SIDE=8,DEN=512;
static_assert(2*SIDE*SIDE==G::ROOMS);
struct AREA {U triangle{},flat{},square{},house{};};
// Coefficients of sqrt(3); no irrational evaluation or rounding.
constexpr bool area(E::S s,AREA& out) noexcept {
 if(s<=0||s>E::LIMIT)return false;
 const U q=U(s)*U(s);
 out={q,2*q,4*q,256*q};return true;
}
struct SLOT {unsigned flat{},square_x{},square_y{},half{};};
constexpr bool slot(unsigned flat,SLOT& out) noexcept {
 if(flat>=G::ROOMS)return false;
 out={flat,(flat/2)%SIDE,SIDE-1-flat/(2*SIDE),flat%2};return true;
}
constexpr bool inverse_slot(unsigned x,unsigned y,unsigned half,unsigned& out) noexcept {
 if(x>=SIDE||y>=SIDE||half>=2)return false;
 out=2*((SIDE-1-y)*SIDE+x)+half;return true;
}
struct CELL {E::CELL source{};SLOT slot{};unsigned x_num{},y_num{};};
constexpr bool locate(FRAME f,G::LEVEL level,const G::Vec9a& source,E::S s,CELL& out) noexcept {
 if(level!=G::LEVEL::HOUSE&&level!=G::LEVEL::MANSION)return false;
 E::CELL c{};SLOT t{};
 if(!E::locate(f,level,source,s,c)||!slot(unsigned(source.floor),t))return false;
 // Inverse rhombus basis, then positive-determinant affine placement:
 // u=(x+y+s)/(2s), v=(y-x+s)/(2s).
 // Local destination ( (half+u)/2, v ) in macro-square side units.
 const E::S u=(c.x_numerator+c.y_numerator+s*c.denominator)/(2*s);
 const E::S v=(c.y_numerator-c.x_numerator+s*c.denominator)/(2*s);
 if(c.denominator!=256||u<=0||u>=256||v<=0||v>=256)return false;
 out={c,t,(2*t.square_x+t.half)*256+unsigned(u),t.square_y*DEN+2*unsigned(v)};
 return true;
}
// Recover source floor/room from exact destination cell centre.
// Wing and other provenance are not encoded in XY; retained separately.
constexpr bool inverse(FRAME f,unsigned x,unsigned y,unsigned& floor,unsigned& room) noexcept {
 if(!valid(f)||x>=SIDE*DEN||y>=SIDE*DEN)return false;
 const unsigned hx=x/256,u=x%256,vy=y%DEN;
 if(!u||!vy||vy%2)return false;
 const unsigned w=256-vy/2;
 if(u%f.shape.rows||w%f.shape.columns)return false;
 const unsigned col=u/f.shape.rows,row=w/f.shape.columns;
 if(!(col%2)||!(row%2)||col>=2*f.shape.columns||row>=2*f.shape.rows)return false;
 unsigned fl=0;if(!inverse_slot(hx/2,y/DEN,hx%2,fl))return false;
 floor=fl;room=(row/2)*f.shape.columns+col/2;return true;
}
constexpr bool validate(FRAME f,G::LEVEL level,const G::Vec9a& expected,E::S s,const CELL& c) noexcept {
 CELL w{};unsigned floor=0,room=0;
 return locate(f,level,expected,s,w)&&E::validate(f,level,expected,s,c.source)&&
 c.slot.flat==w.slot.flat&&c.slot.square_x==w.slot.square_x&&c.slot.square_y==w.slot.square_y&&
 c.slot.half==w.slot.half&&c.x_num==w.x_num&&c.y_num==w.y_num&&
 inverse(f,c.x_num,c.y_num,floor,room)&&floor==expected.floor&&room==expected.room;
}
}
inline constexpr bool RELEASE_HOLD=true;
}
