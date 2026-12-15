// SPDX-License-Identifier: 0BSD
#include "../shared/ALLISEE_LOT21_RECOVERY_VIEW.hpp"
namespace O=GLONASS::ALLISEE::ODBD;
namespace J=O::LOT21;
namespace V=J::RECOVERY_VIEW;
int main(){
 const O::U members[]={1,2,3};
 V::ENTRY entries[3]{};
 J::REPLICA_CUSTODY::COPY copies[3][3]{};
 for(unsigned i=0;i<3;++i){
  auto& e=entries[i];e.expected.kind=J::KIND::INTENT;
  e.expected.intent={{1,2,i+1,4,5,i+10,O::FORMAT::PDF},i,3,{},true};
  e.expected.printer[0]=L'A';e.payload.length=3;
  e.payload.bytes[0]='a';e.payload.bytes[1]='b';e.payload.bytes[2]='c';
  e.payload_present=true;
  if(!O::P::payload_hash(e.payload.bytes,3,e.expected.intent.digest))return 1;
  J::WIRE w{};if(!J::encode(e.expected,w))return 2;
  for(unsigned n=0;n<3;++n){copies[i][n].node=members[n];copies[i][n].intent={J::PRESENCE::PRESENT,w};}
  if(i<2){
   auto r=e.expected;r.kind=J::KIND::RESULT;
   r.receipt={r.intent.request,i?0UL:9UL,i?0UL:3UL,i?J::W::RESULT::REJECTED:J::W::RESULT::ACCEPTED};
   if(!J::encode(r,w))return 3;
   for(unsigned n=0;n<2;++n)copies[i][n].result={J::PRESENCE::PRESENT,w};
  }
 }
 V::VIEW<3> view{};
 if(V::reconstruct<2>(1,2,members,entries,copies,3,false,view)!=V::STATE::HOLD)return 4;
 if(V::reconstruct<2>(1,2,members,entries,copies,3,true,view)!=V::STATE::READY)return 5;
 if(view.count!=3||view.accepted!=1||view.rejected!=1||view.quarantined!=1||
 view.rows[2].action!=V::ACTION::QUARANTINE||!view.rows[2].payload_verified)return 6;
 entries[2].payload.bytes[0]^=1;
 if(V::reconstruct<2>(1,2,members,entries,copies,3,true,view)!=V::STATE::CONTRADICTED||view.count!=3)return 7;
 entries[2].payload_present=false;
 if(V::reconstruct<2>(1,2,members,entries,copies,3,true,view)!=V::STATE::READY||view.rows[2].payload_verified)return 8;
 entries[2].expected.intent.request.sequence=2;
 if(V::reconstruct<2>(1,2,members,entries,copies,3,true,view)!=V::STATE::CONTRADICTED)return 9;
 return V::AUTO_REPLAY?10:0;
}
