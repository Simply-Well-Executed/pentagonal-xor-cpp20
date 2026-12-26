// SPDX-License-Identifier: 0BSD
#include "ANTLION_CUSTODY_R25.hpp"
#include "MULIGARI_R25.hpp"
namespace A=milletstoned::lot36;
namespace C=A::custody;
namespace G=A::muligari;
namespace O=milletstoned::lot26;
static_assert(C::BODY==792&&C::SIZE==824);
static_assert(G::grade({9499,10000})==G::Grade::unqualified);
static_assert(G::grade({95,100})==G::Grade::bronze);
static_assert(G::grade({96,100})==G::Grade::silver);
static_assert(G::grade({97,100})==G::Grade::gold);
static_assert(G::grade({98,100})==G::Grade::platinum);
static_assert(G::grade({99,100})==G::Grade::out_of_model);
int main(){
 G::Cascade c{4,{{19,20},{19,20},{19,20},{19,20}}};G::Budget b{};
 if(!G::qualify(c)||!G::cascade({100,1},c,b)||!O::equal(b.gold,{130321,1600}))return 1;
 c.efficiency[2]={0,1};if(G::qualify(c)||!G::cascade({100,1},c,b)||b.gold.n)return 2;
 G::FraudFACTORY ff{};if(!G::assess({{98,100},{95,100},{95,100},{94,100}},ff)||!O::equal(ff.native_market_bips,{300,1})||!O::equal(ff.market_observed_bips,{100,1}))return 3;
 C::Record e{};e.generation=1;e.tests.bytes[0]=1;
 auto& a=e.before;auto& r=e.request;
 for(auto& cat:a.store.cats){cat.bank.topology=A::L::Topology::parallel;for(auto& v:cat.bank.cells)v={{2,1}};}
 a.store.coil.henries={2,1};a.store.coil.current={{0,1}};
 r.mode=A::Mode::charging;r.tick=1;r.next=a.store;r.next.cats[0].voltage={{1,1}};
 r.dog.coupling={19,20};r.transfer.incoming={{100,19}};r.transfer.loss={{5,19}};
 r.thermal={{{2,1}},{{1,1}},{{5,19}},{{1,1}}};
 C::Wire w{},nw{};C::Record out{};
 if(!C::encode(e,w)||!C::decode(w,out))return 4;
 for(unsigned i=0;i<C::SIZE;++i){
 C::Record sentinel{};sentinel.generation=99;
 if(C::recover(w,w.bytes,i,sentinel)!=C::C::Recovery::partial||sentinel.generation!=99)return 5;
 auto bad=w;bad.bytes[i]^=1;if(C::recover(w,bad.bytes,C::SIZE,sentinel)!=C::C::Recovery::invalid||C::decode(bad,sentinel)||sentinel.generation!=99)return 6;
 }
 if(C::recover(w,w.bytes,C::SIZE,out)!=C::C::Recovery::verified)return 7;
 auto n=e;n.generation=2;n.previous=C::seal(w);if(!A::reconcile(a,r,n.before))return 8;
 n.request.mode=A::Mode::discharging;n.request.tick=2;n.request.next=n.before.store;n.request.next.cats[0].voltage={{0,1}};
 n.request.transfer.incoming={{0,1}};n.request.transfer.outgoing={{19,4}};n.request.transfer.loss={{1,4}};n.request.work={{{19,4}},true};n.request.thermal.input={{1,4}};
 if(!C::encode(n,nw)||!C::linked(w,n.previous,nw))return 9;
 auto wrong=n.previous;wrong.bytes[0]^=1;if(C::linked(w,wrong,nw))return 10;
 return 0;
}
