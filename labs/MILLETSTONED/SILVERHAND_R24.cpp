// SPDX-License-Identifier: 0BSD
#include "KORACK_TRANSIENT_R24.hpp"
namespace L=milletstoned::lot35;
namespace E=milletstoned::lot34;
namespace O=milletstoned::lot26;
int main(){
 L::Bank b{};for(auto& c:b.cells)c={{2,1}};
 L::BankResult z{};
 if(!L::bank(b,{{2,1}},z)||!O::equal(z.equivalent.farads,{2,5})||!O::equal(z.stored.joules,{4,5})||!O::equal(z.tau.seconds,{1,125000}))return 1;
 b.topology=E::Topology::parallel;
 if(!L::bank(b,{{2,1}},z)||!O::equal(z.equivalent.farads,{10,1})||!O::equal(z.stored.joules,{20,1})||!O::equal(z.tau.seconds,{1,5000}))return 2;
 if(E::permitted(E::Component::resistor,E::Topology::parallel))return 3;
 if(!L::bank(b,{{0,1}},z)||z.stored.joules.n)return 4;
 b.cells[0]={{0,1}};if(L::bank(b,{{2,1}},z))return 5;
 L::ThermalState a{{{0,1}},{{0,1}}},next{};
 L::ThermalStep s{{{2,1}},{{1,1}},{{6,1}},{{1,1}}};
 if(!L::step(a,s,next)||!O::equal(next.rise.kelvin,{2,1})||!O::equal(next.rejected.joules,{2,1}))return 6;
 a=next;s.input={{0,1}};
 if(!L::step(a,s,next)||!O::equal(next.rise.kelvin,{4,3})||!O::equal(next.rejected.joules,{10,3}))return 7;
 auto bad=next;++bad.rejected.joules.n;if(L::calcu_step(a,s,bad))return 8;
 s.capacity={{0,1}};if(L::step(a,s,next))return 9;
 return 0;
}
