// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_HYPERNION.hpp"
namespace H=PRINTEXAS::HYPERNION;
constexpr H::STATION station(unsigned id){
 const H::U b=static_cast<H::U>(id)*10;
 return {id,{b+1,1,H::STATE::PASS},{b+2,1,H::STATE::PASS},
 {b+3,1,H::STATE::PASS},{b+4,1,H::STATE::PASS},
 {b+5,1,H::STATE::PASS},{b+6,1,H::STATE::PASS}};
}
constexpr bool fixture(){
 H::STATION s[5]{};
 for(unsigned i=0;i<5;++i)s[i]=station(i+1);
 H::MODEL m{};
 if(!H::compose(s,1,m)||!H::ready(m))return false;
 for(unsigned i=0;i<5;++i){
  const auto old=s[i];
  s[i].q.state=H::STATE::UNKNOWN;
  if(H::compose(s,2,m)||m.generation!=1)return false;
  s[i]=old;s[i].p.state=H::STATE::FAIL;
  if(H::compose(s,2,m)||m.generation!=1)return false;
  s[i]=old;s[i].pq.source=s[i].p.source;
  if(H::compose(s,2,m)||m.generation!=1)return false;
  s[i]=old;s[i].qqpps.revision=2;
  if(H::compose(s,2,m)||m.generation!=1)return false;
  s[i]=old;s[i].pp.state=H::STATE::UNKNOWN;
  if(H::compose(s,2,m)||m.generation!=1)return false;
  s[i]=old;s[i].qq.state=H::STATE::FAIL;
  if(H::compose(s,2,m)||m.generation!=1)return false;
  s[i]=old;
 }
 s[4].id=4;
 return !H::compose(s,2,m)&&H::ready(m)&&m.generation==1&&H::RELEASE_HOLD;
}
static_assert(fixture());
static_assert(H::MATRIX[0]==H::CELL::INT&&H::MATRIX[8]==H::CELL::TREASURE);
int main(){return fixture()?0:1;}
