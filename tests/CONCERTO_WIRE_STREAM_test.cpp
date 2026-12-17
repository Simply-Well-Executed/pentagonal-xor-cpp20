// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_WIRE_STREAM.hpp"
namespace C=GLONASS::CONCERTO;
namespace S=C::WIRE_STREAM;
namespace W=S::W;
namespace K=S::K;
namespace X=C::TEMPORAL;
int main(){
 X::RECORD r{{{1,2,3,4},5,6,X::ROLE::EVENT},{7,8,9,X::SCALE::LOGICAL_ELAPSED},{86400,17},true};
 W::FRAME a{};C::PERIOD_WIRE::FRAME b{};
 K::ENTRY e[2]={{K::KIND::TEMPORAL,{10,1},W::SIZE},{K::KIND::DENOMINATION,{11,1},C::PERIOD_WIRE::SIZE}};
 C::DENOMINATION::PERIOD p{C::DENOMINATION::KIND::ISLAND,12,1,9,0};
 if(W::encode(r,e[0].link,a)!=S::STATUS::EXACT||!W::digest(a,e[0].seal)||
 C::PERIOD_WIRE::encode(r,e[1].link,p,b)!=S::STATUS::EXACT||!C::PERIOD_WIRE::digest(b,e[1].seal))return 1;
 S::Byte bytes[W::SIZE+C::PERIOD_WIRE::SIZE]{};
 for(C::U i=0;i<W::SIZE;++i)bytes[i]=a.bytes[i];
 for(C::U i=0;i<C::PERIOD_WIRE::SIZE;++i)bytes[W::SIZE+i]=b.bytes[i];
 S::SALMON stream{bytes,sizeof(bytes)},slice{};S::VIEW v{};S::H::Digest seal{};
 if(!K::digest(e,2,seal)||S::inspect(e,2,nullptr,stream,v)!=S::STATUS::HOLD||v.members)return 2;
 if(S::inspect(e,2,&seal,stream,v)!=S::STATUS::EXACT||v.consumed!=512||v.members!=2)return 3;
 if(S::locate(e,2,&seal,stream,e[1].link,slice)!=S::STATUS::EXACT||
 slice.bytes!=bytes+W::SIZE||slice.size!=352)return 4;
 if(S::locate(e,2,&seal,stream,{99,1},slice)!=S::STATUS::HOLD||slice.size!=352)return 5;
 for(C::U i=0;i<stream.size;++i){
  bytes[i]^=1;
  if(S::inspect(e,2,&seal,stream,v)!=S::STATUS::REJECTED||v.consumed!=512)return 6;
  bytes[i]^=1;
 }
 if(S::inspect(e,2,&seal,{bytes,511},v)!=S::STATUS::REJECTED||
 S::inspect(e,2,&seal,{bytes,513},v)!=S::STATUS::REJECTED)return 7;
 S::SESSION session{e,2,&seal,stream};
 S::SOCKETING acc{};
 S::VIEW named{};
 if(S::inspect(session,named)!=S::STATUS::EXACT||named.consumed!=512||
 S::locate(session,e[1].link,slice)!=S::STATUS::EXACT||slice.size!=352)return 12;
 S::SPAN legacy=stream;
 if(legacy.bytes!=stream.bytes||S::socket(session,100,acc)!=S::STATUS::EXACT||
 acc.archive.archive_bytes!=1612)return 13;
 S::SESSION unanchored{e,2,nullptr,stream};
 if(S::socket(unanchored,100,acc)!=S::STATUS::HOLD||acc.archive.archive_bytes!=1612)return 14;
 if(S::account(e,2,&seal,stream,100,acc)!=S::STATUS::EXACT||
 acc.catalog_bytes!=144||acc.archive.archive_bytes!=1612)return 8;
 if(S::account(e,2,&seal,stream,~C::U(0),acc)!=S::STATUS::HOLD||acc.archive.archive_bytes!=1612)return 9;
 auto tmp=e[0];e[0]=e[1];e[1]=tmp;
 if(!K::digest(e,2,seal)||S::inspect(e,2,&seal,stream,v)!=S::STATUS::REJECTED)return 10;
 return S::RELEASE_HOLD&&!S::DOMAIN_VALIDATED&&!S::DURABLE?0:11;
}
