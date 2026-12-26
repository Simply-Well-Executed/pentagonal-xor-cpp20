// SPDX-License-Identifier: 0BSD
#include "SLEIGH_CUSTODY_R26.hpp"
namespace S=milletstoned::lot37;
namespace C=S::custody;
namespace R=milletstoned::lot32::custody;
int main(){
 C::Record a{};a.generation=1;a.tests.bytes[0]=1;
 for(auto& q:a.before.q)q.capacity={100,1};
 auto& r=a.request;r.tick=1;r.offered={100,1};r.links.count=8;
 for(auto& v:r.service)v={100,1};
 for(unsigned i=0;i<8;++i){r.links.efficiency[i]={19,20};r.grades[i]={{98,100},{95,100},{95,100},{95,100}};r.airgap[i]={2,100};}
 if(!S::gruvernor(a.before,r,a.witness))return 1;
 C::Wire w{},next{};C::Record out{};
 if(!C::encode(a,w)||!C::decode(w,out)||!C::same_result(a.witness,out.witness))return 2;
 for(unsigned i=0;i<C::SIZE;++i){
 C::Record sentinel{};sentinel.generation=99;
 if(C::recover(w,w.bytes,i,sentinel)!=R::Recovery::partial||sentinel.generation!=99)return 3;
 auto bad=w;bad.bytes[i]^=1;
 if(C::recover(w,bad.bytes,C::SIZE,sentinel)!=R::Recovery::invalid||C::decode(bad,sentinel)||sentinel.generation!=99)return 4;
 }
 if(C::recover(w,w.bytes,C::SIZE,out)!=R::Recovery::verified)return 5;
 auto b=a;b.generation=2;b.previous=C::seal(w);b.before=a.witness.next;b.request.tick=2;b.request.offered={0,1};
 if(!S::gruvernor(b.before,b.request,b.witness)||!C::encode(b,next)||!C::linked(w,b.previous,next))return 6;
 auto wrong=b.previous;wrong.bytes[0]^=1;if(C::linked(w,wrong,next))return 7;
 b.witness.ff[0].native_market_bips={301,1};if(C::encode(b,next))return 8;
 b.before.q[0].backlog={99,1};if(!S::gruvernor(b.before,b.request,b.witness)||!C::encode(b,next)||C::linked(w,b.previous,next))return 9;
 return 0;
}
