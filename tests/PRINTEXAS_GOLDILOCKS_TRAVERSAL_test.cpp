// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS_GOLDILOCKS_TRAVERSAL.hpp"
namespace G=PRINTEXAS::GOLDILOCKS;namespace T=G::TRAVERSAL;
static_assert(G::ROOMS==128);
static_assert(G::capacity(G::LEVEL::FLAT)==128);
static_assert(G::capacity(G::LEVEL::HOUSE)==16384);
static_assert(G::capacity(G::LEVEL::MANSION)==2097152);
// Independent nested-loop odometer (no division/modulo coordinate oracle).
bool full(G::LEVEL level,unsigned floors,unsigned wings){
 T::CURSOR c{};T::BATCH b{};const unsigned end=128*floors*wings;
 if(!T::start(level,0,end,c))return false;
 unsigned room=0,floor=0,wing=0,index=0;
 while(index<end){
  if(T::step(c,127,b)!=G::STATUS::ACCEPTED||b.first!=index||!b.count||b.count>127)return false;
  for(unsigned i=0;i<b.count;++i){
   const auto& v=b.coordinates[i];unsigned back=~0u;
   if(v.room!=room||v.floor!=floor||v.wing!=wing||v.serial||v.source||v.revision||v.length||v.kind||v.seal||
    !G::ordinal(level,v,back)||back!=index)return false;
   ++index;if(++room==128){room=0;if(++floor==floors){floor=0;++wing;}}
  }
 }
 return wing==wings&&c.next==end&&T::step(c,1,b)==G::STATUS::EMPTY;
}
constexpr bool boundaries(){
 T::CURSOR c{};T::BATCH b{};
 if(!T::start(G::LEVEL::MANSION,16383,16385,c)||T::step(c,128,b)!=G::STATUS::ACCEPTED||
  b.count!=2||b.coordinates[0].room!=127||b.coordinates[0].floor!=127||
  b.coordinates[1].wing!=1||b.coordinates[1].room||b.coordinates[1].floor)return false;
 if(T::step(c,1,b)!=G::STATUS::EMPTY||b.count!=2)return false;
 if(T::start(G::LEVEL::FLAT,0,129,c)||T::start(G::LEVEL::HOUSE,2,1,c)||c.next!=16385)return false;
 if(T::step(c,129,b)!=G::STATUS::CONTRADICTED||b.count!=2)return false;
 return true;
}
static_assert(boundaries());
int main(){return full(G::LEVEL::FLAT,1,1)&&full(G::LEVEL::HOUSE,128,1)&&full(G::LEVEL::MANSION,128,128)?0:1;}
