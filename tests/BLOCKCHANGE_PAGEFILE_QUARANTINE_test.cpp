// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_PAGEFILE_QUARANTINE.hpp"
namespace C=GLONASS::BLOCKCHANGE;
namespace P=C::PAGEFILE;
int main(){
 C::F::FRAME f{};C::H::Digest d{};
 if(!C::F::encode({{4,3},8,12,34},f)||!C::F::digest(f.bytes,f.size,d))return 1;
 P::RECORD a{P::KIND::INTENT,1,{{1,2,3,4},0,f.size,1,d,C::STATE::WRITEBACK_PENDING}};
 auto b=a;b.kind=P::KIND::COMMIT;
 P::OBSERVED i[2]{},c[2]{};P::BLOCK blocks[2]{};
 if(!P::encode(a,i[0].wire)||!P::encode(b,c[0].wire)||
 !P::build_block(a,f,blocks[0]))return 2;
 i[0].state=c[0].state=P::PRESENCE::PRESENT;
 a.sequence=2;a.page.offset=4096;
 if(!P::encode(a,i[1].wire)||!P::build_block(a,f,blocks[1]))return 3;
 i[1].state=P::PRESENCE::PRESENT;
 P::INVENTORY x{};
 if(P::scan(x,i,c,blocks,2,true)!=P::SCAN::RECONCILE||
 x.reserved.count!=2||x.verified!=1||x.unresolved!=1||
 !x.reserved.contains(4096))return 4;
 b=a;b.kind=P::KIND::COMMIT;
 if(!P::encode(b,c[1].wire))return 5;
 c[1].state=P::PRESENCE::PRESENT;
 P::INVENTORY y{};
 if(P::scan(y,i,c,blocks,2,true)!=P::SCAN::CONSISTENT||y.verified!=2)return 6;
 blocks[1].bytes[4095]=1;
 P::INVENTORY z{};
 if(P::scan(z,i,c,blocks,2,true)!=P::SCAN::CONTRADICTED||z.reserved.count!=2)return 7;
 return P::RESTART_WRITE_AUTHORIZED?8:0;
}
