// SPDX-License-Identifier: 0BSD
#include "ITSOKAYOKAY_CUSTODY_R28.hpp"
namespace Z=milletstoned::lot39;
namespace C=Z::custody;
namespace P=milletstoned::lot38::custody;
namespace Q=milletstoned::lot37::custody;
namespace R=milletstoned::lot32::custody;
constexpr bool envelope_fixture(){
 Z::Path p{};C::Containment a{},b{},c{};
 return Z::signature(p)&&C::containment(p,{21,20},C::Envelope::original,a)&&!a.contained&&
 C::containment(p,{21,20},C::Envelope::padded,b)&&b.contained&&
 C::containment(p,{201,100},C::Envelope::padded,c)&&!c.contained;
}
static_assert(envelope_fixture());
int main(){
 C::Record a{};a.generation=1;a.tests.bytes[0]=1;
 if(!Z::calci({2,3},{5,7},a.design)||!C::containment(a.design.processor,{21,20},C::Envelope::original,a.stroke)||a.stroke.contained)return 1;
 a.electrical={{Z::uzumaki::C_METRES_PER_SECOND,1},{1,4}};
 if(!Z::uzumaki::reconcile(a.electrical,a.electrical_witness))return 2;
 auto& p=a.workload;p.generation=1;p.tests=a.tests;p.unit=a.design.budget.blob_unit;p.material=a.design.shader;
 auto& q=p.workload;q.generation=1;q.tests=a.tests;
 for(auto& v:q.before.q)v.capacity={100,1};
 auto& r=q.request;r.tick=1;r.offered={100,1};r.links.count=8;
 for(auto& v:r.service)v={100,1};
 for(unsigned i=0;i<8;++i){r.links.efficiency[i]={19,20};r.grades[i]={{98,100},{95,100},{95,100},{95,100}};r.airgap[i]={2,100};}
 if(!Z::S::gruvernor(q.before,r,q.witness))return 3;
 C::Wire w{},next{};C::Record out{};
 if(!C::encode(a,w)||!C::decode(w,out)||out.stroke.contained)return 4;
 for(unsigned i=0;i<C::SIZE;++i){
 C::Record sentinel{};sentinel.generation=99;
 if(C::recover(w,w.bytes,i,sentinel)!=R::Recovery::partial||sentinel.generation!=99)return 5;
 auto bad=w;bad.bytes[i]^=1;
 if(C::recover(w,bad.bytes,C::SIZE,sentinel)!=R::Recovery::invalid||C::decode(bad,sentinel)||sentinel.generation!=99)return 6;
 }
 if(C::recover(w,w.bytes,C::SIZE,out)!=R::Recovery::verified)return 7;
 P::Wire inner{};Q::Wire queue{};if(!P::encode(p,inner)||!Q::encode(q,queue))return 8;
 auto b=a;b.generation=2;b.previous=C::seal(w);
 b.workload.generation=2;b.workload.previous=P::seal(inner);
 auto& v=b.workload.workload;v.generation=2;v.previous=Q::seal(queue);v.before=q.witness.next;v.request.tick=2;v.request.offered={0,1};
 if(!Z::S::gruvernor(v.before,v.request,v.witness)||!C::encode(b,next)||!C::linked(w,b.previous,next))return 9;
 auto wrong=b.previous;wrong.bytes[0]^=1;if(C::linked(w,wrong,next))return 10;
 auto changed=b;changed.stroke.contained=true;if(C::encode(changed,next))return 11;
 changed=b;changed.design.processor.command[0].control.y++;if(C::encode(changed,next))return 12;
 changed=b;changed.design.budget.processor_trace={1,1};if(C::encode(changed,next))return 13;
 changed=b;changed.electrical_witness.electrical_length_cycles={1,2};if(C::encode(changed,next))return 14;
 changed=b;changed.workload.workload.witness.gold={1,1};if(C::encode(changed,next))return 15;
 changed=b;if(!C::containment(changed.design.processor,{21,20},C::Envelope::padded,changed.stroke)||!changed.stroke.contained||!C::encode(changed,next)||C::linked(w,b.previous,next))return 16;
 changed=b;changed.workload.previous.bytes[0]^=1;if(!C::encode(changed,next)||C::linked(w,b.previous,next))return 17;
 return 0;
}
