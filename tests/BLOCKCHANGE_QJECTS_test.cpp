// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_QJECTS.hpp"
#include "../shared/BLOCKCHANGE_THAIZARKEEPERS.hpp"
namespace P=GLONASS::BLOCKCHANGE::PAGEFILE;
namespace A=P::ACCOUNTING;
namespace S=P::PERSISTENCE;
int main(){
 static P::BATCH_SCAN scan{};
 scan.seen=3;scan.verified=1;scan.prefix=1;scan.uncertain=true;
 if(!scan.reserved.reserve(0)||!scan.reserved.reserve(4096))return 1;
 const A::ROW rows[]={{1,A::Q::CLASS::ACCEPTED},{2,A::Q::CLASS::QUARENTINE},
 {3,A::Q::CLASS::QUAGMIRE}};
 A::LEDGER l{};
 if(!A::reconcile(scan,rows,3,true,l)||l.account.variance()!=2||
 l.reserved_bytes!=8192||l.verified_prefix!=1)return 2;
 if(A::reconcile(scan,rows,2,true,l)||l.account.observed!=3)return 3;
 S::REQUEST r{1,2,{3,4},1};
 S::RECEIPT receipt{r,1,1,1,P::SCAN::CONSISTENT};
 if(S::reconcile(r,&receipt)!=P::STATUS::HOLD)return 4;
 receipt.request.revision=3;
 if(S::reconcile(r,&receipt)!=P::STATUS::CONTRADICTED)return 5;
 return S::NATIVE_ACKNOWLEDGED?6:0;
}
