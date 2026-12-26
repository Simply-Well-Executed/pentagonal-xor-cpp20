// SPDX-License-Identifier: 0BSD
#include "UZUMAKI_GEOMETRY_R28.hpp"
namespace Z=milletstoned::lot39;
namespace O=milletstoned::lot26;
constexpr bool fixture(){Z::Model m{};return Z::calci({2,3},{5,7},m)&&Z::calcu(m)&&O::equal(m.budget.blue_total,{6,1});}
static_assert(fixture());
int main(){
 Z::Model m{};if(!Z::calci({1,1},{2,3},m)||!Z::calcu(m))return 1;
 for(unsigned i=0;i<Z::COUNT;++i){
 auto a=m;a.processor.command[i].end.y++;if(Z::calcu(a))return 2;
 a=m;a.processor.command[i].control.x--;if(Z::calcu(a))return 3;
 }
 auto a=m;a.processor.start.x--;if(Z::calcu(a))return 4;
 a=m;a.budget.processor_trace={1,1};if(Z::calcu(a))return 5;
 a=m;a.shader.blobs[0].material={2,1};if(Z::calcu(a))return 6;
 Z::S::State s{};Z::S::Request r{};Z::Step z{};
 for(auto& q:s.q)q.capacity={100,1};
 for(auto& v:r.service)v={100,1};
 r.tick=1;r.offered={100,1};r.links.count=8;
 for(unsigned i=0;i<8;++i){r.links.efficiency[i]={19,20};r.grades[i]={{98,100},{95,100},{95,100},{95,100}};r.airgap[i]={2,100};}
 if(!Z::advance(m,s,r,z)||!Z::calcu(z.design))return 7;
 Z::uzumaki::Input in{{Z::uzumaki::C_METRES_PER_SECOND,1},{1,4}};
 Z::uzumaki::Witness w{};if(!Z::uzumaki::reconcile(in,w)||!O::equal(w.wavelength_m,{1,1})||!O::equal(w.electrical_length_cycles,{1,4}))return 8;
 w.electrical_length_cycles={1,2};if(Z::uzumaki::calcu(in,w))return 9;
 in.frequency_hz={0,1};if(Z::uzumaki::reconcile(in,w))return 10;
 return 0;
}
