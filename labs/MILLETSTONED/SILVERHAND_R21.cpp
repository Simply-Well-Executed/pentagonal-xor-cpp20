// SPDX-License-Identifier: 0BSD
#include "PENTAGONAL_XOR_R21.hpp"
namespace L=milletstoned::lot32;
namespace F=milletstoned::lot22;
static_assert(L::Substrate::extent_mm==150);
static_assert(L::resolve(1)==L::Signal::one&&L::resolve(5)==L::Signal::zero);
static_assert(L::resolve(2)==L::Signal::awaited&&L::resolve(3)==L::Signal::awaited&&L::resolve(4)==L::Signal::awaited);
static_assert(L::exclusive(L::Signal::awaited,L::Signal::zero)==L::Signal::awaited);
int main(){
 L::Ledger s{};
 for(unsigned i=0;i<1000;++i){
 if(!L::tick(s,i%5+1)||!L::witness(s))return 1;
 }
 if(L::tick(s,5)||s.total!=1000)return 2;
 L::Ratio a{};if(!L::utilization_accounting(s,a)||a.n!=1||a.d!=1)return 3;
 for(unsigned i=0;i<100;++i){
 L::U q=0;if(!L::round_odd({2*i+1,2},q)||q!=(i&1?i:i+1))return 4;
 }
 L::Frame f{};f.time=s;
 if(!L::pitch({6,8},f.angular_pitch)||f.angular_pitch.value.n!=3||f.angular_pitch.value.d!=4)return 5;
 milletstoned::lot31::Child c[5]{};
 for(unsigned j=0;j<5;++j){
 F::Head p[5]{},q[5]{};
 for(unsigned i=0;i<5;++i){p[i]={i+1,F::Polarity::p,true,1};q[i]={i+1,F::Polarity::q,true,2};}
 c[j].id=j+1;if(!F::fuse(p,q,c[j].model))return 6;
 f.bond[j]=L::BONDS[j];
 }
 if(!milletstoned::lot31::fuse(c,f.hydro))return 7;
 constexpr unsigned orders[]={2,4,8,16};
 for(auto m:orders)for(unsigned i=0;i<m;++i){
 f.modulation=m;f.symbol=i;
 if(!milletstoned::lot30::encode(m,i,f.phase)||!L::reconcile(f))return 8;
 }
 for(unsigned i=0;i<5;++i){auto bad=f;bad.bond[i]=3;if(L::reconcile(bad))return 9;}
 auto bad=f;bad.time.count[0]++;if(L::reconcile(bad))return 10;
 return 0;
}
