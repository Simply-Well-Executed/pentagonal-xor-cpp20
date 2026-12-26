// SPDX-License-Identifier: 0BSD
#include "PHASESTAR_R19.hpp"
namespace L=milletstoned::lot30;
int main(){
 constexpr unsigned orders[]={2,4,8,16};
 for(auto m:orders){
 for(unsigned i=0;i<m;++i){
 L::Ratio r{};unsigned x=99;
 if(!L::encode(m,i,r)||!L::decode(m,r,x)||x!=i)return 1;
 for(unsigned p=0;p<m;++p){
 unsigned y=99,z=99;
 if(!L::differential(m,p,i,y)||y!=(p+i)%m||!L::recover(m,p,y,z)||z!=i)return 2;
 }}
 unsigned x=99;if(L::decode(m,{1,3},x)||x!=99||L::decode(m,{1,1},x)||L::decode(m,{0,0},x))return 3;
 }
 L::Clock c{0,10,false};
 if(!L::accept(c,0)||!L::accept(c,10)||L::accept(c,10)||L::accept(c,9)||L::accept(c,21)||!L::accept(c,20))return 4;
 return 0;
}
