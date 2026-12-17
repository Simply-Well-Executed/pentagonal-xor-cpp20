// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_CATALOG_WIRE.hpp"
namespace C=GLONASS::CONCERTO;
namespace M=C::CATALOG_WIRE;
namespace K=M::K;
namespace W=M::W;
int main(){
 K::ENTRY e[2]={{K::KIND::TEMPORAL,{1,2},160},{K::KIND::ACTIVITY,{3,4},92480}};
 e[0].seal.bytes[0]=1;e[1].seal.bytes[31]=2;
 M::FRAME<2> f{};K::ENTRY out[2]{};M::H::Digest d{},raw{};
 if(M::encode(e,f)!=M::STATUS::EXACT||!K::digest(e,2,d)||
 !W::B::digest(f.bytes,f.SIZE,raw)||!M::H::equal(d,raw))return 1;
 if(M::decode(f.bytes,f.SIZE,nullptr,out)!=M::STATUS::HOLD||out[0].link.record)return 2;
 if(M::decode(f.bytes,f.SIZE,&d,out)!=M::STATUS::EXACT||
 !K::same(out[1].link,e[1].link)||!M::H::equal(out[1].seal,e[1].seal))return 3;
 for(C::U i=0;i<f.SIZE;++i){
  f.bytes[i]^=1;
  if(M::decode(f.bytes,f.SIZE,&d,out)!=M::STATUS::REJECTED)return 4;
  f.bytes[i]^=1;
 }
 if(M::decode(f.bytes,f.SIZE-1,&d,out)!=M::STATUS::REJECTED)return 5;
 // A fresh seal cannot legitimize duplicate identities or wrong extents.
 W::B::put(f.bytes+M::HEADER+M::DESCRIPTOR+8,1);
 W::B::put(f.bytes+M::HEADER+M::DESCRIPTOR+16,2);
 if(!W::B::digest(f.bytes,f.SIZE,raw)||M::decode(f.bytes,f.SIZE,&raw,out)!=M::STATUS::REJECTED||
 out[1].link.record!=3)return 6;
 if(M::encode(e,f)!=M::STATUS::EXACT)return 7;
 W::B::put(f.bytes+M::HEADER+24,161);
 if(!W::B::digest(f.bytes,f.SIZE,raw)||M::decode(f.bytes,f.SIZE,&raw,out)!=M::STATUS::REJECTED)return 8;
 M::ACCOUNT a{};
 if(!M::account(e,2,100,a)||a.catalog_bytes!=144||a.archive.sidecar_bytes!=92640||
 a.archive.archive_bytes!=93740)return 9;
 if(M::extent(4096)!=262160||M::extent(4097)||M::extent(0)||
 M::account(e,2,~C::U(0),a)||a.archive.archive_bytes!=93740)return 10;
 return M::RELEASE_HOLD&&!M::DURABLE&&!M::DOMAIN_VALIDATED?0:11;
}
