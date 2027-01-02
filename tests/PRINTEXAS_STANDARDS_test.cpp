// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_STANDARDS_GEOMETRIC_PI.hpp"
namespace T=PRINTEXAS::STANDARDS;
// Independent pi identity: pi/4=atan(1/2)+atan(1/3).
// Even partial sums are lower bounds; next positive term bounds error.
constexpr T::INTERVAL oracle(T::U q,unsigned pairs){
 T::S lo=0,hi=0;T::U power=q;
 for(unsigned i=0;i<2*pairs;++i){
  const T::U d=power*(2ULL*i+1),f=T::SCALE/d;
  const T::S a=T::S(f),b=a+T::S(T::SCALE%d!=0);
  if(i%2){lo-=b;hi-=a;}else{lo+=a;hi+=b;}
  power*=q*q;
 }
 return {lo,hi+T::S(T::SCALE/(power*(4ULL*pairs+1))+1)};
}
constexpr bool topology(){
 unsigned incidence[6]{};
 for(unsigned i=0;i<5;++i){
  const auto& f=T::FACES[i];
  if(unsigned(f.id)!=i||f.a!=i||f.b!=(i+1)%5||f.apex!=5)return false;
  ++incidence[f.a];++incidence[f.b];++incidence[f.apex];
 }
 for(unsigned i=0;i<5;++i)if(incidence[i]!=2)return false;
 return incidence[5]==5;
}
constexpr bool checks(){
 namespace G=T::GEOMETRIC_PI;
 if(!topology())return false;
 G::RANGE g{},prior{0,4*G::GRID};
 for(unsigned i=0;i<=10;++i){
  if(!G::enclosure(i,g)||g.lo<prior.lo||g.hi>prior.hi||g.lo>g.hi)return false;
  prior=g;
 }
 if(g.lo!=3141588992ULL||g.hi!=3141597184ULL||G::enclosure(11,g))return false;
 T::INTERVAL reconciled{};
 if(!G::reconcile(10,192,reconciled)||G::reconcile(10,191,reconciled))return false;
 T::ALLOCATION a{};
 if(!T::garden(2097152,a)||a.built!=393216||a.house_parcel_garden!=131072||a.outer_garden!=1572864)return false;
 if(T::garden(15,a)||a.built!=393216)return false;
 T::SCAN s{};
 for(unsigned i=0;i<9;++i)if(!T::arcasanning(i,s)||s.norm_squared!=(i<6?1u:2u))return false;
 if(s.direction.x!=0||s.direction.y!=-1||s.direction.z!=-1||s.screen_x!=-55||s.screen_y!=115)return false;
 if(T::arcasanning(9,s)||s.screen_x!=-55)return false;
 T::INTERVAL p{};
 if(!T::pi_bound(192,p)||p.lo!=314159265358979220LL||p.hi!=314159265358979412LL)return false;
 auto x=oracle(2,13),y=oracle(3,8);
 if(p.lo>4*(x.hi+y.hi)||p.hi<4*(x.lo+y.lo))return false;
 if(T::pi_bound(191,p)||p.lo!=314159265358979220LL||T::pi_bound(0,p))return false;
 T::WATER w{};
 if(!T::water_balance({4,2,0},2,w)||w.h2||w.o2||w.h2o!=4)return false;
 if(T::water_balance({4,1,0},2,w)||w.h2o!=4)return false;
 if(T::water_balance({2,1,~T::U{0}},1,w)||w.h2o!=4)return false;
 return true;
}
static_assert(checks());
int main(){
 if(!checks())return 1;
 // Independent atom counts on a bounded abstract integer domain.
 for(T::U h=0;h<=16;++h)for(T::U o=0;o<=16;++o)for(T::U e=0;e<=16;++e){
  T::WATER out{9,9,9};
  bool expected=e<=h/2&&e<=o;
  if(T::water_balance({h,o,3},e,out)!=expected)return 2;
  if(expected&&(2*out.h2+2*out.h2o!=2*h+6||2*out.o2+out.h2o!=2*o+3))return 3;
  if(!expected&&(out.h2!=9||out.o2!=9||out.h2o!=9))return 4;
 }
 return 0;
}
