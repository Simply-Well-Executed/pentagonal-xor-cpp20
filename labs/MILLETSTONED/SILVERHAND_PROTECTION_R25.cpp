// SPDX-License-Identifier: 0BSD
#include "ANTLION_PROTECTION_CUSTODY_R25.hpp"
namespace A=milletstoned::lot36;
namespace P=A::custody;
namespace C=A::protection;
namespace R=milletstoned::lot32::custody;
static_assert(C::SIZE==728);
int main(){
 P::Record a{};a.generation=1;a.tests.bytes[0]=1;
 for(auto& cat:a.before.store.cats){cat.bank.topology=A::L::Topology::parallel;for(auto& v:cat.bank.cells)v={{2,1}};}
 a.before.store.coil.henries={2,1};a.before.store.coil.current={{0,1}};
 auto& r=a.request;r.mode=A::Mode::charging;r.tick=1;r.next=a.before.store;r.next.cats[0].voltage={{1,1}};
 r.dog.coupling={19,20};r.transfer.incoming={{100,19}};r.transfer.loss={{5,19}};r.thermal={{{2,1}},{{1,1}},{{5,19}},{{1,1}}};
 P::Wire accepted{};if(!P::encode(a,accepted))return 1;
 C::Record e{};e.generation=1;e.tests.bytes[0]=2;e.accepted=P::seal(accepted);e.short_detected=true;
 if(!A::reconcile(a.before,r,e.before)||!A::protect(e.before,true,e.after))return 2;
 C::Wire w{};C::Record out{};
 if(!C::encode(e,w)||!C::anchored(accepted,e.accepted,w)||!C::decode(w,out))return 3;
 for(unsigned i=0;i<C::SIZE;++i){C::Record s{};s.generation=99;
 if(C::recover(w,w.bytes,i,s)!=R::Recovery::partial||s.generation!=99)return 4;
 auto bad=w;bad.bytes[i]^=1;if(C::recover(w,bad.bytes,C::SIZE,s)!=R::Recovery::invalid||C::decode(bad,s)||s.generation!=99)return 5;}
 if(C::recover(w,w.bytes,C::SIZE,out)!=R::Recovery::verified)return 6;
 auto wrong=e.accepted;wrong.bytes[0]^=1;if(C::anchored(accepted,wrong,w))return 7;
 e.after.tick++;if(C::encode(e,w))return 8;
 return 0;
}
