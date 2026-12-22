// SPDX-License-Identifier: 0BSD
#include "GAS_PERSISTENCE_R30.hpp"
namespace G=milletstoned::lot41;
namespace C=G::custody;
namespace O=milletstoned::lot26;
namespace R=milletstoned::lot32::custody;
int main(){
 C::Record a{},out{};C::Wire w{},next{},roundtrip{};
 a.generation=1;a.tests.bytes[0]=1;a.room.volume_m3={90,1};
 a.before.mass_mg[0]={100,1};a.before.reservoir_mg={20,1};
 a.request={{10,1},{1,4},{1,8},false,1};
 if(!G::step(a.room,a.before,a.request,a.witness)||!C::encode(a,w)||!C::decode(w,out)||!C::encode(out,roundtrip)||!C::same(w,roundtrip))return 1;
 if(!O::equal(out.witness.next.mass_mg[0],{145,2})||!O::equal(out.witness.next.mass_mg[1],{75,2})||!O::equal(out.witness.next.reservoir_mg,{10,1}))return 2;
 for(unsigned i=0;i<C::SIZE;++i){
  C::Record sentinel{};sentinel.generation=99;
  if(C::recover(w,w.bytes,i,sentinel)!=R::Recovery::partial||sentinel.generation!=99)return 3;
  auto bad=w;bad.bytes[i]^=1;
  if(C::decode(bad,sentinel)||C::recover(w,bad.bytes,C::SIZE,sentinel)!=R::Recovery::invalid||sentinel.generation!=99)return 4;
 }
 if(C::recover(w,w.bytes,C::SIZE,out)!=R::Recovery::verified)return 5;
 auto b=a;b.generation=2;b.previous=C::seal(w);b.before=a.witness.next;b.request={{0,1},{1,4},{1,8},true,2};
 if(!G::step(b.room,b.before,b.request,b.witness)||!C::encode(b,next)||!C::linked(w,b.previous,next))return 6;
 auto wrong=b.previous;wrong.bytes[0]^=1;if(C::linked(w,wrong,next))return 7;
 auto changed=b;changed.room.volume_m3={180,1};
 if(!C::encode(changed,next)||C::linked(w,b.previous,next))return 8;
 changed=b;changed.witness.faces[0].forward={0,1};if(C::encode(changed,next))return 9;
 changed=b;changed.room.boundary=G::Boundary::padded;if(C::encode(changed,next))return 10;
 changed=b;changed.before.mass_mg[0]={1,1};
 if(!G::step(changed.room,changed.before,changed.request,changed.witness)||!C::encode(changed,next)||C::linked(w,b.previous,next))return 11;
 return 0;
}
