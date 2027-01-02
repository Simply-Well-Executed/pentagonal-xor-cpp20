// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_FAECALCULATOR_PI_BOUNDS.hpp"
namespace P=PRINTEXAS::FAECALCULATOR::PI_BOUNDS;
// Independent identity atan(1/2)+atan(1/3)=pi/4.
// Different denominator recurrence, odd/even partial sums, integer grid.
constexpr P::INTERVAL oracle(unsigned q,unsigned pairs){
 P::S lower=0,upper=0;P::U power=q;
 for(unsigned i=0;i<2*pairs;++i){
  P::U d=power*(2ULL*i+1),t=P::SCALE/d;
  P::S l=static_cast<P::S>(t),h=l+P::S(P::SCALE%d!=0);
  if(i%2){lower-=h;upper-=l;}else{lower+=l;upper+=h;}
  power*=q*q;
 }
 return {lower,upper+static_cast<P::S>(P::SCALE/(power*(4ULL*pairs+1))+1)};
}
constexpr bool check(){
 P::INTERVAL old{0,4*static_cast<P::S>(P::SCALE)},b{};
 for(unsigned i=1;i<=9;++i){
  if(!P::bound(i,b)||b.lo<old.lo||b.hi>old.hi||b.lo>b.hi)return false;
  old=b;
 }
 auto a=oracle(2,10),c=oracle(3,7);
 P::S lo=4*(a.lo+c.lo),hi=4*(a.hi+c.hi);
 if(b.lo>hi||b.hi<lo||b.hi-b.lo>250)return false;
 if(b.lo!=3141592653536LL||b.hi!=3141592653664LL)return false;
 // Known coarse independent rational enclosure 333/106 < pi < 355/113.
 if(b.lo*106<=333*static_cast<P::S>(P::SCALE)||b.hi*113>=355*static_cast<P::S>(P::SCALE))return false;
 if(P::bound(0,b)||P::bound(10,b)||b.lo!=old.lo||b.hi!=old.hi)return false;
 return true;
}
static_assert(check());
int main(){return check()?0:1;}
