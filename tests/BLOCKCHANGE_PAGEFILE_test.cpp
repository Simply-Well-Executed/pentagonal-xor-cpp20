// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_PAGEFILE_RECOVERY.hpp"
namespace C=GLONASS::BLOCKCHANGE;
namespace P=C::PAGEFILE;
namespace W=P::W;
constexpr bool fixtures(){
 C::U cap=0,rounded=0;
 if(!W::budget(8*W::GiB,128*W::GiB,100*W::GiB,cap)||cap!=16*W::GiB||
 !W::page_extent(41,rounded)||rounded!=4096||W::page_extent(~C::U(0),rounded))return false;
 C::F::FRAME f{};C::H::Digest d{};
 if(!C::F::encode({{4,3},8,12,34},f)||!C::F::digest(f.bytes,f.size,d))return false;
 P::RECORD a{P::KIND::INTENT,1,{{1,2,3,4},0,f.size,1,d,C::STATE::WRITEBACK_PENDING}};
 auto b=a;b.kind=P::KIND::COMMIT;
 P::OBSERVED i{},c{};
 if(P::recover(a,i,c,&f,cap)!=P::RECOVERY::HOLD)return false;
 if(!P::encode(a,i.wire)||!P::encode(b,c.wire))return false;
 i.state=P::PRESENCE::PRESENT;
 if(P::recover(a,i,c,&f,cap)!=P::RECOVERY::RECONCILE)return false;
 c.state=P::PRESENCE::PRESENT;
 if(P::recover(a,i,c,&f,cap)!=P::RECOVERY::CONTENT_VERIFIED||
 P::recover(a,i,c,&f,0)!=P::RECOVERY::CONTRADICTED)return false;
 c.wire.bytes[0]^=1;
 return P::recover(a,i,c,&f,cap)==P::RECOVERY::CONTRADICTED&&!P::EVICTION_AUTHORIZED;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
