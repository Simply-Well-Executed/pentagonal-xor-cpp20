// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_MPEGb_MPEGp.hpp"
namespace C=GLONASS::CONCERTO;
namespace A=C::MPEGb_MPEGp;
namespace O=A::O;
namespace R=A::R;
namespace B=A::B;
namespace S=A::S;
namespace W=S::W;
namespace K=S::K;
namespace X=C::TEMPORAL;
int main(){
 R::TOPOLOGY<O::COUNT> topology{};topology.executive=900;
 O::BINDING areas[O::COUNT]{};
 for(unsigned i=0;i<O::COUNT;++i){
  topology.areas[i]={100+i,900,1};
  const auto p=O::L::roster[i];areas[i]={100+i,p.pr,p.lot};
 }
 B::U members[1]={4},lengths[1]={3};
 B::P::OBJECT<0> group{};B::OBJECT<0> book{};
 if(!B::P::group<0>({1,2,3},members,lengths,group)||!B::open(group,9,book))return 1;
 book.pages[0].member=4;book.pages[0].datum={1,2,3,4};book.count=1;
 A::H::Digest metadata{},payload{},page_seal{},catalog{},magseal{};
 B::PAYLOAD::OBJECT<0> bound{};A::H::Byte bytes[3]={1,2,3};
 if(!B::INTEGRITY::digest(book,metadata)||!W::B::digest(bytes,3,page_seal)||
 !B::PAYLOAD::open(book,bound)||B::PAYLOAD::append(bound,bytes,3,&page_seal)!=B::STATUS::READY||
 !B::PAYLOAD::digest(bound,payload))return 2;
 A::G::OBJECT<0> magazine{};B::P::OBJECT<0> mg{};B::U slots[1]={10},pages[1]={1};
 if(!B::P::group<0>({1,20,1},slots,pages,mg)||!A::G::open(mg,magazine)||
 A::G::append(magazine,book,&metadata)!=B::STATUS::READY||!A::G::digest(magazine,magseal))return 3;
 X::RECORD r{{{1,2,3,4},5,6,X::ROLE::EVENT},{7,8,9,X::SCALE::LOGICAL_ELAPSED},{86400,17},true};
 W::FRAME f{};K::ENTRY e[1]={{K::KIND::TEMPORAL,{4,3},W::SIZE}};
 if(W::encode(r,e[0].link,f)!=A::STATUS::EXACT||!W::digest(f,e[0].seal)||!K::digest(e,1,catalog))return 4;
 S::SESSION session{e,1,&catalog,{f.bytes,W::SIZE}};
 A::BINDING binding{100,451,0,0,{1,20,1},{1,2,3}};A::ROUTE route{};
 if(A::route(topology,areas,binding,magazine,nullptr,bound,&metadata,&payload,session,route)!=A::STATUS::HOLD||
 route.attachment.pages)return 5;
 if(A::route(topology,areas,binding,magazine,&magseal,bound,&metadata,&payload,session,route)!=A::STATUS::EXACT||
 route.route.partition||route.attachment.sidecar_bytes!=160)return 6;
 A::ENTRY index[2]={A::project(route),{}};
 A::REPORT report{};
 if(A::digest(topology,areas,index,1,report)!=A::STATUS::EXACT||report.entries!=1||
 report.pages!=1||report.payload_bytes!=3||report.sidecar_bytes!=160)return 7;
 const auto seal=report.seal;
 if(A::verify(topology,areas,index,1,nullptr,report)!=A::STATUS::HOLD||
 A::verify(topology,areas,index,1,&seal,report)!=A::STATUS::EXACT)return 8;
 index[0].payload_bytes=4;
 if(A::verify(topology,areas,index,1,&seal,report)!=A::STATUS::REJECTED||report.payload_bytes!=3)return 9;
 index[0]=A::project(route);index[1]=index[0];index[1].lot=1;index[1].partition=1;index[1].area=101;
 if(A::digest(topology,areas,index,2,report)!=A::STATUS::REJECTED)return 10;
 binding.area=101;
 if(A::route(topology,areas,binding,magazine,&magseal,bound,&metadata,&payload,session,route)!=A::STATUS::REJECTED||
 route.route.area!=100)return 11;
 return A::RELEASE_HOLD&&!A::NATIVE_QUALIFIED&&!A::DURABLE?0:12;
}
