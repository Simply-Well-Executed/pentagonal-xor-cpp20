// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_PIPELINE_LOT17.hpp"
namespace S=GLONASS::PIPELINE::LOT17;
namespace L=GLONASS::PIPELINE::LOT16;
constexpr bool ORACLE() noexcept {
 constexpr L::POINT expected[4]={{3,4,5},{-4,3,5},{-3,-4,5},{4,-3,5}};
 constexpr unsigned next[4]={1,2,3,0};
 constexpr L::CUSTODY id{11,12,13,14,15,16};
 for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j){
  S::STATE s{{id,expected[i]},i,j};
  auto r=S::SENTOGON(s);
  if(!r.bond)return false;
  const S::PATH paths[2]={r.msh,r.rsh};
  for(unsigned k=0;k<2;++k){
   const auto& a=paths[k].second.after;
   if(a.phase!=next[i]||a.pc!=next[j]||
      !L::SAME(a.record.point,expected[next[i]])||
      !L::SAME(a.record.custody,id))return false;
  }
  auto forged=r.msh;forged.first.after.pc=next[j];
  if(S::SENTOGON(s,forged,r.rsh).bond)return false;
  forged=r.msh;forged.first.op=S::OP::JMP;
  if(S::SENTOGON(s,forged,r.rsh).bond)return false;
  forged=r.msh;forged.second.before.record.custody.revision++;
  if(S::SENTOGON(s,forged,r.rsh).bond)return false;
  forged=r.msh;forged.second.after.record.point.z++;
  if(S::SENTOGON(s,forged,r.rsh).bond)return false;
 }
 return true;
}
constexpr bool BOUNDARY() noexcept {
 S::STATE s{{{1,2,3,4,5,6},{-1000000,1000000,-1000000}},3,3};
 auto r=S::SENTOGON(s);
 if(!r.bond||!L::SAME(r.msh.second.after.record.point,{-1000000,-1000000,-1000000})||
 r.msh.second.after.phase||r.msh.second.after.pc)return false;
 if(!S::SHADOW(s))return false;
 s.record.point.x=-1000001;
 if(S::SHADOW(s)||S::SENTOGON(s).bond)return false;
 s.record.point={0,0,0};s.pc=4;
 if(S::SHADOW(s)||S::SENTOGON(s).bond)return false;
 s.pc=0;s.record.custody.source=0;
 return !S::SHADOW(s)&&!S::SENTOGON(s).bond;
}
static_assert(ORACLE());static_assert(BOUNDARY());
int main(){return ORACLE()&&BOUNDARY()&&S::FIXTURES()?0:1;}
