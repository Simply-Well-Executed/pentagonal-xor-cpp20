// SPDX-License-Identifier: 0BSD
#include "../shared/SILVERLINE_ONE_LOT.hpp"
namespace L=GLONASS::SILVERLINE::ONE_LOT;
namespace P=L::P;
constexpr bool fixture(){
 P::MAP<L::N> m{};
 if(!L::layout(m)||m.extent!=36||!P::valid(m))return false;
 for(unsigned i=0;i<=L::N;++i){
  GLONASS::PARTITION::ADDRESS a{};P::U back=0;unsigned index=99;
  if(!P::route(m,i,a)||a.part!=i||a.local||
     !P::restore(m,a,back)||back!=i||
     !L::lookup(L::roster[i].pr,L::roster[i].lot,index)||index!=i)return false;
 }
 P::MAP<3> v{};const P::U sizes[]={0,3,0,5};
 if(!P::build<3>(sizes,v)||v.extent!=8)return false;
 GLONASS::PARTITION::ADDRESS a{};P::U back=99;
 if(!P::route(v,3,a)||a.part!=3||a.local!=0||!P::restore(v,a,back)||back!=3)return false;
 if(P::route(v,8,a)||P::restore(v,{2,0},back))return false;
 auto bad=v;bad.part[2].begin++;
 if(P::valid(bad))return false;
 const P::U overflow[]={~P::U(0),1,0,0};
 if(P::build<3>(overflow,v)||v.extent!=8)return false;
 P::RECORD records[2]={{451,0,P::STATE::VERIFIED,1},{451,1,P::STATE::HOLD,0}};
 if(P::qualification<1>(records).status!=P::B::STATUS::HOLD)return false;
 records[1]={451,0,P::STATE::VERIFIED,2};
 if(P::qualification<1>(records).status!=P::B::STATUS::INVALID)return false;
 records[1]={451,1,P::STATE::VERIFIED,0};
 if(P::qualification<1>(records).status!=P::B::STATUS::INVALID)return false;
 records[1].receipt=2;
 const auto r=P::qualification<1>(records);
 return r.status==P::B::STATUS::READY&&r.value;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
