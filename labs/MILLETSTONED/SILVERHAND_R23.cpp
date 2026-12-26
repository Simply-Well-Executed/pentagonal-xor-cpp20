// SPDX-License-Identifier: 0BSD
#include "ELECTROTHERMAL_CUSTODY_R23.hpp"
namespace L=milletstoned::lot34;
namespace C=L::custody;
namespace F=milletstoned::lot22;
namespace M=milletstoned::lot18;
int main(){
 C::Record e{};e.frame.generation=1;e.frame.tests.bytes[0]=1;
 auto& f=e.frame.frame;
 if(!milletstoned::lot32::pitch({3,4},f.angular_pitch))return 1;
 f.modulation=8;f.symbol=3;
 if(!milletstoned::lot30::encode(8,3,f.phase))return 2;
 milletstoned::lot31::Child children[5]{};
 for(unsigned j=0;j<5;++j){
 F::Head p[5]{},q[5]{};
 for(unsigned i=0;i<5;++i){p[i]={i+1,F::Polarity::p,true,1};q[i]={i+1,F::Polarity::q,true,-2};}
 children[j].id=j+1;f.bond[j]=milletstoned::lot32::BONDS[j];
 if(!F::fuse(p,q,children[j].model))return 3;
 }
 if(!milletstoned::lot31::fuse(children,f.hydro))return 4;
 auto& r=e.request;r.voltage={{1,1000}};r.duration={{2,1}};
 r.thermal={{{400,1},{1,1000},{1,100}},{{200,1},{1,1000},{1,100}},{1,40}};
 L::Result z{};
 if(!L::calculate(f.bond,r,z)||!milletstoned::lot26::equal(z.current.amperes,{50,1})||
 !milletstoned::lot26::equal(z.power.watts,{1,20})||!milletstoned::lot26::equal(z.heat.joules,{1,10})||
 !milletstoned::lot26::equal(z.steady_rise.kelvin,{1,200}))return 5;
 auto bad=r;bad.topology=L::Topology::parallel;if(L::calculate(f.bond,bad,z))return 6;
 L::Duration tau{};L::Energy stored{};
 if(!L::rc({{1,50000}},{{5,1}},tau)||!milletstoned::lot26::equal(tau.seconds,{1,10000})||
 !L::stored({{5,1}},{{2,1}},stored)||!milletstoned::lot26::equal(stored.joules,{10,1}))return 7;
 C::Wire w{};C::Record out{};
 if(!C::encode(e,w)||!C::decode(w,out))return 8;
 for(unsigned i=0;i<C::SIZE;++i){
 if(C::recover(w,w.bytes,i,out)!=milletstoned::lot32::custody::Recovery::partial)return 9;
 auto corrupt=w;corrupt.bytes[i]^=1;
 if(C::recover(w,corrupt.bytes,C::SIZE,out)!=milletstoned::lot32::custody::Recovery::invalid)return 10;
 }
 if(C::recover(w,w.bytes,C::SIZE,out)!=milletstoned::lot32::custody::Recovery::verified)return 11;
 auto next=e;next.frame.generation=2;next.frame.previous=C::seal(w);C::Wire nw{};
 if(!C::encode(next,nw)||!C::linked(w,next.frame.previous,nw))return 12;
 auto wrong=next.frame.previous;wrong.bytes[0]^=1;
 if(C::linked(w,wrong,nw))return 13;
 return 0;
}
