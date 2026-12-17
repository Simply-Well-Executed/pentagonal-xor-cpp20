// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_SESSION_WIRE.hpp"
namespace C=GLONASS::CONCERTO;
namespace Q=C::SESSION_WIRE;
namespace S=Q::S;
namespace W=Q::W;
namespace K=Q::K;
namespace X=C::TEMPORAL;
int main(){
 X::RECORD r{{{1,2,3,4},5,6,X::ROLE::EVENT},{7,8,9,X::SCALE::LOGICAL_ELAPSED},{86400,17},true};
 W::FRAME f{};K::ENTRY e[1]={{K::KIND::TEMPORAL,{10,1},W::SIZE}};
 if(W::encode(r,e[0].link,f)!=Q::STATUS::EXACT||!W::digest(f,e[0].seal))return 1;
 Q::H::Digest seal{};if(!K::digest(e,1,seal))return 2;
 S::SESSION session{e,1,&seal,{f.bytes,W::SIZE}};
 Q::PLAN p{};if(Q::plan(session,p)!=Q::STATUS::EXACT||p.catalog!=80||p.sidecars!=160||p.total!=240)return 3;
 Q::Byte wire[241]{};wire[240]=99;C::U written=7;
 if(Q::encode(session,wire,239,written)!=Q::STATUS::HOLD||written!=7||wire[0])return 4;
 if(Q::encode(session,wire,241,written)!=Q::STATUS::EXACT||written!=240||wire[240]!=99)return 5;
 K::ENTRY out[1]{};S::SALMON body{};
 if(Q::decode({wire,240},nullptr,out,body)!=Q::STATUS::HOLD||out[0].link.record||body.bytes)return 6;
 if(Q::decode({wire,240},&seal,out,body)!=Q::STATUS::EXACT||body.bytes!=wire+80||body.size!=160||
 !K::same(out[0].link,e[0].link))return 7;
 for(C::U i=0;i<240;++i){
  wire[i]^=1;
  if(Q::decode({wire,240},&seal,out,body)!=Q::STATUS::REJECTED||body.size!=160||out[0].link.record!=10)return 8;
  wire[i]^=1;
 }
 if(Q::decode({wire,239},&seal,out,body)!=Q::STATUS::REJECTED||
 Q::decode({wire,241},&seal,out,body)!=Q::STATUS::REJECTED)return 9;
 S::SESSION recovered{out,1,&seal,body};S::SOCKETING a{};
 if(S::socket(recovered,100,a)!=Q::STATUS::EXACT||a.archive.archive_bytes!=844)return 10;
 return Q::RELEASE_HOLD&&!Q::DURABLE&&!Q::DOMAIN_VALIDATED?0:11;
}
