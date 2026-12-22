// SPDX-License-Identifier: 0BSD
#include "GAS_PROPAGATION_R30.hpp"
namespace G=milletstoned::lot41;
namespace O=milletstoned::lot26;
constexpr bool fixture(){
 G::Room room{{90,1}};G::State s{};s.mass_mg[0]={100,1};s.reservoir_mg={20,1};
 G::Request r{{10,1},{1,4},{1,8},false,1};G::Result z{};G::Ratio mass{},c{};
 return G::step(room,s,r,z)&&O::equal(z.next.mass_mg[0],{145,2})&&O::equal(z.next.mass_mg[1],{75,2})&&
 O::equal(z.next.reservoir_mg,{10,1})&&G::total(z.next,mass)&&O::equal(mass,{120,1})&&G::concentration(room,z.next,0,c)&&O::equal(c,{29,4});
}
static_assert(fixture());
int main(){
 G::Room room{{90,1}};G::State s{};s.reservoir_mg={100,1};
 G::Ratio prior{0,1};
 for(unsigned i=0;i<=8;++i){G::Ratio y{};if(!G::sigmoid({i,8},y)||!G::sigmoid_witness({i,8},y)||!G::le(prior,y))return 1;prior=y;}
 if(!O::equal(prior,{1,1})||G::sigmoid({9,8},prior)||G::sigmoid_witness({1,2},{1,3}))return 2;
 G::Result z{};G::Request r{{100,1},{0,1},{0,1},false,1};
 if(!G::step(room,s,r,z)||!O::equal(z.next.mass_mg[0],{100,1}))return 3;
 s=z.next;r={{0,1},{1,1},{0,1},false,2};
 for(unsigned i=1;i<G::CELLS;++i){r.tick=s.tick+1;if(!G::step(room,s,r,z)||!O::equal(z.next.mass_mg[i],{100,1}))return 4;s=z.next;}
 r.tick=s.tick+1;if(!G::step(room,s,r,z)||!O::equal(z.next.mass_mg[8],{100,1}))return 5;
 r.reverse=true;if(!G::step(room,s,r,z)||!O::equal(z.next.mass_mg[7],{100,1}))return 6;
 r={{0,1},{0,1},{1,4},false,s.tick+1};
 if(!G::step(room,s,r,z)||!O::equal(z.next.mass_mg[7],{25,1})||!O::equal(z.next.mass_mg[8],{75,1}))return 7;
 auto bad=z;bad.next.mass_mg[7]={24,1};bad.next.mass_mg[8]={76,1};if(G::calcu(room,s,r,bad))return 8;
 bad=z;bad.faces[7].backward={24,1};if(G::calcu(room,s,r,bad))return 9;
 auto invalid=r;invalid.diffusion={3,4};z.next.tick=999;if(G::step(room,s,invalid,z)||z.next.tick!=999)return 10;
 auto padded=room;padded.boundary=G::Boundary::padded;if(G::step(padded,s,r,z)||z.next.tick!=999)return 11;
 invalid=r;invalid.injection_mg={1,1};if(G::step(room,s,invalid,z))return 12;
 G::State uniform{};for(auto& m:uniform.mass_mg)m={10,1};
 r={{0,1},{0,1},{1,2},false,1};if(!G::step(room,uniform,r,z))return 13;
 for(auto m:z.next.mass_mg)if(!O::equal(m,{10,1}))return 14;
 G::Inflation a{{1,1},{2,1},{10,1},{5,1},{15,1}};
 if(!G::inflation_witness(a))return 15;a.final_mass_mg={16,1};if(G::inflation_witness(a))return 16;
 return 0;
}
