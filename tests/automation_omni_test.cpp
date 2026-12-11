// SPDX-License-Identifier: 0BSD
#include "../shared/AUTOMATION_OMNI.hpp"
namespace O=GLONASS::AUTOMATION::OMNI_PYRAMID;
constexpr bool fixture(){
 if(!O::fixtures())return false;
 for(unsigned r=0;r<2;++r){
  O::OMNI o{};for(unsigned i=0;i<4;++i)o.side[i]=O::build({i,r!=0});
  for(unsigned m=0;m<18;++m){
   O::BOOLEANSTAR g{};g.op=static_cast<O::S::OP>(m);
   for(unsigned pattern=0;pattern<16;++pattern){
    bool expected=true;
    for(unsigned i=0;i<4;++i){
     const bool v=(pattern&(1u<<i))!=0;g.operand[i]={g.op,v,true};
     auto q=O::S::evaluate(g.op,expected,v);if(q.status!=O::S::STATUS::READY)return false;expected=q.value;
    }
    auto actual=O::evaluate(o,r!=0,g);
    if(actual.status!=O::S::STATUS::READY||actual.value!=expected)return false;
   }
  }
  O::BOOLEANSTAR g{};g.op=O::S::OP::QUAREN;for(auto& s:g.operand)s={g.op,true,true};
  if(O::evaluate(o,r!=0,g).status!=O::S::STATUS::HOLD)return false;
 }
 for(unsigned d=1;d<=5;++d){O::QUASERISIS::RECORD record{};
 if(O::QUASERISIS::build(d,1,1,record)!=O::Q::STATUS::EXACT||record.mesh.dim!=d)return false;}
 return true;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
