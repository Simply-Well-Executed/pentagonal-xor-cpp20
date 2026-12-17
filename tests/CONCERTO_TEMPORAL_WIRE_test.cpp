// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_TEMPORAL_WIRE.hpp"
namespace C=GLONASS::CONCERTO;
namespace X=C::TEMPORAL;
namespace W=C::TEMPORAL_WIRE;
int main(){
 X::RECORD r{{{1,2,3,4},5,6,X::ROLE::TRANSACTION},
 {7,8,9,X::SCALE::LOGICAL_ELAPSED},{~C::U(0),C::T::FS_PER_SECOND-1},true},back{};
 W::LINK link{10,11};W::FRAME f{};W::H::Digest seal{};
 if(W::encode(r,link,f)!=W::STATUS::EXACT||!W::digest(f,seal))return 1;
 if(W::decode(f.bytes,W::SIZE,link,nullptr,back)!=W::STATUS::HOLD||back.present)return 2;
 if(W::decode(f.bytes,W::SIZE,link,&seal,back)!=W::STATUS::EXACT||
 !X::same(r.identity,back.identity)||!X::same(r.basis,back.basis)||
 !X::same(r.elapsed,back.elapsed)||!back.present)return 3;
 W::FRAME again{};if(W::encode(back,link,again)!=W::STATUS::EXACT)return 4;
 for(C::U i=0;i<W::SIZE;++i)if(f.bytes[i]!=again.bytes[i])return 5;
 for(C::U i=0;i<W::SIZE;++i){
  auto bad=f;bad.bytes[i]^=1;
  if(W::decode(bad.bytes,W::SIZE,link,&seal,back)!=W::STATUS::REJECTED||
   !X::same(r.elapsed,back.elapsed))return 6;
 }
 if(W::decode(f.bytes,W::SIZE-1,link,&seal,back)!=W::STATUS::REJECTED||
 W::decode(f.bytes,W::SIZE,{10,12},&seal,back)!=W::STATUS::REJECTED)return 7;
 r.present=false;r.elapsed={};
 if(W::encode(r,link,f)!=W::STATUS::EXACT||!W::digest(f,seal)||
 W::decode(f.bytes,W::SIZE,link,&seal,back)!=W::STATUS::EXACT||
 X::assess(back)!=X::STATUS::HOLD)return 8;
 r.elapsed.femtoseconds=1;
 if(W::encode(r,link,f)!=W::STATUS::REJECTED)return 9;
 W::ACCOUNT a{};
 if(!W::account(1,0,a)||a.sidecar_bytes!=160||a.archive_bytes!=664)return 10;
 if(!W::account(4096,0,a)||a.sidecar_bytes!=655360||a.archive_bytes!=2097304)return 11;
 if(W::account(4097,0,a)||W::account(1,~C::U(0),a)||a.members!=4096)return 12;
 return W::DURABLE||!W::RELEASE_HOLD?13:0;
}
