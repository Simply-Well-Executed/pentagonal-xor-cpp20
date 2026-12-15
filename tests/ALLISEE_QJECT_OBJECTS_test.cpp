// SPDX-License-Identifier: 0BSD
#include "../shared/ALLISEE_QJECT_OBJECTS.hpp"
namespace O=GLONASS::ALLISEE::ODBD;
namespace J=O::LOT21;
namespace X=J::OBJECTS;
namespace Q=J::QJECTS;
int main(){
 const O::U members[]={1,2,3};
 J::RECOVERY_VIEW::ENTRY entries[3]{};
 J::REPLICA_CUSTODY::COPY copies[3][3]{};
 for(unsigned i=0;i<3;++i){
  auto& e=entries[i];e.expected.kind=J::KIND::INTENT;
  e.expected.intent={{1,2,i+1,4,5,i+10,O::FORMAT::PDF},i,3,{},true};
  e.expected.printer[0]=L'A';e.payload.length=3;
  e.payload.bytes[0]='a';e.payload.bytes[1]='b';e.payload.bytes[2]='c';
  e.payload_present=true;
  if(!O::P::payload_hash(e.payload.bytes,3,e.expected.intent.digest))return 1;
  J::WIRE w{};if(!J::encode(e.expected,w))return 2;
  for(unsigned n=0;n<3;++n){copies[i][n].node=members[n];if(i!=1)copies[i][n].intent={J::PRESENCE::PRESENT,w};}
  if(i==0){
   auto r=e.expected;r.kind=J::KIND::RESULT;
   r.receipt={r.intent.request,9,3,J::W::RESULT::ACCEPTED};
   if(!J::encode(r,w))return 3;
   for(unsigned n=0;n<2;++n)copies[i][n].result={J::PRESENCE::PRESENT,w};
  }
 }
 entries[2].payload.bytes[0]^=1;
 X::REPORT<3> r{};
 if(!X::inspect<2>(1,451,21,1,1,2,members,entries,copies,3,true,r))return 4;
 if(r.count!=3||!r.contradicted||r.account.accepted!=1||r.account.quarentines!=1||
 r.account.quandries!=1||r.account.variance()!=2||!r.account.conserved())return 5;
 if(X::same_key(r.objects[0].key,r.objects[1].key))return 6;
 if(X::label(r.objects[2].classification,X::VIEW_KIND::DATA)[0]!='O'||
 X::label(r.objects[2].classification,X::VIEW_KIND::CUSTODIAN)[0]!='Q')return 7;
 Q::PARTITION p[4]{};if(!X::partition(451,21,r,p[0]))return 8;
 p[1]={451,16,{5,1,1,2,1}};p[2]={451,10,{2,0,2,0,0}};p[3]={451,9,{1,1,0,0,0}};
 Q::RANK rank[4]{};
 if(!Q::rank<3>(p,rank)||rank[0].source!=1||rank[1].source!=0||
 rank[2].source!=2||rank[3].source!=3||rank[0].count!=4)return 9;
 r.complete=false;if(X::partition(451,21,r,p[0]))return 10;
 return X::DISCLOSURE_AUTHORITY||X::AUTO_REPLAY?11:0;
}
