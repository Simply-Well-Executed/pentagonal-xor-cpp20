// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_WIRE_CATALOG.hpp"
namespace C=GLONASS::CONCERTO;
namespace K=C::WIRE_CATALOG;
namespace W=C::TEMPORAL_WIRE;
namespace X=C::TEMPORAL;
int main(){
 X::RECORD r{{{1,2,3,4},5,6,X::ROLE::EVENT},{7,8,9,X::SCALE::LOGICAL_ELAPSED},{86400,17},true};
 W::FRAME t{};C::PERIOD_WIRE::FRAME p{};C::CIVIL_WIRE::FRAME g{};
 K::ENTRY e[3]={{K::KIND::TEMPORAL,{10,1},W::SIZE},
 {K::KIND::DENOMINATION,{11,1},C::PERIOD_WIRE::SIZE},
 {K::KIND::GREGORIAN,{12,1},C::CIVIL_WIRE::SIZE}};
 C::DENOMINATION::PERIOD period{C::DENOMINATION::KIND::ISLAND,13,1,9,0};
 C::GREGORIAN::EPOCH epoch{r.basis,{2000,2,28},14,1};
 if(W::encode(r,e[0].link,t)!=K::STATUS::EXACT||!W::digest(t,e[0].seal)||
 C::PERIOD_WIRE::encode(r,e[1].link,period,p)!=K::STATUS::EXACT||!C::PERIOD_WIRE::digest(p,e[1].seal)||
 C::CIVIL_WIRE::encode(r,e[2].link,epoch,g)!=K::STATUS::EXACT||!C::CIVIL_WIRE::digest(g,e[2].seal))return 1;
 if(K::inspect(t.bytes,W::SIZE,e[0])!=K::STATUS::EXACT||
 K::inspect(p.bytes,C::PERIOD_WIRE::SIZE,e[1])!=K::STATUS::EXACT||
 K::inspect(g.bytes,C::CIVIL_WIRE::SIZE,e[2])!=K::STATUS::EXACT)return 2;
 K::ACCOUNT a{};
 if(!K::account(e,3,100,a)||a.sidecar_bytes!=928||a.archive_bytes!=2236)return 3;
 K::H::Digest seal{};
 if(!K::digest(e,3,seal)||K::verify(e,3,nullptr)!=K::STATUS::HOLD||
 K::verify(e,3,&seal)!=K::STATUS::EXACT)return 4;
 auto tmp=e[0];e[0]=e[1];e[1]=tmp;
 if(K::verify(e,3,&seal)!=K::STATUS::REJECTED)return 5;
 e[0]=e[1];if(K::account(e,3,0,a)||a.archive_bytes!=2236)return 6;
 auto bad=e[2];bad.kind=K::KIND::SCHEDULE;
 if(K::inspect(g.bytes,C::CIVIL_WIRE::SIZE,bad)!=K::STATUS::REJECTED)return 7;
 g.bytes[100]^=1;
 if(K::inspect(g.bytes,C::CIVIL_WIRE::SIZE,e[2])!=K::STATUS::REJECTED)return 8;
 if(K::extent(K::KIND::TRAVEL)!=18752||K::extent(K::KIND::ACTIVITY)!=92480||
 K::extent(K::KIND(0))!=0||K::account(e,0,0,a))return 9;
 return K::RELEASE_HOLD&&!K::DURABLE&&!K::DOMAIN_VALIDATED?0:10;
}
