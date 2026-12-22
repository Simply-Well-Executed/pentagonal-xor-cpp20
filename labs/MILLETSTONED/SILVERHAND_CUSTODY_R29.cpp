// SPDX-License-Identifier: 0BSD
#include "UNIFIED_MODAL_CUSTODY_R29.hpp"
namespace Z=milletstoned::lot40;
namespace C=Z::custody;
namespace P=milletstoned::lot38::custody;
namespace Q=milletstoned::lot37::custody;
namespace R=milletstoned::lot32::custody;
bool genesis(Z::U blue,Z::U gold,C::Record& a){
 C::Record z{};Z::Allocation alloc{};
 z.generation=1;z.tests.bytes[0]=1;z.tangent={1,2};
 if(!Z::allocate(blue,gold,{gold,2},{gold,2},alloc)||!Z::build(alloc,{21,20},z.design)||!Z::kerning_offset(z.tangent,z.offset))return false;
 auto& p=z.workload;p.generation=1;p.tests=z.tests;p.unit={alloc.per_blob,1};p.material=z.design.blue;
 auto& q=p.workload;q.generation=1;q.tests=z.tests;
 for(auto& v:q.before.q)v.capacity={100,1};
 auto& r=q.request;r.tick=1;r.offered={100,1};r.links.count=8;
 for(auto& v:r.service)v={100,1};
 for(unsigned i=0;i<8;++i){r.links.efficiency[i]={19,20};r.grades[i]={{98,100},{95,100},{95,100},{95,100}};r.airgap[i]={2,100};}
 if(!Z::S::gruvernor(q.before,r,q.witness))return false;a=z;return true;
}
int main(){
 const Z::U blues[]={180,360},golds[]={24,32,64};
 for(auto blue:blues)for(auto gold:golds){
 C::Record a{},out{};C::Wire w{},roundtrip{};
 if(!genesis(blue,gold,a)||!C::encode(a,w)||!C::decode(w,out)||!C::encode(out,roundtrip)||!C::same(w,roundtrip))return 1;
 if(out.design.original_stroke.contained||out.design.contact.lower_contact!=268825||out.design.contact.upper_total!=526924||!Z::O::equal(out.offset,{307,5000}))return 2;
 }
 C::Record a{},out{};C::Wire w{},next{};
 if(!genesis(180,24,a)||!C::encode(a,w))return 3;
 for(unsigned i=0;i<C::SIZE;++i){
 C::Record sentinel{};sentinel.generation=99;
 if(C::recover(w,w.bytes,i,sentinel)!=R::Recovery::partial||sentinel.generation!=99)return 4;
 auto bad=w;bad.bytes[i]^=1;
 if(C::recover(w,bad.bytes,C::SIZE,sentinel)!=R::Recovery::invalid||C::decode(bad,sentinel)||sentinel.generation!=99)return 5;
 }
 if(C::recover(w,w.bytes,C::SIZE,out)!=R::Recovery::verified)return 6;
 P::Wire inner{};Q::Wire queue{};
 if(!P::encode(a.workload,inner)||!Q::encode(a.workload.workload,queue))return 7;
 auto b=a;b.generation=2;b.previous=C::seal(w);
 b.workload.generation=2;b.workload.previous=P::seal(inner);
 auto& v=b.workload.workload;v.generation=2;v.previous=Q::seal(queue);v.before=a.workload.workload.witness.next;v.request.tick=2;v.request.offered={0,1};
 if(!Z::S::gruvernor(v.before,v.request,v.witness)||!C::encode(b,next)||!C::linked(w,b.previous,next))return 8;
 auto wrong=b.previous;wrong.bytes[0]^=1;if(C::linked(w,wrong,next))return 9;
 auto changed=b;changed.design.original_stroke.envelope=Z::H::custody::Envelope::padded;if(C::encode(changed,next))return 10;
 changed=b;changed.design.original_stroke.contained=true;if(C::encode(changed,next))return 11;
 changed=b;changed.design.contact.edge[0].lower++;if(C::encode(changed,next))return 12;
 changed=b;changed.design.processor.command[0].end.x++;if(C::encode(changed,next))return 13;
 changed=b;changed.design.underscore.p[1].y++;if(C::encode(changed,next))return 14;
 changed=b;changed.design.resources.processor_gold={1,1};if(C::encode(changed,next))return 15;
 changed=b;changed.offset={1,1};if(C::encode(changed,next))return 16;
 changed=b;changed.workload.workload.witness.gold={1,1};if(C::encode(changed,next))return 17;
 changed=b;changed.workload.previous.bytes[0]^=1;if(!C::encode(changed,next)||C::linked(w,b.previous,next))return 18;
 changed=b;changed.tangent={1,1};if(!Z::kerning_offset(changed.tangent,changed.offset)||!C::encode(changed,next)||C::linked(w,b.previous,next))return 19;
 changed=b;Z::Allocation alloc{};
 if(!Z::allocate(180,32,{16,1},{16,1},alloc)||!Z::build(alloc,{21,20},changed.design)||!C::encode(changed,next)||C::linked(w,b.previous,next))return 20;
 return 0;
}
