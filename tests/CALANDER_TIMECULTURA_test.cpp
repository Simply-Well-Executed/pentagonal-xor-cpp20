// SPDX-License-Identifier: 0BSD
#include "../shared/CALANDER_TIMECULTURA.hpp"
namespace A=GLONASS::CALANDER;
namespace M=A::ACTIVITY;
namespace X=A::X;
namespace R=M::R;
struct Verify {
 bool allow{};
 bool verify(const M::PROFILE<4>& p,A::CONFIG c)const noexcept{
  return allow&&p.context.authorization==17&&p.context.subject==21&&c.revision==11;
 }
};
int main(){
 M::PROFILE<4> p{};
 p.context={{{{1,2,3,4},5,6,X::ROLE::OBSERVATION},
 {7,8,9,X::SCALE::LOGICAL_ELAPSED},{86400,0},true},21,22,23,17,M::PURPOSE::OBSERVATION};
 A::CONFIG c{10,11,9,3};M::REPORT<4> r{};
 // Synthetic partition: 8h sleep, 8h employment, 2h family,
 // 2h personal care, 4h discretionary. Not a recommended schedule.
 for(unsigned i=0;i<M::SLOTS;++i){
  unsigned j=i<96?0:i<192?1:i<216?2:i<240?3:4;
  if(R::make(false,1,12,p.hours[i][j])!=R::STATE::EXACT)return 1;
 }
 if(M::inspect(p,c,Verify{false},r)!=M::STATUS::HOLD||r.context.subject)return 2;
 if(M::inspect(p,c,Verify{true},r)!=M::STATUS::EXACT)return 3;
 const unsigned h[]={8,8,2,2,4};
 for(unsigned i=0;i<5;++i){
  M::Q<4> expected{};int cmp=0;
  if(R::make(false,h[i],1,expected)!=R::STATE::EXACT||
   !M::A::L::compare(r.allocation.hours[i],expected,cmp)||cmp)return 4;
 }
 M::EQUIVALENTS<4> e{};
 if(M::equivalents(r,A::period(c,A::D::KIND::ISLAND),e)!=M::STATUS::EXACT)return 5;
 M::Q<4> expected{};int cmp=0;
 if(R::make(false,256,1,expected)!=R::STATE::EXACT||
 !M::A::L::compare(e.days[0],expected,cmp)||cmp)return 6;
 p.hours[0][1]=p.hours[0][0];
 if(M::inspect(p,c,Verify{true},r)!=M::STATUS::REJECTED||r.context.subject!=21)return 7;
 p.hours[0][1]={};p.context.authorization=0;
 if(M::inspect(p,c,Verify{true},r)!=M::STATUS::HOLD)return 8;
 p.context.authorization=17;p.context.day.elapsed.femtoseconds=1;
 if(M::inspect(p,c,Verify{true},r)!=M::STATUS::REJECTED)return 9;
 auto wrong=A::period(c,A::D::KIND::ISLAND);wrong.protocol++;
 if(M::equivalents(r,wrong,e)!=M::STATUS::INCOMPARABLE)return 10;
 return M::COMPULSORY_SCHEDULING||!M::RELEASE_HOLD?11:0;
}
