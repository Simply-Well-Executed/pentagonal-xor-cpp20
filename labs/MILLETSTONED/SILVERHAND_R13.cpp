// SPDX-License-Identifier: 0BSD
#include "EVAPORATIVE_HOMEOSTASIS_R13.hpp"
namespace L=milletstoned::lot24;
namespace F=milletstoned::lot22;
int main(){
 F::Head p[5]{},q[5]{};
 for(unsigned i=0;i<5;++i){p[i]={i+1,F::Polarity::p,true,0};q[i]={i+1,F::Polarity::q,true,0};}
 F::Model m{};if(!F::fuse(p,q,m))return 1;
 L::State s{};s.water.air_mg=100;s.water.reservoir_mg=20;s.water.collected_mg=30;
 L::Request r{10,5,100,1000,3000,3000,7000,308150,295150,300150,306150,10,1000,true};
 L::State z{};if(!L::calci(s,r,z)||!L::calcu(s,r,z)||!L::cycle(m,r,s))return 2;
 if(s.water.air_mg!=105||s.water.reservoir_mg!=25||s.water.collected_mg!=20||s.latent_mj!=12250||s.fan_mj!=100)return 3;
 const auto prior=s;r.now_as=6000;r.outlet_mk=294150;
 if(L::cycle(m,r,s)||s.water.last_as!=prior.water.last_as)return 4;
 r.outlet_mk=306150;r.humidity_bp=7000;if(L::cycle(m,r,s))return 5;
 r.humidity_bp=3000;r.recycle_mg=21;if(L::cycle(m,r,s))return 6;
 r.recycle_mg=10;r.sensor_valid=false;if(L::cycle(m,r,s))return 7;
 r.sensor_valid=true;r.now_as=5999;if(L::cycle(m,r,s))return 8;
 r.now_as=6000;if(!L::calci(s,r,z))return 9;
 ++z.latent_mj;if(L::calcu(s,r,z))return 10;
 return s.water.air_mg==105&&s.water.last_as==3000?0:11;
}
