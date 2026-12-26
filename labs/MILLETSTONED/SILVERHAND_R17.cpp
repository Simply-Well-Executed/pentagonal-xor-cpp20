// SPDX-License-Identifier: 0BSD
#include "TRANSCONDUCTIVE_R17.hpp"
namespace K=milletstoned::lot28;
int main(){
 K::Layer a{{400,1},{1,1000},{1,100}},b{{200,1},{1,1000},{1,100}};
 K::Result z{};if(!K::calculate(a,z)||!K::O::equal(z.conductance,{40,1}))return 1;
 K::Network n{};if(!K::transconductive({a,b,{1,40}},n)||!K::O::equal(n.resistance,{1,10})||!K::O::equal(n.conductance,{10,1}))return 2;
 K::Ratio p{};if(!K::parallel({2,1},{3,1},p)||!K::parallel_witness({2,1},{3,1},p)||!K::O::equal(p,{6,5}))return 3;
 ++z.conductance.n;if(K::calcu(a,z))return 4;
 a.thickness.n=0;if(K::calculate(a,z))return 5;
 return K::topology()?0:6;
}
