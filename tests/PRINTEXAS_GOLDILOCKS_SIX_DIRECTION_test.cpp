// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_GOLDILOCKS_SIX_DIRECTION.hpp"
namespace G=PRINTEXAS::GOLDILOCKS;namespace S=G::SIX_DIRECTION;
// Independent odometer: count coordinates without production division.
bool verify(G::LEVEL level,unsigned floors,unsigned wings){
 const unsigned dims[]={128,floors,wings};
 S::CURSOR c{};S::BATCH batch{};
 if(!S::start(level,c))return false;
 unsigned pass=0,v[3]{},visit=0,total=0;
 while(pass<6){
  if(S::step(c,127,batch)!=G::STATUS::ACCEPTED||!batch.count||batch.count>127)return false;
  for(unsigned i=0;i<batch.count;++i){
   if(pass>=6)return false;
   const unsigned a=pass/2,b=(a+1)%3,d=(a+2)%3;
   unsigned expected[]={v[0],v[1],v[2]};if(pass%2)expected[a]=dims[a]-1-expected[a];
   const auto& w=batch.visits[i];unsigned back=~0u;
   if(unsigned(w.pass)!=pass||w.visit!=visit||w.address.room!=expected[0]||w.address.floor!=expected[1]||
    w.address.wing!=expected[2]||w.canonical!=expected[0]+128*expected[1]+16384*expected[2]||
    !S::inverse(level,w.pass,w.address,back)||back!=visit)return false;
   ++total;++visit;
   if(++v[a]==dims[a]){v[a]=0;if(++v[b]==dims[b]){v[b]=0;if(++v[d]==dims[d]){v[d]=0;visit=0;++pass;}}}
  }
 }
 return total==6*128*floors*wings&&c.pass==6&&!c.next&&S::step(c,1,batch)==G::STATUS::EMPTY;
}
constexpr bool boundary(){
 S::VISIT w{};unsigned back=99;
 if(!S::at(G::LEVEL::MANSION,S::PASS::WING_MINUS,0,w)||w.address.wing!=127||w.canonical!=2080768)return false;
 if(!S::inverse(G::LEVEL::MANSION,w.pass,w.address,back)||back)return false;
 if(S::at(G::LEVEL::HOUSE,static_cast<S::PASS>(6),0,w)||w.canonical!=2080768)return false;
 S::CURSOR c{};S::BATCH b{};
 if(!S::start(G::LEVEL::FLAT,c)||S::step(c,127,b)!=G::STATUS::ACCEPTED||
 S::step(c,2,b)!=G::STATUS::ACCEPTED||b.visits[0].visit!=127||b.visits[1].pass!=S::PASS::ROOM_MINUS||
 b.visits[0].canonical!=127||b.visits[1].canonical!=127)return false;
 return S::step(c,0,b)==G::STATUS::CONTRADICTED&&b.count==2;
}
static_assert(boundary());
int main(){return verify(G::LEVEL::FLAT,1,1)&&verify(G::LEVEL::HOUSE,128,1)&&verify(G::LEVEL::MANSION,128,128)?0:1;}
