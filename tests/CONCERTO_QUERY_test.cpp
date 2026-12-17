// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_QUERY.hpp"
namespace C=GLONASS::CONCERTO;
namespace Q=C::QUERY;
namespace I=Q::I;
namespace W=Q::W;
namespace X=Q::X;
namespace S=Q::S;
int main(){
 I::R::TOPOLOGY<I::O::COUNT> topology{};topology.executive=900;
 I::O::BINDING areas[I::O::COUNT]{};
 for(unsigned i=0;i<I::O::COUNT;++i){
 topology.areas[i]={100+i,900,1};const auto p=I::O::L::roster[i];areas[i]={100+i,p.pr,p.lot};
 }
 I::ENTRY index{451,0,100,900,0,0,{1,20,1},{1,2,3},1,3,160};
 index.magazine_seal.bytes[0]=1;index.book_seal.bytes[0]=2;
 index.payload_seal.bytes[0]=3;index.catalog_seal.bytes[0]=4;
 I::REPORT report{};if(I::digest(topology,areas,&index,1,report)!=Q::STATUS::EXACT)return 1;
 Q::RESULT result{};
 if(Q::lookup(topology,areas,&index,1,nullptr,451,0,result)!=Q::STATUS::HOLD||
 Q::lookup(topology,areas,&index,1,&report.seal,451,0,result)!=Q::STATUS::EXACT||
 result.match!=Q::MATCH::FOUND)return 2;
 if(Q::lookup(topology,areas,&index,1,&report.seal,451,1,result)!=Q::STATUS::EXACT||
 result.match!=Q::MATCH::ABSENT)return 3;
 Q::MIGRATION m{};
 if(Q::migrate(topology,areas,&index,1,&report.seal,5,m)!=Q::STATUS::EXACT||
 m.after.revision!=6||!Q::H::equal(m.before.seal,m.after.seal))return 4;
 if(Q::migrate(topology,areas,&index,1,&report.seal,~C::U(0),m)!=Q::STATUS::REJECTED||
 m.after.revision!=6)return 5;
 X::RECORD r{{{1,2,3,4},5,6,X::ROLE::EVENT},{7,8,9,X::SCALE::LOGICAL_ELAPSED},{2,0},true};
 S::K::ENTRY e[3]{};S::Byte bytes[3*W::SIZE]{};
 for(unsigned i=0;i<3;++i){
  r.identity.key.datum=4+i;r.elapsed.seconds=i==0?2:1;
  W::FRAME f{};e[i]={S::K::KIND::TEMPORAL,{10+i,1},W::SIZE};
  if(W::encode(r,e[i].link,f)!=Q::STATUS::EXACT||!W::digest(f,e[i].seal))return 6;
  for(C::U j=0;j<W::SIZE;++j)bytes[i*W::SIZE+j]=f.bytes[j];
 }
 Q::H::Digest seal{};if(!S::K::digest(e,3,seal))return 7;
 S::SESSION session{e,3,&seal,{bytes,sizeof(bytes)}};Q::ROW rows[3]{};C::U found=0;
 if(Q::order(session,r.basis,X::ROLE::EVENT,rows,found)!=Q::STATUS::EXACT||found!=3||
 rows[0].source_slot!=1||rows[1].source_slot!=2||rows[2].source_slot!=0)return 8;
 if(Q::order(session,r.basis,X::ROLE::PUBLICATION,rows,found)!=Q::STATUS::EXACT||found)return 9;
 bytes[0]^=1;
 if(Q::order(session,r.basis,X::ROLE::EVENT,rows,found)!=Q::STATUS::REJECTED||found)return 10;
 return Q::RELEASE_HOLD&&!Q::DURABLE?0:11;
}
