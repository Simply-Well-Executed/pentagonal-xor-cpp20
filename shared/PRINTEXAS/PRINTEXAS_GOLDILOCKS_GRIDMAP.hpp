// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_GOLDILOCKS_SIX_DIRECTION.hpp"
namespace PRINTEXAS::GOLDILOCKS::GRIDMAP {
// Explicit composition, not a picture of a visible face.
// FLAT=128 cells; HOUSE=128 complete FLAT maps; MANSION=128 complete
// HOUSE maps under the existing canonical capacity. Physical geometry
// and row/column aspect ratio are not inferred from ordinal storage.
struct SHAPE {unsigned rows{},columns{};};
constexpr bool valid(SHAPE s) noexcept {
 return s.rows&&s.columns&&s.rows<=ROOMS&&ROOMS%s.rows==0&&s.columns==ROOMS/s.rows;
}
struct CELL {unsigned row{},column{},canonical{};Vec9a address{};};
struct FLAT_MAP {SHAPE shape{};LEVEL level{};unsigned house{},layer{};CELL cells[ROOMS]{};};
constexpr bool flat(LEVEL level,SHAPE s,unsigned house,unsigned layer,FLAT_MAP& out) noexcept {
 unsigned dims[3]{};
 if(!valid(s)||!SIX_DIRECTION::shape(level,dims)||house>=dims[2]||layer>=dims[1])return false;
 FLAT_MAP result{};result.shape=s;result.level=level;result.house=house;result.layer=layer;
 for(unsigned room=0;room<ROOMS;++room){
  CELL c{};c.row=room/s.columns;c.column=room%s.columns;
  c.address.room=room;c.address.floor=layer;c.address.wing=house;
  if(!ordinal(level,c.address,c.canonical))return false;
  result.cells[room]=c;
 }
 out=result;return true;
}
constexpr bool locate(const FLAT_MAP& map,unsigned row,unsigned column,CELL& out) noexcept {
 if(!valid(map.shape)||row>=map.shape.rows||column>=map.shape.columns)return false;
 const unsigned room=row*map.shape.columns+column;const auto& c=map.cells[room];
 unsigned index=0;
 if(c.row!=row||c.column!=column||c.address.room!=room||c.address.floor!=map.layer||
 c.address.wing!=map.house||!ordinal(map.level,c.address,index)||index!=c.canonical)return false;
 out=c;return true;
}
// HOUSE_VIEW describes a complete house, not a single face or layer.
// Every layer may be materialized separately under the same shape.
struct HOUSE_VIEW {LEVEL level{};SHAPE shape{};unsigned house{};};
constexpr bool house(LEVEL level,SHAPE s,unsigned index,HOUSE_VIEW& out) noexcept {
 unsigned dims[3]{};
 if(level==LEVEL::FLAT||!valid(s)||!SIX_DIRECTION::shape(level,dims)||index>=dims[2])return false;
 out={level,s,index};return true;
}
constexpr bool layer(const HOUSE_VIEW& view,unsigned index,FLAT_MAP& out) noexcept {
 return view.level!=LEVEL::FLAT&&flat(view.level,view.shape,view.house,index,out);
}
// A separate three-dimensional presentation lattice of whole houses.
// 128 is not a perfect cube. No equal-sided cube or changed capacity
// is assumed; callers must explicitly select a factorization.
struct LATTICE {unsigned x{},y{},z{};};
struct POSITION {unsigned x{},y{},z{};};
constexpr bool valid_lattice(LATTICE s) noexcept {
 return s.x&&s.y&&s.z&&s.x<=ROOMS&&ROOMS%s.x==0&&
 s.y<=ROOMS/s.x&&(ROOMS/s.x)%s.y==0&&s.z==(ROOMS/s.x)/s.y;
}
constexpr bool house_index(LATTICE s,POSITION p,unsigned& out) noexcept {
 if(!valid_lattice(s)||p.x>=s.x||p.y>=s.y||p.z>=s.z)return false;
 out=(p.z*s.y+p.y)*s.x+p.x;return true;
}
constexpr bool house_position(LATTICE s,unsigned index,POSITION& out) noexcept {
 if(!valid_lattice(s)||index>=ROOMS)return false;
 out={index%s.x,(index/s.x)%s.y,index/(s.x*s.y)};return true;
}
constexpr bool house_at(LATTICE lattice,POSITION p,SHAPE flat_shape,HOUSE_VIEW& out) noexcept {
 unsigned index=0;return house_index(lattice,p,index)&&house(LEVEL::MANSION,flat_shape,index,out);
}
struct CURSOR {LEVEL level{};SHAPE shape{};unsigned house{},layer{};bool complete{};};
constexpr bool start(LEVEL level,SHAPE shape,CURSOR& out) noexcept {
 if(!capacity(level)||!valid(shape))return false;out={level,shape,0,0,false};return true;
}
constexpr STATUS step(CURSOR& c,FLAT_MAP& out) noexcept {
 unsigned dims[3]{};
 if(!valid(c.shape)||!SIX_DIRECTION::shape(c.level,dims))return STATUS::CONTRADICTED;
 if(c.complete)return c.house==dims[2]&&!c.layer?STATUS::EMPTY:STATUS::CONTRADICTED;
 if(c.house>=dims[2]||c.layer>=dims[1]||!flat(c.level,c.shape,c.house,c.layer,out))return STATUS::CONTRADICTED;
 if(++c.layer==dims[1]){c.layer=0;if(++c.house==dims[2])c.complete=true;}
 return STATUS::ACCEPTED;
}
inline constexpr bool RELEASE_HOLD=true;
}
