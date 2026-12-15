// SPDX-License-Identifier: 0BSD
#include "../shared/BITTPARING.hpp"
namespace P=GLONASS::BITTPARING;
constexpr bool fixtures(){
 for(unsigned n=0;n<=4;++n)
  for(P::U a=0;a<=P::mask(n);++a)
   for(P::U b=0;b<=P::mask(n);++b){
    P::Byte frame[9]{};P::U written=0,x=99,y=99;
    if(!P::encode(a,b,n,frame,9,written)||
       written!=P::extent(n)||!P::decode(frame,written,x,y)||x!=a||y!=b)return false;
   }
 P::U a=0,b=0,p=0,w=99;
 if(!P::pair(0xffffffffULL,0xffffffffULL,32,p)||p!=~P::U(0)||
    !P::unpair(p,32,a,b)||a!=0xffffffffULL||b!=a)return false;
 P::Byte frame[9]{1,4};
 if(P::decode(frame,2,a,b)||P::decode(frame,3,a,b)||
    P::decode(nullptr,2,a,b)||P::unpair(0,1,a,a)||
    P::encode(2,0,1,frame,9,w)||P::encode(1,0,1,frame,1,w)||w!=99)return false;
 if(!P::encode(1,2,2,frame,9,w)||frame[1]!=9)return false;
 if(P::extent(32)!=9||P::extent(33)!=0||!P::RELEASE_HOLD)return false;
 return true;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
