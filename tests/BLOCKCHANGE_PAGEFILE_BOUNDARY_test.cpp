// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_PAGEFILE_BATCH_SCAN.hpp"
namespace C=GLONASS::BLOCKCHANGE;
namespace P=C::PAGEFILE;
namespace W=P::W;
int main(){
 C::F::FRAME f{};C::H::Digest d{};
 if(!C::F::encode({{4,3},32,0xffffffffULL,0xffffffffULL},f)||
 !C::F::digest(f.bytes,f.size,d))return 1;
 P::RECORD r{P::KIND::INTENT,1,{{1,2,3,4},W::PAGEFILE_BYTES-W::PAGE_BYTES,
 f.size,1,d,C::STATE::WRITEBACK_PENDING}};
 P::BLOCK b{};P::OBSERVED i{},c{};
 auto commit=r;commit.kind=P::KIND::COMMIT;
 if(!P::build_block(r,f,b)||!P::encode(r,i.wire)||!P::encode(commit,c.wire))return 2;
 i.state=c.state=P::PRESENCE::PRESENT;
 static P::BATCH_SCAN scan{};
 scan.observe(1,i,c,&b);
 if(scan.result(true)!=P::SCAN::CONSISTENT||scan.prefix!=1)return 3;
 for(C::U j=0;j<P::SIZE;++j){
  auto corrupt=i.wire;corrupt.bytes[j]^=1;
  P::RECORD out{};
  if(P::decode(corrupt,out))return 4;
 }
 auto outside=r;outside.page.offset=W::PAGEFILE_BYTES;
 if(P::build_block(outside,f,b))return 5;
 static P::BATCH_SCAN orphan{};
 P::OBSERVED missing{};
 orphan.observe(1,missing,c,nullptr);
 if(orphan.result(true)!=P::SCAN::CONTRADICTED||
 !orphan.reserved.contains(r.page.offset)||orphan.prefix)return 6;
 static P::BATCH_SCAN unavailable{};
 unavailable.observe(1,i,c,nullptr);
 if(unavailable.result(true)!=P::SCAN::RECONCILE||unavailable.verified)return 7;
 static P::BATCH_SCAN corrupt_padding{};
 b.bytes[4095]^=1;
 corrupt_padding.observe(1,i,c,&b);
 if(corrupt_padding.result(true)!=P::SCAN::CONTRADICTED)return 8;
 return 0;
}
