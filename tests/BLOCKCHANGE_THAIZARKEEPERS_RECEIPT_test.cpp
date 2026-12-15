// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_THAIZARKEEPERS_RECEIPT.hpp"
namespace P=GLONASS::BLOCKCHANGE::PAGEFILE;
namespace S=P::PERSISTENCE;
namespace A=S::ARCHIVE;
int main(){
 S::OBSERVATION o{};
 o.receipt={{1,2,{3,4},2},1,1,2,P::SCAN::RECONCILE};
 o.ledger={{2,1,0,1,0},8192,1,false};
 A::WIRE w{};S::OBSERVATION recovered{};
 if(!A::encode(o,w)||!A::decode(w,recovered))return 1;
 if(recovered.receipt.request.clock.femtoseconds!=4||
 recovered.ledger.account.variance()!=1||recovered.qualification!=P::STATUS::HOLD)return 2;
 for(GLONASS::BLOCKCHANGE::U j=0;j<A::SIZE;++j){
  auto bad=w;bad.bytes[j]^=1;
  if(A::decode(bad,recovered))return 3;
 }
 o.ledger.reserved_bytes=4096;
 if(A::encode(o,w))return 4;
 return S::NATIVE_ACKNOWLEDGED?5:0;
}
