// SPDX-License-Identifier: 0BSD
#include "ANTLION_R25.hpp"
namespace A=milletstoned::lot36;
namespace O=milletstoned::lot26;
int main(){
 A::State a{},z{};for(auto& c:a.store.cats){c.bank.topology=A::L::Topology::parallel;for(auto& v:c.bank.cells)v={{2,1}};}
 a.store.coil.henries={2,1};a.store.coil.current={{0,1}};
 A::Request r{};r.mode=A::Mode::charging;r.tick=1;r.next=a.store;r.next.cats[0].voltage={{1,1}};
 r.dog.coupling={19,20};r.transfer.incoming={{100,19}};r.transfer.loss={{5,19}};
 r.thermal={{{2,1}},{{1,1}},{{5,19}},{{1,1}}};
 if(!A::reconcile(a,r,z))return 1;
 A::Stored s{};if(!A::storage(z.store,s)||!O::equal(s.total.joules,{5,1}))return 2;
 a=z;r.mode=A::Mode::discharging;r.tick=2;r.next=a.store;r.next.cats[0].voltage={{0,1}};
 r.transfer.incoming={{0,1}};r.transfer.outgoing={{19,4}};r.transfer.loss={{1,4}};r.work={{{19,4}},true};r.thermal.input={{1,4}};
 if(!A::reconcile(a,r,z)||!A::storage(z.store,s)||s.total.joules.n)return 3;
 auto bad=r;bad.short_detected=true;A::State sentinel=a;
 if(A::reconcile(a,bad,sentinel)||sentinel.tick!=a.tick)return 4;
 if(!A::protect(a,true,sentinel)||sentinel.mode!=A::Mode::protected_state||A::reconcile(sentinel,r,z))return 5;
 bad=r;bad.work.load_present=false;if(A::reconcile(a,bad,z))return 6;
 bad=r;bad.resistor=A::L::Topology::parallel;if(A::reconcile(a,bad,z))return 7;
 bad=r;bad.transfer.loss={{0,1}};if(A::reconcile(a,bad,z))return 8;
 bad=r;bad.tick=4;if(A::reconcile(a,bad,z))return 9;
 auto magnetic=a.store;magnetic.coil.current={{3,1}};if(!A::storage(magnetic,s)||!O::equal(s.magnetic.joules,{9,1}))return 10;
 return 0;
}
