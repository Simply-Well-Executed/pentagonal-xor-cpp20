// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_PERIOD_WIRE.hpp"
namespace C=GLONASS::CONCERTO;
namespace X=C::TEMPORAL;
namespace W=C::PERIOD_WIRE;
namespace D=C::DENOMINATION;
namespace P=C::RATIONAL_PHASE;
int main(){
 X::RECORD r{{{1,2,3,4},5,6,X::ROLE::EVENT},
 {7,8,9,X::SCALE::LOGICAL_ELAPSED},{768ULL*86400,17},true};
 W::W::LINK link{10,11};W::FRAME f{};W::H::Digest seal{};
 D::PERIOD d{D::KIND::COMPRESSED,12,13,9,0};
 W::CONTENT v{};
 if(W::encode(r,link,d,f)!=W::STATUS::EXACT||!W::digest(f,seal))return 1;
 if(W::decode(f.bytes,W::SIZE,link,nullptr,v)!=W::STATUS::HOLD||v.record.present)return 2;
 if(W::decode(f.bytes,W::SIZE,link,&seal,v)!=W::STATUS::EXACT||
 v.denomination_view.cycle!=12||v.denomination_view.day!=48||
 v.denomination_view.femtosecond!=17||!X::same(v.record.elapsed,r.elapsed))return 3;
 const C::DOMAIN domains[]={C::DOMAIN::MODEL_LUNAR32,C::DOMAIN::MODEL_YEAR384,
 C::DOMAIN::SYNODIC_REFERENCE,C::DOMAIN::TROPICAL_REFERENCE};
 for(auto domain:domains){
  P::PERIOD p{C::period(domain,12,9),13};
  if(W::encode(r,link,p,f)!=W::STATUS::EXACT||!W::digest(f,seal)||
   W::decode(f.bytes,W::SIZE,link,&seal,v)!=W::STATUS::EXACT||
   P::verify(r,p,v.rational_view)!=W::STATUS::EXACT)return 4;
  W::FRAME again{};
  if(W::encode(v.record,link,v.rational,again)!=W::STATUS::EXACT||!W::same(again,f.bytes))return 5;
 }
 for(C::U i=0;i<W::SIZE;++i){
  auto bad=f;bad.bytes[i]^=1;
  if(W::decode(bad.bytes,W::SIZE,link,&seal,v)!=W::STATUS::REJECTED||
   !X::same(v.record.elapsed,r.elapsed))return 6;
 }
 // Even a newly sealed inconsistent derived coordinate must reject.
 auto bad=f;auto* body=bad.bytes+W::BODY;
 if(!W::W::B::Z::fold(body,W::WORDS*8,true)||
 !W::W::put_word(body+7*8,1)||
 !W::W::B::Z::fold(body,W::WORDS*8,false)||!W::digest(bad,seal))return 7;
 if(W::decode(bad.bytes,W::SIZE,link,&seal,v)!=W::STATUS::REJECTED)return 8;
 if(!W::digest(f,seal)||W::decode(f.bytes,W::SIZE,{10,12},&seal,v)!=W::STATUS::REJECTED)return 9;
 W::W::ACCOUNT a{};
 if(!W::account(1,0,a)||a.sidecar_bytes!=352||a.archive_bytes!=856)return 10;
 if(!W::account(4096,0,a)||a.sidecar_bytes!=1441792||a.archive_bytes!=2883736)return 11;
 if(W::account(4097,0,a)||W::account(1,~C::U(0),a)||a.members!=4096)return 12;
 return W::DURABLE||!W::RELEASE_HOLD?13:0;
}
