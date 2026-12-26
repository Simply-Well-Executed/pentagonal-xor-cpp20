// SPDX-License-Identifier: 0BSD
#include "ZORQPUTINA_R27.hpp"
namespace Z=milletstoned::lot38;
namespace O=milletstoned::lot26;
constexpr bool fixture(){
 Z::Model m{};return Z::reconcile({2,3},m)&&O::equal(m.total,{6,1})&&Z::calcu({2,3},m);
}
static_assert(fixture());
int main(){
 Z::Model m{};if(!Z::reconcile({1,1},m))return 1;
 for(unsigned i=0;i<9;++i){
 auto b=m;b.blobs[i].id=9;if(Z::calcu({1,1},b))return 2;
 b=m;b.blobs[i].name[0]='X';if(Z::calcu({1,1},b))return 3;
 b=m;b.blobs[i].material={2,1};if(Z::calcu({1,1},b))return 4;
 b=m;b.blobs[i].trace.control.y=0;if(Z::calcu({1,1},b))return 5;
 b=m;b.blobs[i].trace.start.x++;if(Z::calcu({1,1},b))return 6;
 }
 auto b=m;b.total={8,1};if(Z::calcu({1,1},b)||Z::reconcile({0,1},b)||Z::reconcile({1,0},b))return 7;
 Z::S::State s{};Z::S::Request r{};Z::Step z{};
 for(auto& q:s.q)q.capacity={100,1};
 for(auto& v:r.service)v={100,1};
 r.links.count=8;r.tick=1;r.offered={100,1};
 for(unsigned i=0;i<8;++i){r.links.efficiency[i]={19,20};r.grades[i]={{98,100},{95,100},{95,100},{95,100}};r.airgap[i]={2,100};}
 if(!Z::advance({1,1},m,s,r,z)||!O::equal(z.material.total,{9,1}))return 8;
 s=z.workload.next;r.offered={0,1};
 for(unsigned i=0;i<9;++i){r.tick=s.tick+1;if(!Z::advance({1,1},m,s,r,z)||!Z::calcu({1,1},z.material))return 9;s=z.workload.next;}
 if(!O::equal(z.workload.gold,{16983563041ULL,256000000ULL})||!O::equal(z.material.total,{9,1}))return 10;
 r.tick=s.tick+1;r.links.efficiency[0]={94,100};if(Z::advance({1,1},m,s,r,z))return 11;
 return 0;
}
