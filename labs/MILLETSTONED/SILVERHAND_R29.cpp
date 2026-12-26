// SPDX-License-Identifier: 0BSD
#include "UNIFIED_MODAL_R29.hpp"
namespace Z=milletstoned::lot40;
namespace H=milletstoned::lot39;
namespace O=milletstoned::lot26;
constexpr bool fixture(){
 Z::Allocation a{};Z::Model m{};
 return Z::allocate(180,24,{12,1},{12,1},a)&&Z::build(a,{21,20},m)&&Z::valid(m)&&
 m.contact.lower_contact==268825&&m.contact.upper_total==526924&&m.contact.meets_half&&!m.original_stroke.contained;
}
static_assert(fixture());
int main(){
 const Z::U blues[]={180,360},golds[]={24,32,64};
 for(auto blue:blues)for(auto gold:golds){
 Z::Allocation a{};Z::Model m{};
 if(!Z::allocate(blue,gold,{gold,2},{gold,2},a)||!Z::build(a,{21,20},m)||!Z::valid(m))return 1;
 if(a.per_blob*9!=blue||a.foundation+a.stratification+a.kerning!=gold||a.clock_hz!=(blue==180?2440000000ULL:6000000000ULL))return 2;
 for(unsigned i=0;i<Z::EDGES;++i){
 auto b=m;b.contact.edge[i].lower++;if(Z::valid(b))return 3;
 b=m;b.contact.edge[i].processor_line=0;if(Z::valid(b))return 4;
 }
 auto b=m;b.contact.lower_contact++;if(Z::valid(b))return 5;
 b=m;b.original_stroke.envelope=H::custody::Envelope::padded;if(Z::valid(b))return 6;
 b=m;b.original_stroke.contained=true;if(Z::valid(b))return 7;
 b=m;b.processor.command[0].end.x++;if(Z::valid(b))return 8;
 b=m;b.underscore.p[1].y++;if(Z::valid(b))return 9;
 b=m;b.resources.processor_gold={1,1};if(Z::valid(b))return 10;
 b=m;b.blue.blobs[0].material={1,1};if(Z::valid(b))return 11;
 Z::S::State s{};Z::S::Request r{};Z::Step z{};
 for(auto& q:s.q)q.capacity={100,1};
 for(auto& v:r.service)v={100,1};
 r.tick=1;r.offered={100,1};r.links.count=8;
 for(unsigned i=0;i<8;++i){r.links.efficiency[i]={19,20};r.grades[i]={{98,100},{95,100},{95,100},{95,100}};r.airgap[i]={2,100};}
 if(!Z::advance(m,s,r,z)||!Z::valid(z.design))return 12;
 }
 Z::Allocation a{};if(Z::allocate(181,24,{12,1},{12,1},a)||Z::allocate(180,48,{24,1},{24,1},a)||Z::allocate(180,24,{12,1},{13,1},a))return 13;
 Z::Ratio offset{};if(!Z::kerning_offset({1,2},offset)||!O::equal(offset,{307,5000})||Z::kerning_offset({1,0},offset))return 14;
 H::custody::Record historical{};historical.stroke.envelope=H::custody::Envelope::padded;
 if(Z::historical_boundary_admissible(historical))return 15;
 return 0;
}
