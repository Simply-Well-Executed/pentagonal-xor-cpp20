// SPDX-License-Identifier: 0BSD
#include "SLEIGH_R26.hpp"
namespace S=milletstoned::lot37;
namespace O=milletstoned::lot26;
int main(){
 S::State a{};S::Request r{};S::Result z{};
 for(auto& q:a.q)q.capacity={100,1};
 for(auto& s:r.service)s={100,1};
 r.links.count=8;
 for(unsigned i=0;i<8;++i){r.links.efficiency[i]={19,20};r.grades[i]={{98,100},{95,100},{95,100},{95,100}};r.airgap[i]={2,100};}
 r.tick=1;r.offered={100,1};
 if(!S::gruvernor(a,r,z)||!O::equal(z.next.q[0].backlog,{100,1})||z.gold.n)return 1;
 a=z.next;r.offered={0,1};
 for(unsigned i=0;i<9;++i){r.tick=a.tick+1;if(!S::gruvernor(a,r,z))return 2;a=z.next;}
 if(!O::equal(z.gold,{16983563041ULL,256000000ULL}))return 3;
 for(auto& q:a.q)if(q.backlog.n)return 4;
 a.q[0].backlog={100,1};a.q[1].backlog={100,1};r.offered={10,1};r.tick=a.tick+1;
 if(!S::gruvernor(a,r,z)||!O::equal(z.backpressure,{10,1})||z.sent[0].n)return 5;
 auto wrong=z;wrong.gold={1,1};if(S::calcu(a,r,wrong))return 6;
 auto bad=r;bad.links.efficiency[0]={94,100};if(S::gruvernor(a,bad,z))return 7;
 bad=r;bad.grades[0].observed={94,100};if(S::gruvernor(a,bad,z))return 8;
 bad=r;bad.airgap[0]={201,10000};if(S::gruvernor(a,bad,z))return 9;
 bad=r;bad.tick++;if(S::gruvernor(a,bad,z))return 10;
 return 0;
}
