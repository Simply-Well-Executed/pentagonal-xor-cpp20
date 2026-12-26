// SPDX-License-Identifier: 0BSD
#include "THERMITE_DIMENSIONS_R16.hpp"
#include "THERMITE_RECOVERY_R16.hpp"
namespace L=milletstoned::lot27;
namespace C=milletstoned::lot26;
namespace T=milletstoned::lot25;
namespace M=milletstoned::lot18;
int main(){
 T::Ratio a{},b{};
 for(unsigned i=0;i<100;++i){
 C::Transfer t{310000+i,300000,6337,1000};
 if(!L::heat(t,a)||!C::heat_bound(t,b)||!C::equal(a,b))return 1;
 }
 T::F::Model m{};if(!T::fuse(m))return 2;
 T::Request r{T::Mode::engine,300000,600000,50,100,50};
 T::Result z{};if(!C::calculate(m,r,z)||!L::boundary(r,z))return 3;
 C::Receipt prior{};prior.generation=1;prior.tests.bytes[0]=1;
 if(!C::candidate(m,r,z,prior.candidate))return 4;
 M::B wire[144]{};if(!C::encode(prior,wire))return 5;
 auto next=prior;next.generation=2;
 for(unsigned i=0;i<32;++i)next.previous.bytes[i]=wire[112+i];
 if(!C::encode(next,wire))return 6;
 C::Receipt out{};
 for(unsigned i=0;i<144;++i){
 if(L::prefix(next,wire,i)!=L::Recovery::partial||L::recover(prior,next,wire,i,m,r,z,out)||out.generation)return 7;
 wire[i]^=1;if(L::prefix(next,wire,144)!=L::Recovery::invalid)return 8;wire[i]^=1;
 }
 if(!L::recover(prior,next,wire,144,m,r,z,out)||out.generation!=2)return 9;
 next.previous.bytes[0]^=1;if(L::recover(prior,next,wire,144,m,r,z,out))return 10;
 return 0;
}
