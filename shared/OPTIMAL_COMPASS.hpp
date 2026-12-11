// SPDX-License-Identifier: 0BSD
#pragma once
#include "OPTIMAL_ALONZ.hpp"
namespace DAVINCI::OPTIMAL::COMPASS {
using I=ALONZ::I;using U=ALONZ::U;
// Preserve original cardinal wire IDs. Grid convention: east +X, south +Y.
enum class HEADING { NORTH,EAST,SOUTH,WEST,NORTHEAST,SOUTHEAST,SOUTHWEST,NORTHWEST };
struct VECTOR { I x{},y{}; };
constexpr bool VALID(HEADING h) noexcept {return static_cast<unsigned>(h)<8;}
constexpr VECTOR AXIS(HEADING h) noexcept {
 switch(h){
 case HEADING::NORTH:return {0,-1};case HEADING::EAST:return {1,0};
 case HEADING::SOUTH:return {0,1};case HEADING::WEST:return {-1,0};
 case HEADING::NORTHEAST:return {1,-1};case HEADING::SOUTHEAST:return {1,1};
 case HEADING::SOUTHWEST:return {-1,1};case HEADING::NORTHWEST:return {-1,-1};
 }return {};
}
// Positive rotation is clockwise in grid coordinates.
constexpr VECTOR Z90(VECTOR v) noexcept {return {-v.y,v.x};}
constexpr VECTOR Z180(VECTOR v) noexcept {return {-v.x,-v.y};}
constexpr VECTOR MIRROR_X(VECTOR v) noexcept {return {-v.x,v.y};}
constexpr VECTOR MIRROR_Y(VECTOR v) noexcept {return {v.x,-v.y};}
constexpr bool SAME(VECTOR a,VECTOR b) noexcept {return a.x==b.x&&a.y==b.y;}
struct CONFIG { ALONZ::CONFIG grid{}; HEADING heading=HEADING::NORTH; };
constexpr ALONZ::GRID MAP(CONFIG c,I x,I y) noexcept {
 // Reuse canonical reserve and domain accounting; replace visibility classification.
 auto base=c.grid;base.heading=ALONZ::HEADING::NORTH;
 auto g=ALONZ::MAP(base,x,y);
 if(!g.complete||!VALID(c.heading)){g.complete=false;g.conjunction=false;g.reason=ALONZ::REASON::DOMAIN_INVALID;return g;}
 auto v=AXIS(c.heading);U norm=U(v.x*v.x+v.y*v.y);
 g.visible=g.reserve=g.dormant=0;
 for(unsigned j=0;j<base.height;++j)for(unsigned i=0;i<base.width;++i){
  I dx=base.origin_x+I(i)-x,dy=base.origin_y+I(j)-y;
  U d=U(dx*dx+dy*dy),rad=U(base.radius)*base.radius;
  I dot=dx*v.x+dy*v.y;
  bool visible=d<=rad&&dot>=0&&4*U(dot*dot)>=d*norm;
  bool reserve=base.reserve&&d<=4*rad&&d*ALONZ::GOLD_DEN*ALONZ::GOLD_DEN<=rad*ALONZ::GOLD_NUM*ALONZ::GOLD_NUM;
  auto cell=visible?ALONZ::CELL::VISIBLE:reserve?ALONZ::CELL::RESERVE:ALONZ::CELL::DORMANT;
  g.cell[j*base.width+i]=cell;
  if(cell==ALONZ::CELL::VISIBLE)++g.visible;else if(cell==ALONZ::CELL::RESERVE)++g.reserve;else ++g.dormant;
 }
 g.conjunction=g.visible+g.reserve+g.dormant==g.total;
 return g;
}
// Keep true heading in the receipt; legacy GRID.source.heading is only base metadata.
struct RECEIPT { CONFIG source{}; ALONZ::GRID grid{}; };
constexpr RECEIPT PROJECT(CONFIG c,I x,I y) noexcept {return {c,MAP(c,x,y)};}
constexpr bool fixtures() noexcept {
 auto n=AXIS(HEADING::NORTH),sw=AXIS(HEADING::SOUTHWEST);
 if(!SAME(Z90(n),AXIS(HEADING::EAST))||
 !SAME(Z180(sw),AXIS(HEADING::NORTHEAST))||
 !SAME(MIRROR_X(sw),AXIS(HEADING::SOUTHEAST))||
 !SAME(MIRROR_Y(sw),AXIS(HEADING::NORTHWEST)))return false;
 CONFIG c{};c.grid.radius=4;
 for(unsigned i=0;i<8;++i){
  c.heading=static_cast<HEADING>(i);auto r=PROJECT(c,12,8);auto v=AXIS(c.heading);
  if(!r.grid.complete||!r.grid.conjunction||r.grid.total!=425||
 r.grid.cell[unsigned(8+v.y)*25+unsigned(12+v.x)]!=ALONZ::CELL::VISIBLE||
 r.grid.cell[unsigned(8-v.y)*25+unsigned(12-v.x)]==ALONZ::CELL::VISIBLE)return false;
 }
 return true;
}
static_assert(fixtures());
}
// Eight heading grid classification; not native occlusion or a 3D camera matrix.
