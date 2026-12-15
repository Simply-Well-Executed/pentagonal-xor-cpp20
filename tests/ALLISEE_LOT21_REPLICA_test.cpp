// SPDX-License-Identifier: 0BSD
#include "../shared/ALLISEE_LOT21_REPLICA.hpp"
namespace O=GLONASS::ALLISEE::ODBD;
namespace J=O::LOT21;
namespace C=J::REPLICA_CUSTODY;
int main(){
 J::RECORD expected{};expected.kind=J::KIND::INTENT;
 expected.intent={{1,2,3,4,5,6,O::FORMAT::PDF},0,15,{},true};
 expected.printer[0]=L'A';
 J::WIRE intent{},result{};
 if(!J::encode(expected,intent))return 1;
 auto done=expected;done.kind=J::KIND::RESULT;
 done.receipt={expected.intent.request,9,15,J::W::RESULT::ACCEPTED};
 if(!J::encode(done,result))return 2;
 const O::U members[]={1,2,3};
 C::COPY copies[3]={{1,{J::PRESENCE::PRESENT,intent},{J::PRESENCE::PRESENT,result}},
 {2,{J::PRESENCE::PRESENT,intent},{J::PRESENCE::PRESENT,result}},{3,{},{}}};
 if(C::inspect<2>(expected,members,copies).state!=J::RECOVERY::ACCEPTED)return 3;
 copies[1].result={};
 if(C::inspect<2>(expected,members,copies).state!=J::RECOVERY::RECONCILE)return 4;
 copies[1].intent={};
 if(C::inspect<2>(expected,members,copies).state!=J::RECOVERY::HOLD)return 5;
 copies[1].intent={J::PRESENCE::PRESENT,intent};
 done.receipt.job=10;
 if(!J::encode(done,copies[1].result.wire))return 6;
 copies[1].result.state=J::PRESENCE::PRESENT;
 if(C::inspect<2>(expected,members,copies).state!=J::RECOVERY::CONTRADICTED)return 7;
 copies[1].result={J::PRESENCE::PRESENT,result};
 copies[2].node=2;
 if(C::inspect<2>(expected,members,copies).state!=J::RECOVERY::CONTRADICTED)return 8;
 copies[2].node=3;copies[2].intent={J::PRESENCE::PRESENT,intent};
 copies[2].intent.wire.bytes[0]^=1;
 if(C::inspect<2>(expected,members,copies).state!=J::RECOVERY::CONTRADICTED)return 9;
 copies[2].intent={J::PRESENCE::UNREADABLE,{}};
 if(C::inspect<2>(expected,members,copies).state!=J::RECOVERY::ACCEPTED)return 10;
 return C::AUTO_RETRY?11:0;
}
