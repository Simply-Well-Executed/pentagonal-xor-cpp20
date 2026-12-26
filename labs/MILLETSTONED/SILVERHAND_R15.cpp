// SPDX-License-Identifier: 0BSD
#include "THERMITE_CUSTODY_R15.hpp"
namespace L=milletstoned::lot26;
namespace T=milletstoned::lot25;
namespace M=milletstoned::lot18;
int main(){
 L::U x=7;if(L::product(~0ULL,2,x)||x!=7)return 1;
 for(L::U a=0;a<64;++a)for(L::U b=0;b<64;++b)if(!L::product(a,b,x)||x!=a*b)return 2;
 for(L::U a=0;a<16;++a)for(L::U b=1;b<16;++b)for(L::U c=0;c<16;++c)for(L::U d=1;d<16;++d){
 int k=0;const int expected=a*d<c*b?-1:a*d>c*b?1:0;
 if(!L::compare({a,b},{c,d},k)||k!=expected)return 3;
 }
 T::F::Model m{};if(!T::fuse(m))return 4;
 T::Request r{T::Mode::refrigerator,300000,600000,50,100,50};
 T::Result z{};L::Entropy e{};
 if(!L::calculate(m,r,z)||!L::entropy(r,e)||e.negative||e.magnitude.n||e.magnitude.d!=1)return 5;
 auto bad=r;bad.cold_mj=60;bad.work_mj=40;
 if(!L::entropy(bad,e)||!e.negative||L::calculate(m,bad,z))return 6;
 L::Property p{};if(!L::lookup(L::SYNTHETIC_TABLE,300000,101325,L::Phase::liquid,p)||
 L::lookup(L::SYNTHETIC_TABLE,305000,101325,L::Phase::liquid,p))return 7;
 L::Transfer t{310000,300000,1000,1000};
 if(!L::heat_allowed(t,10000)||L::heat_allowed(t,10001))return 8;
 T::Request candidates[]={ {T::Mode::refrigerator,300000,600000,50,110,60},r,bad };
 L::Selection s{};if(!L::select(m,candidates,s)||s.index!=1)return 9;
 L::Receipt receipt{};receipt.generation=1;receipt.tests.bytes[0]=1;
 if(!L::candidate(m,r,z,receipt.candidate))return 10;
 M::B wire[144]{};if(!L::encode(receipt,wire)||!L::verify(receipt,wire,144))return 11;
 for(unsigned i=0;i<144;++i){if(L::verify(receipt,wire,i))return 12;wire[i]^=1;if(L::verify(receipt,wire,144))return 13;wire[i]^=1;}
 auto next=receipt;next.generation=2;for(unsigned i=0;i<32;++i)next.previous.bytes[i]=wire[112+i];
 if(!L::linked(receipt,next))return 14;
 next.previous.bytes[0]^=1;if(L::linked(receipt,next))return 15;
 return 0;
}
