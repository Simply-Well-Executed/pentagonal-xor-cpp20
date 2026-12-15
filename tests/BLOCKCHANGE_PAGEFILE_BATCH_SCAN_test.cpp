// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_PAGEFILE_BATCH_SCAN.hpp"
namespace C=GLONASS::BLOCKCHANGE;
namespace P=C::PAGEFILE;
int main(){
 C::F::FRAME f{};C::H::Digest d{};
 if(!C::F::encode({{4,3},8,12,34},f)||!C::F::digest(f.bytes,f.size,d))return 1;
 P::RECORD r{P::KIND::INTENT,1,{{1,2,3,4},0,f.size,1,d,C::STATE::WRITEBACK_PENDING}};
 P::BLOCK b{};P::OBSERVED i{},c{};
 auto commit=r;commit.kind=P::KIND::COMMIT;
 if(!P::build_block(r,f,b)||!P::encode(r,i.wire)||!P::encode(commit,c.wire))return 2;
 i.state=c.state=P::PRESENCE::PRESENT;
 P::BATCH_SCAN s{};
 s.observe(1,i,c,&b);
 if(s.result(true)!=P::SCAN::CONSISTENT||s.prefix!=1)return 3;
 P::OBSERVED missing{};
 s.observe(2,missing,missing,nullptr);
 r.sequence=3;r.page.offset=8192;r.page.key.object=3;
 if(!P::encode(r,i.wire))return 4;
 s.observe(3,i,missing,nullptr);
 if(s.result(true)!=P::SCAN::RECONCILE||s.prefix!=1||!s.reserved.contains(8192))return 5;
 return 0;
}
