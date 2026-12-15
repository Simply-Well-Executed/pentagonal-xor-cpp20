// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_PAGEFILE_ALLOCATOR.hpp"
namespace P=GLONASS::BLOCKCHANGE::PAGEFILE;
namespace C=GLONASS::BLOCKCHANGE;
namespace W=P::W;
int main(){
 P::ALLOCATOR a{};C::U next=99;
 if(!a.next(next)||next!=0||!a.reserve(0)||a.reserve(0))return 1;
 if(!a.next(next)||next!=4096||a.reserve(1)||a.reserve(W::PAGEFILE_BYTES))return 2;
 const auto last=W::PAGEFILE_BYTES-W::PAGE_BYTES;
 if(!a.reserve(last)||!a.contains(last)||a.count!=2)return 3;
 C::F::FRAME f[2]{};C::H::Digest d{};
 if(!C::F::encode({{4,3},8,12,34},f[0])||!C::F::digest(f[0].bytes,f[0].size,d))return 4;
 f[1]=f[0];
 P::RECORD e[2]{{P::KIND::INTENT,1,{{1,2,3,4},4096,f[0].size,1,d,C::STATE::WRITEBACK_PENDING}},{}};
 e[1]=e[0];e[1].sequence=2;
 P::OBSERVED i[2]{},c[2]{};
 for(unsigned j=0;j<2;++j){
  auto commit=e[j];commit.kind=P::KIND::COMMIT;
  if(!P::encode(e[j],i[j].wire)||!P::encode(commit,c[j].wire))return 5;
  i[j].state=c[j].state=P::PRESENCE::PRESENT;
 }
 if(P::replay(a,e,i,c,f,2)!=1||a.count!=3||!a.contains(4096))return 6;
 return P::RELEASE_HOLD&&!P::EVICTION_AUTHORIZED?0:7;
}
