// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_PIPELINE_LOT18.hpp"
namespace R=GLONASS::PIPELINE::LOT18;
namespace L=GLONASS::PIPELINE::LOT16;
constexpr bool ORACLE() noexcept {
 const R::RIGGING seed{{{{1,2,3,4,5,6},{10,20,30}}},{0,0},{2},
 {{7,8,9,4,5,6},{1,-2,3}},10,true};
 constexpr L::I offset[3]={-1,0,1};
 constexpr L::I hookx[3]={9,10,11},hooky[3]={19,20,21},hookz[3]={29,28,27};
 for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j)for(unsigned k=0;k<3;++k){
  auto t=R::MOVE(seed,{offset[i],offset[j],offset[k]},11);
  if(!t.valid||!R::VERIFY(t))return false;
  auto v=R::PROJECT(t.after);
  if(!v.valid||v.hook.x!=hookx[i]||v.hook.y!=hooky[j]||v.hook.z!=hookz[k]||
    v.object.x!=hookx[i]+1||v.object.y!=hooky[j]-2||v.object.z!=hookz[k]+3)return false;
  auto back=R::REVERSE(t,t.after,12);
  auto expected=seed;expected.revision=12;
  if(!back.valid||!R::SAME(back.after,expected)||!R::VERIFY(back))return false;
  auto forged=t;forged.after.attachment.custody.identity++;
  if(R::VERIFY(forged)||R::REVERSE(forged,forged.after,12).valid)return false;
  auto stale=t.after;stale.revision=12;
  if(R::REVERSE(t,stale,13).valid)return false;
 }
 return true;
}
constexpr bool BOUNDARY() noexcept {
 R::RIGGING s{{{{1,2,3,4,5,6},{0,0,0}}},{0,0},{0},
 {{7,8,9,4,5,6},{0,0,0}},1,true};
 auto t=R::MOVE(s,{1000000,-1000000,1000000},2);
 if(!t.valid||!L::SAME(R::PROJECT(t.after).object,{1000000,-1000000,-1000000}))return false;
 if(R::MOVE(t.after,{1,0,0},3).valid||R::MOVE(s,{0,0,-1},2).valid||
 R::MOVE(s,{0,0,0},1).valid||R::MOVE(s,{1000001,0,0},2).valid)return false;
 s.attachment.point={1,0,0};
 if(R::MOVE(s,{1000000,0,0},2).valid)return false;
 s.attachment.custody.frame=99;
 if(R::PROJECT(s).valid)return false;
 s.attachment.custody=s.crane.anchor.custody;
 if(R::PROJECT(s).valid)return false;
 s.attachment.custody={7,8,9,4,5,6};s.revision=~R::U{0};
 return !R::MOVE(s,{0,0,0},0).valid;
}
static_assert(ORACLE());static_assert(BOUNDARY());
int main(){return ORACLE()&&BOUNDARY()&&R::FIXTURES()?0:1;}
