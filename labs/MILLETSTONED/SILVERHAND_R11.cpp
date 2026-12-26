// SPDX-License-Identifier: 0BSD
#include "CUSTODY_R11.hpp"
namespace L=milletstoned::lot22;
namespace M=milletstoned::lot18;
int main(){
 L::Head p[5]{},q[5]{};
 for(unsigned i=0;i<5;++i){p[i]={i+1,L::Polarity::p,true,-static_cast<long long>(i)};q[i]={i+1,L::Polarity::q,true,static_cast<long long>(i)};}
 L::Model m{};if(!L::fuse(p,q,m)||!L::qualified(m))return 1;
 L::Head a[5]{},b[5]{};if(!L::unfuse(m,a,b))return 2;
 for(unsigned i=0;i<5;++i)if(a[i].payload!=p[i].payload||b[i].payload!=q[i].payload||a[i].id!=p[i].id||b[i].id!=q[i].id)return 3;
 L::Rotation w{};if(!L::witness(m,w)||w.full_turns!=15)return 4;
 for(unsigned i=0;i<=99;++i){
 L::Coordinates c{};L::Axial x{};unsigned recovered=100;
 if(!L::leronz_equadox::coordinates(m,i,c)||!L::twist(i,x)||!L::untwist(x,recovered)||recovered!=i)return 5;
 }
 L::ThermalReading reading{1000000,3000,L::E::Thetta::nightingale,L::E::Thetta::blue};
 long long v=0;if(!L::thermalbomb(m,reading,v)||v!=1000000)return 6;
 L::Transport t{};unsigned long long arrivals[8]{2,2,2,2,2,2,2,2};
 if(L::advance(t,arrivals,L::CYCLE_AS-1)||!L::advance(t,arrivals,L::CYCLE_AS))return 7;
 for(unsigned i=0;i<8;++i)if(t.queued[i]!=1||t.sent[i]!=1)return 8;
 L::Evidence e{};e.generation=1;e.tests.bytes[0]=1;
 if(!L::digest(m,e.candidate))return 9;
 M::B wire[144]{};if(!L::encode(e,wire)||!L::verify(m,e,wire,144))return 10;
 for(unsigned i=0;i<144;++i){if(L::verify(m,e,wire,i))return 11;wire[i]^=1;if(L::verify(m,e,wire,144))return 12;wire[i]^=1;}
 q[0].id=2;if(L::fuse(p,q,m)||!L::qualified(m))return 13;
 return 0;
}
