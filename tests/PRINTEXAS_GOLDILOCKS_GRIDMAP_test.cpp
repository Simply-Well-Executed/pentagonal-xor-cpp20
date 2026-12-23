// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS_GOLDILOCKS_GRIDMAP.hpp"
namespace G=PRINTEXAS::GOLDILOCKS;namespace M=G::GRIDMAP;
static_assert(G::capacity(G::LEVEL::HOUSE)==128*128);
static_assert(G::capacity(G::LEVEL::MANSION)==128*128*128);
bool all(G::LEVEL level,M::SHAPE shape,unsigned houses,unsigned layers){
 M::CURSOR c{};M::FLAT_MAP map{};unsigned ordinal=0;
 if(!M::start(level,shape,c))return false;
 for(unsigned h=0;h<houses;++h)for(unsigned l=0;l<layers;++l){
  if(M::step(c,map)!=G::STATUS::ACCEPTED||map.house!=h||map.layer!=l)return false;
  unsigned room=0;
  for(unsigned y=0;y<shape.rows;++y)for(unsigned x=0;x<shape.columns;++x){
   M::CELL cell{};
   if(!M::locate(map,y,x,cell)||cell.canonical!=ordinal||cell.address.room!=room||
    cell.address.floor!=l||cell.address.wing!=h)return false;
   ++ordinal;++room;
  }
  if(room!=128)return false;
 }
 return ordinal==G::capacity(level)&&M::step(c,map)==G::STATUS::EMPTY;
}
constexpr bool boundaries(){
 M::HOUSE_VIEW h{};M::FLAT_MAP f{};M::CELL cell{};
 if(!M::house(G::LEVEL::MANSION,{8,16},127,h)||!M::layer(h,127,f)||
 !M::locate(f,7,15,cell)||cell.canonical!=2097151)return false;
 if(M::layer(h,128,f)||M::locate(f,8,0,cell)||cell.canonical!=2097151)return false;
 if(M::house(G::LEVEL::MANSION,{8,16},128,h)||M::valid({8,8})||M::valid({0,128}))return false;
 return true;
}
static_assert(boundaries());
int main(){
 // 8x16 and 16x8 are explicit test layouts, not fixed canonical geometry.
 return all(G::LEVEL::FLAT,{8,16},1,1)&&all(G::LEVEL::HOUSE,{8,16},1,128)&&
 all(G::LEVEL::MANSION,{8,16},128,128)&&all(G::LEVEL::MANSION,{16,8},128,128)?0:1;
}
