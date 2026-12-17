// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_MPEGi.hpp"
namespace C=GLONASS::CONCERTO;
namespace I=C::MPEGi;
namespace B=I::B;
namespace S=I::S;
namespace W=I::W;
namespace K=I::K;
namespace X=I::X;
int main(){
 B::U members[1]={4},lengths[1]={3};
 B::P::OBJECT<0> group{};
 if(!B::P::group<0>({1,2,3},members,lengths,group))return 1;
 B::OBJECT<0> book{};if(!B::open(group,9,book))return 2;
 book.pages[0].member=4;book.pages[0].datum={1,2,3,4};book.count=1;
 I::H::Digest metadata{},payload{},page_seal{},catalog{},magseal{};
 if(!B::INTEGRITY::digest(book,metadata))return 3;
 B::PAYLOAD::OBJECT<0> bound{};I::H::Byte bytes[3]={1,2,3};
 if(!W::B::digest(bytes,3,page_seal)||!B::PAYLOAD::open(book,bound)||
 B::PAYLOAD::append(bound,bytes,3,&page_seal)!=B::STATUS::READY||
 !B::PAYLOAD::digest(bound,payload))return 4;
 X::RECORD r{{{1,2,3,4},5,6,X::ROLE::EVENT},{7,8,9,X::SCALE::LOGICAL_ELAPSED},{86400,17},true};
 W::FRAME f{};K::ENTRY e[1]={{K::KIND::TEMPORAL,{4,3},W::SIZE}};
 if(W::encode(r,e[0].link,f)!=I::STATUS::EXACT||!W::digest(f,e[0].seal)||!K::digest(e,1,catalog))return 5;
 S::SESSION s{e,1,&catalog,{f.bytes,W::SIZE}};I::VIEW v{};
 if(I::attach(bound,&metadata,nullptr,s,v)!=I::STATUS::HOLD||v.pages)return 6;
 if(I::attach(bound,&metadata,&payload,s,v)!=I::STATUS::EXACT||v.pages!=1||v.payload_bytes!=3||v.sidecar_bytes!=160)return 7;
 I::G::OBJECT<0> magazine{};B::P::OBJECT<0> mg{};B::U slots[1]={10},pages[1]={1};
 if(!B::P::group<0>({1,20,1},slots,pages,mg)||!I::G::open(mg,magazine)||
 I::G::append(magazine,book,&metadata)!=B::STATUS::READY||!I::G::digest(magazine,magseal))return 8;
 if(I::attach(magazine,0,nullptr,bound,&metadata,&payload,s,v)!=I::STATUS::HOLD||
 I::attach(magazine,0,&magseal,bound,&metadata,&payload,s,v)!=I::STATUS::EXACT)return 9;
 r.identity.key.object=22;
 if(W::encode(r,e[0].link,f)!=I::STATUS::EXACT||!W::digest(f,e[0].seal)||!K::digest(e,1,catalog)||
 I::attach(bound,&metadata,&payload,s,v)!=I::STATUS::REJECTED||v.pages!=1)return 10;
 return I::RELEASE_HOLD&&!I::DURABLE&&!I::DOMAIN_VALIDATED?0:11;
}
