// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_DRAVENSONGRIDGE.hpp"
namespace R=GLONASS::DRAVENSONGRIDGE;
using G=R::GEOMETRY;
constexpr bool SAME(R::RATIJEWLA a,R::RATIJEWLA b) noexcept {
 return a.base==b.base&&a.stage==b.stage&&a.exponent==b.exponent&&a.inverse==b.inverse;
}
constexpr bool SWEEP() noexcept {
 R::RATIJEWLA r{},direct{};
 for(unsigned i=1;i<=19;++i){
  if(!R::GOLDSEALING(i,direct)||!SAME(r,direct)||!R::RECONCILE({r}))return false;
  if(i<19&&!R::GOLDFOLD(r))return false;
 }
 if(R::GOLDFOLD(r)||!SAME(r,R::RIDGE()))return false;
 for(unsigned i=19;i>1;--i){
  if(!R::UNFOLD(r)||!R::GOLDSEALING(i-1,direct)||!SAME(r,direct))return false;
 }
 return !R::UNFOLD(r)&&SAME(r,{});
}
static_assert(SWEEP());
int main(){
 if(!SWEEP()||!G::VALID()||G::SIX_VOLUME()!=8)return 1;
 R::RATIJEWLA r=R::RIDGE();
 if(R::GOLDSEALING(0,r)||R::GOLDSEALING(20,r)||!SAME(r,R::RIDGE()))return 2;
 r.exponent^=1;if(R::GOLDFOLD(r)||R::UNFOLD(r)||R::RECONCILE({r}))return 3;
 r=R::RIDGE();r.inverse=false;if(R::VALID(r))return 4;
 r=R::RIDGE();r.base=13;if(R::VALID(r))return 5;
 unsigned triangles[5]{};
 for(auto t:G::TRIANGLES){
  if(t.face>=5||t.a>=5||t.b>=5||t.c>=5||t.a==t.b||t.b==t.c||t.a==t.c)return 6;
  ++triangles[t.face];
 }
 if(triangles[0]!=2)return 7;
 for(unsigned i=1;i<5;++i)if(triangles[i]!=1)return 8;
 return 0;
}
