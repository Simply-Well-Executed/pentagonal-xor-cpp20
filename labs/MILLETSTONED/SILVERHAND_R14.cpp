// SPDX-License-Identifier: 0BSD
#include "THERMITE_R14.hpp"
namespace L=milletstoned::lot25;
namespace F=milletstoned::lot22;
static_assert(L::first(100,40,60));
static_assert(L::first(40,100,-60));
static_assert(!L::first(100,40,61));
static_assert(!L::third(0));
static_assert(L::third(1));
int main(){
 F::Model m{};if(!L::fuse(m)||!L::domains(m))return 1;
 L::Equilibrium eq{};if(!L::zeroth(300000,300000,300000,eq)||!eq.ab||!eq.bc||!eq.ac)return 2;
 if(!L::zeroth(300000,300000,310000,eq)||!eq.ab||eq.bc||eq.ac)return 3;
 L::Request r{L::Mode::engine,300000,600000,50,100,50};
 L::Result z{};if(!L::calculate(m,r,z)||z.entropy_mj_per_mk.n||z.performance.n!=50||z.performance.d!=100)return 4;
 r.cold_mj=40;r.work_mj=60;if(L::calculate(m,r,z)||z.performance.n!=50)return 5;
 r.cold_mj=60;r.work_mj=40;if(!L::calculate(m,r,z)||!z.entropy_mj_per_mk.n)return 6;
 r={L::Mode::refrigerator,300000,600000,50,100,50};
 if(!L::calculate(m,r,z)||z.entropy_mj_per_mk.n||z.carnot.n!=300000||z.carnot.d!=300000)return 7;
 r.cold_mj=60;r.work_mj=40;if(L::calculate(m,r,z))return 8;
 r={L::Mode::refrigerator,275150,308150,9600,14600,5000};
 if(!L::calculate(m,r,z)||z.performance.n!=9600||z.performance.d!=5000)return 9;
 ++z.performance.n;if(L::calcu(r,z))return 10;
 r.cold_mk=0;if(L::calculate(m,r,z))return 11;
 r.cold_mk=r.hot_mk;if(L::calculate(m,r,z))return 12;
 r.cold_mk=275150;r.hot_mj=14601;if(L::calculate(m,r,z))return 13;
 r.hot_mj=14600;m.stars[0].p.payload=2;if(L::calculate(m,r,z))return 14;
 return 0;
}
