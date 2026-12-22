// SPDX-License-Identifier: 0BSD
#include "ZORQPUTINA_CUSTODY_R27.hpp"
namespace Z=milletstoned::lot38;
namespace C=Z::custody;
namespace P=milletstoned::lot37::custody;
namespace R=milletstoned::lot32::custody;
namespace M=milletstoned::lot18;
int main(){
 C::Record a{};a.generation=1;a.tests.bytes[0]=1;a.unit={2,3};
 if(!Z::reconcile(a.unit,a.material))return 1;
 auto& p=a.workload;p.generation=1;p.tests=a.tests;
 for(auto& q:p.before.q)q.capacity={100,1};
 auto& r=p.request;r.tick=1;r.offered={100,1};r.links.count=8;
 for(auto& v:r.service)v={100,1};
 for(unsigned i=0;i<8;++i){r.links.efficiency[i]={19,20};r.grades[i]={{98,100},{95,100},{95,100},{95,100}};r.airgap[i]={2,100};}
 if(!Z::S::gruvernor(p.before,r,p.witness))return 2;
 C::Wire w{},next{};C::Record out{};
 if(!C::encode(a,w)||!C::decode(w,out)||!C::same_model(a.material,out.material))return 3;
 for(unsigned i=0;i<C::SIZE;++i){
 C::Record sentinel{};sentinel.generation=99;
 if(C::recover(w,w.bytes,i,sentinel)!=R::Recovery::partial||sentinel.generation!=99)return 4;
 auto bad=w;bad.bytes[i]^=1;
 if(C::recover(w,bad.bytes,C::SIZE,sentinel)!=R::Recovery::invalid||C::decode(bad,sentinel)||sentinel.generation!=99)return 5;
 }
 if(C::recover(w,w.bytes,C::SIZE,out)!=R::Recovery::verified)return 6;
 P::Wire inner{};if(!P::encode(p,inner))return 7;
 auto b=a;b.generation=2;b.previous=C::seal(w);b.workload.generation=2;b.workload.previous=P::seal(inner);
 b.workload.before=p.witness.next;b.workload.request.tick=2;b.workload.request.offered={0,1};
 if(!Z::S::gruvernor(b.workload.before,b.workload.request,b.workload.witness)||!C::encode(b,next)||!C::linked(w,b.previous,next))return 8;
 auto wrong=b.previous;wrong.bytes[0]^=1;if(C::linked(w,wrong,next))return 9;
 auto changed=b;changed.unit={1,1};if(!Z::reconcile(changed.unit,changed.material)||!C::encode(changed,next)||C::linked(w,b.previous,next))return 10;
 changed=b;changed.material.blobs[4].name[0]='X';if(C::encode(changed,next))return 11;
 changed=b;changed.material.blobs[4].trace.control.y=0;if(C::encode(changed,next))return 12;
 changed=b;changed.workload.witness.gold={1,1};if(C::encode(changed,next))return 13;
 changed=b;changed.workload.previous.bytes[0]^=1;if(!C::encode(changed,next)||C::linked(w,b.previous,next))return 14;
 return 0;
}
