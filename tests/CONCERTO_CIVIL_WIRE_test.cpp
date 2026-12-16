// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_CIVIL_WIRE.hpp"
namespace C=GLONASS::CONCERTO;
namespace X=C::TEMPORAL;
namespace G=C::GREGORIAN;
namespace S=C::CHINA_SCHEDULE;
namespace W=C::CIVIL_WIRE;
int main(){
 X::RECORD r{{{1,2,3,4},5,6,X::ROLE::EVENT},
 {7,8,9,X::SCALE::LOGICAL_ELAPSED},{86400,17},true};
 G::EPOCH e{r.basis,{2000,2,28},10,11};
 W::W::LINK link{12,13};W::FRAME f{};W::H::Digest seal{},ts{};
 W::CONTENT out{};
 if(W::encode(r,link,e,f)!=W::STATUS::EXACT||!W::digest(f,seal))return 1;
 if(W::decode(f.bytes,W::SIZE,link,e,nullptr,nullptr,nullptr,out)!=W::STATUS::HOLD||out.record.present)return 2;
 if(W::decode(f.bytes,W::SIZE,link,e,nullptr,nullptr,&seal,out)!=W::STATUS::EXACT||
 !G::same(out.civil.civil.date,{2000,2,29})||out.civil.civil.femtosecond!=17)return 3;
 auto wrong=e;wrong.revision++;
 if(W::decode(f.bytes,W::SIZE,link,wrong,nullptr,nullptr,&seal,out)!=W::STATUS::REJECTED)return 4;
 C::U ordinal=0;if(!G::ordinal({2000,2,28},ordinal))return 5;
 // Synthetic labels only; not actual Chinese calendar or work schedule.
 S::ROW rows[]={{ordinal,1,0,0,false,S::WORK::REST},{ordinal+1,1,0,0,false,S::WORK::WORKING}};
 S::TABLE t{S::KIND::WORK_DAYS,14,15,16,9,17,rows,2};
 if(!S::digest(t,ts)||W::encode(r,link,e,t,&ts,f)!=W::STATUS::EXACT||!W::digest(f,seal))return 6;
 if(W::decode(f.bytes,W::SIZE,link,e,&t,nullptr,&seal,out)!=W::STATUS::HOLD)return 7;
 if(W::decode(f.bytes,W::SIZE,link,e,&t,&ts,&seal,out)!=W::STATUS::EXACT||
 out.schedule.work!=S::WORK::WORKING||!X::same(out.record.elapsed,r.elapsed))return 8;
 for(C::U i=0;i<W::SIZE;++i){
  auto bad=f;bad.bytes[i]^=1;
  if(W::decode(bad.bytes,W::SIZE,link,e,&t,&ts,&seal,out)!=W::STATUS::REJECTED||
   !X::same(out.record.elapsed,r.elapsed))return 9;
 }
 auto bad=f;bad.bytes[W::SIZE-1]^=1;W::H::Digest reseal{};
 if(!W::digest(bad,reseal)||W::decode(bad.bytes,W::SIZE,link,e,&t,&ts,&reseal,out)!=W::STATUS::REJECTED)return 10;
 rows[1].work=S::WORK::REST;
 if(W::decode(f.bytes,W::SIZE,link,e,&t,&ts,&seal,out)!=W::STATUS::REJECTED)return 11;
 W::W::ACCOUNT a{};
 if(W::SIZE!=416||!W::account(1,0,a)||a.archive_bytes!=920||
 !W::account(4096,0,a)||a.archive_bytes!=3145880)return 12;
 if(W::account(4097,0,a)||W::account(1,~C::U(0),a)||a.members!=4096)return 13;
 return W::DURABLE||!W::RELEASE_HOLD?14:0;
}
