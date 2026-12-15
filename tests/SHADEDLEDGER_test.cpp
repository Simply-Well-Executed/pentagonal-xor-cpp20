// SPDX-License-Identifier: 0BSD
#include "../shared/SHADEDLEDGER.hpp"
namespace O=GLONASS::ALLISEE::ODBD;
namespace S=O::SHADEDLEDGER;
namespace L=O::LOT19;
constexpr bool fixture(){
 O::REQUEST req{1,2,3,4,5,6,O::FORMAT::PDF};
 O::REPLICA replicas[3]={{1,req,true},{2,req,true},{3,req,false}};
 L::DOCUMENT original{};original.length=129;
 for(unsigned i=0;i<129;++i)original.bytes[i]=static_cast<char>(i%100);
 S::KEY key{req,7,129};S::H::Digest digest{};
 if(!O::P::payload_hash(original.bytes,original.length,digest))return false;
 S::SEAL seal{};if(!S::seal(key,original,digest,seal))return false;
 S::PATCH patch{};
 if(S::plan<2>(key,S::PHASE::STAGED,original,seal,&digest,replicas,patch).result!=S::RESULT::CLEAN||patch.ready)return false;
 const unsigned positions[]={0,64,128};
 for(unsigned pos:positions){
  auto damaged=original;damaged.bytes[pos]^=1;S::PATCH p{};
  if(S::plan<2>(key,S::PHASE::STAGED,damaged,seal,&digest,replicas,p).result!=S::RESULT::REPAIR_READY)return false;
  auto stale=key;stale.generation++;
  if(S::apply(p,stale,S::PHASE::STAGED,digest,damaged)||S::apply(p,key,S::PHASE::DISPATCHED,digest,damaged))return false;
  if(!S::apply(p,key,S::PHASE::STAGED,digest,damaged)||S::apply(p,key,S::PHASE::STAGED,digest,damaged))return false;
  for(unsigned i=0;i<129;++i)if(damaged.bytes[i]!=original.bytes[i])return false;
 }
 auto damaged=original;damaged.bytes[0]^=1;damaged.bytes[64]^=1;
 if(S::plan<2>(key,S::PHASE::STAGED,damaged,seal,&digest,replicas,patch).result!=S::RESULT::CONTRADICTED)return false;
 damaged=original;damaged.bytes[128]^=1;
 if(S::plan<2>(key,S::PHASE::EXTERNAL_UNKNOWN,damaged,seal,&digest,replicas,patch).result!=S::RESULT::HOLD)return false;
 if(S::plan<2>(key,S::PHASE::STAGED,damaged,seal,nullptr,replicas,patch).result!=S::RESULT::HOLD)return false;
 auto broken=seal;broken.parity[0]^=1;
 if(S::plan<2>(key,S::PHASE::STAGED,damaged,broken,&digest,replicas,patch).result!=S::RESULT::CONTRADICTED)return false;
 replicas[1].available=false;
 if(S::plan<2>(key,S::PHASE::STAGED,damaged,seal,&digest,replicas,patch).result!=S::RESULT::HOLD)return false;
 return !patch.ready&&!S::VOTING;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
