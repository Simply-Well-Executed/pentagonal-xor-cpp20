// SPDX-License-Identifier: 0BSD
#include "ROLLAPONGO_R12.hpp"
namespace L=milletstoned::lot23;
namespace F=milletstoned::lot22;
int main(){
 F::Head p[5]{},q[5]{};
 for(unsigned i=0;i<5;++i){p[i]={i+1,F::Polarity::p,true,0};q[i]={i+1,F::Polarity::q,true,0};}
 F::Model m{};if(!F::fuse(p,q,m))return 1;
 L::State s{100,200,0,0,0,L::Route::idle};
 L::Request r{{10000,0},{0,{0,3000,F::E::Thetta::nightingale,F::E::Thetta::nightingale},true},10,5,3000};
 if(!L::cycle(m,r,s)||s.air_mg!=110||s.reservoir_mg!=190||s.energy_mj!=5||s.route!=L::Route::BiDi)return 2;
 r.zed.humidity_bp=0;r.reading.humidity_bp=10000;r.now_as=6000;
 if(!L::cycle(m,r,s)||s.air_mg!=100||s.collected_mg!=10||s.energy_mj!=10||s.route!=L::Route::PiPi)return 3;
 r.now_as=6001;if(L::cycle(m,r,s)||s.air_mg!=100||s.energy_mj!=10)return 4;
 r.now_as=9000;r.reading.sensor_valid=false;if(L::cycle(m,r,s)||s.last_as!=6000)return 5;
 r.reading.sensor_valid=true;r.water_mg=101;if(L::cycle(m,r,s)||s.collected_mg!=10)return 6;
 r.zed.humidity_bp=10000;r.water_mg=0;r.energy_mj=0;
 if(!L::cycle(m,r,s)||s.route!=L::Route::idle||s.energy_mj!=10)return 7;
 L::State tampered=s;tampered.air_mg++;
 if(L::calcu(s,tampered,L::Route::idle,0,0))return 8;
 return 0;
}
